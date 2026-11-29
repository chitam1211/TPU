`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mfmin.s.mm
// Nhom lenh      : Element-wise floating-point (FP32, dang matrix-matrix)
// Cu phap        : mfmin.s.mm md, ms2, ms1
// Ngu nghia      : md[i][j] = fmin(ms2[i][j], ms1[i][j]) (RISC-V: NaN bi bo qua, -0 < +0)
//                  Lam tron theo xmfrm = RNE (mac dinh); chi xet tile mtilem x mtilen
// Encoding       : func4=0100 | uop=10 | imm3=111 | ms2 | s_size=10 | ms1 | func3=001 | d_size=10 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// fflags kiem tra qua tin hieu noi dut.fp_ew_fflags (NV DZ OF UF NX).
// Danh sach case :
//   01 [normal] tile 4x4, so FP32 de doc (ket qua chinh xac hoac lam tron nhe)
//   02 [normal] tile 4x4, so FP32 ngau nhien (kiem tra lam tron RNE)
//   03 [normal] tile chua day M=2 N=3, so ngau nhien; ngoai tile agnostic
//   04 [edge  ] gia tri dac biet: +-0, +-inf, qNaN, sNaN, FLT_MAX, subnormal (kiem tra NaN canonical + co NV/OF)
//   05 [edge  ] lam tron hoa (tie-to-even), tran so, underflow ve subnormal/0, triet tieu -> +0
//   06 [edge  ] trung thanh ghi md = ms1 = ms2 (acc3 OP acc3)
//   07 [edge  ] tile rong mtilem = 0: khong tinh phan tu nao, fflags = 0
//   08 [edge  ] cau hinh vuot gioi han msettilemi 6 / msettileni 5 -> illegal, khong ghi md (proposal 5.5.2)
//   09 [edge  ] dang .mv.i (imm3 = 0) cua lenh FP chua duoc ho tro -> DUT phai tu choi
//   10 [edge  ] do rong FP16 (s_size = d_size = 01, ban .h) chua ho tro -> DUT phai tu choi
// Ket qua        : mfmin.s.mm.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mfmin_s_mm;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    localparam logic [3:0] FUNC4 = 4'b0100;      // func4 cua lenh dang kiem tra
    logic [4:0] exp_flags;                             // fflags mong doi (OR tren cac phan tu trong tile)

    // ------------------------------------------------------------------
    // Ket qua mong doi tu trang thai truoc lenh (pre_rf), ref chinh xac
    // trong tb_matrix_pkg (lam tron RNE, NaN -> canonical 0x7FC00000).
    // Phan tu ngoai tile mtilem x mtilen: agnostic (khong so sanh).
    // fflags = {NV, DZ, OF, UF, NX} = OR tren tat ca phan tu duoc tinh.
    // ------------------------------------------------------------------
    task automatic expect_fp(input logic [2:0] md, input logic [2:0] ms2, input logic [2:0] ms1);
        logic [31:0] a, b;
        logic [36:0] r;
        exp_flags = 5'b0;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                if (i < exp_mtilem && j < exp_mtilen) begin
                    a = pre_rf[ms1][i][j];               // toan hang ms1
                    b = pre_rf[ms2][i][j];               // toan hang ms2
                    r = ref_fminmax(b, a, 1'b0);
                    exp_rf[md][i][j] = r[31:0];
                    exp_flags = exp_flags | r[36:32];
                end else begin
                    care_rf[md][i][j] = 32'h0;           // ngoai tile -> agnostic
                end
            end
        dbg_mode = DBG_EW_MM; dbg_md = md; dbg_ms1 = ms1; dbg_ms2 = ms2;
    endtask

    // Nap thanh ghi bang so FP32 ngau nhien (mu trong khoang 2^-8..2^8)
    task automatic rf_fill_fp_rand(input logic [2:0] id);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                seed = lcg_next(seed);
                rf_set(id, i, j, fp_from_rand(seed));
            end
    endtask

    // fflags cua don vi FP element-wise (RTL giu trong u_fp_ew, chua noi CSR xmfflags)
    task automatic check_fflags();
        check_val("fflags {NV,DZ,OF,UF,NX}", {27'b0, exp_flags}, {27'b0, dut.fp_ew_fflags});
    endtask

    initial begin
        tb_begin("mfmin.s.mm", "mfmin.s.mm.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h582E_0CD0;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): tile 4x4, so FP32 de doc (ket qua chinh xac hoac lam tron nhe)
        // ----------------------------------------------------------------------
        case_begin("01", "normal: tile 4x4, so FP32 de doc (ket qua chinh xac hoac lam tron nhe)");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        // nap acc1 (ms2):
        rf_set(ACC1, 0, 0, 32'h3F80_0000);                           // acc1[0][0] = 1.0
        rf_set(ACC1, 0, 1, 32'h4000_0000);                           // acc1[0][1] = 2.0
        rf_set(ACC1, 0, 2, 32'h4040_0000);                           // acc1[0][2] = 3.0
        rf_set(ACC1, 0, 3, 32'h4080_0000);                           // acc1[0][3] = 4.0
        rf_set(ACC1, 1, 0, 32'hBFC0_0000);                           // acc1[1][0] = -1.5
        rf_set(ACC1, 1, 1, 32'h3E80_0000);                           // acc1[1][1] = 0.25
        rf_set(ACC1, 1, 2, 32'h4120_0000);                           // acc1[1][2] = 10.0
        rf_set(ACC1, 1, 3, 32'hC2C8_0000);                           // acc1[1][3] = -100.0
        rf_set(ACC1, 2, 0, 32'h447A_2000);                           // acc1[2][0] = 1000.5
        rf_set(ACC1, 2, 1, 32'hBE00_0000);                           // acc1[2][1] = -0.125
        rf_set(ACC1, 2, 2, 32'h40E0_0000);                           // acc1[2][2] = 7.0
        rf_set(ACC1, 2, 3, 32'h4780_0000);                           // acc1[2][3] = 65536.0
        rf_set(ACC1, 3, 0, 32'h4070_0000);                           // acc1[3][0] = 3.75
        rf_set(ACC1, 3, 1, 32'hC100_0000);                           // acc1[3][1] = -8.0
        rf_set(ACC1, 3, 2, 32'h3F00_0000);                           // acc1[3][2] = 0.5
        rf_set(ACC1, 3, 3, 32'h4640_E400);                           // acc1[3][3] = 12345.0
        // nap acc2 (ms1):
        rf_set(ACC2, 0, 0, 32'h3F00_0000);                           // acc2[0][0] = 0.5
        rf_set(ACC2, 0, 1, 32'hC000_0000);                           // acc2[0][1] = -2.0
        rf_set(ACC2, 0, 2, 32'h3FC0_0000);                           // acc2[0][2] = 1.5
        rf_set(ACC2, 0, 3, 32'h4080_0000);                           // acc2[0][3] = 4.0
        rf_set(ACC2, 1, 0, 32'h4020_0000);                           // acc2[1][0] = 2.5
        rf_set(ACC2, 1, 1, 32'h3F40_0000);                           // acc2[1][1] = 0.75
        rf_set(ACC2, 1, 2, 32'hC120_0000);                           // acc2[1][2] = -10.0
        rf_set(ACC2, 1, 3, 32'h3C23_D70A);                           // acc2[1][3] = 0.00999999978
        rf_set(ACC2, 2, 0, 32'h3F00_0000);                           // acc2[2][0] = 0.5
        rf_set(ACC2, 2, 1, 32'h4100_0000);                           // acc2[2][1] = 8.0
        rf_set(ACC2, 2, 2, 32'hC040_0000);                           // acc2[2][2] = -3.0
        rf_set(ACC2, 2, 3, 32'h4480_0000);                           // acc2[2][3] = 1024.0
        rf_set(ACC2, 3, 0, 32'hC070_0000);                           // acc2[3][0] = -3.75
        rf_set(ACC2, 3, 1, 32'h4000_0000);                           // acc2[3][1] = 2.0
        rf_set(ACC2, 3, 2, 32'h3F00_0000);                           // acc2[3][2] = 0.5
        rf_set(ACC2, 3, 3, 32'hBF80_0000);                           // acc2[3][3] = -1.0
        run_insn("mfmin.s.mm acc0, acc1, acc2", enc_ew(FUNC4, 2'b10, 3'd7, ACC1, ACC2, ACC0), 0, 0); // phat lenh
        expect_fp(ACC0, ACC1, ACC2);                                 // tinh ket qua + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_fflags();                                              // so sanh fflags
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): tile 4x4, so FP32 ngau nhien (kiem tra lam tron RNE)
        // ----------------------------------------------------------------------
        case_begin("02", "normal: tile 4x4, so FP32 ngau nhien (kiem tra lam tron RNE)");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        rf_fill_fp_rand(ACC2);                                       // ms2 = acc2 ngau nhien
        rf_fill_fp_rand(ACC3);                                       // ms1 = acc3 ngau nhien
        run_insn("mfmin.s.mm acc1, acc2, acc3", enc_ew(FUNC4, 2'b10, 3'd7, ACC2, ACC3, ACC1), 0, 0); // phat lenh
        expect_fp(ACC1, ACC2, ACC3);                                 // tinh ket qua + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_fflags();                                              // so sanh fflags
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): tile chua day M=2 N=3, so ngau nhien; ngoai tile agnostic
        // ----------------------------------------------------------------------
        case_begin("03", "normal: tile chua day M=2 N=3, so ngau nhien; ngoai tile agnostic");
        set_tile(2, 3, 4);                                           // mtilem = 2, mtilen = 3
        rf_fill_fp_rand(ACC1);                                       // ms2 = acc1
        rf_fill_fp_rand(ACC2);                                       // ms1 = acc2
        rf_fill_rand(ACC0, seed);                                    // md = acc0 (gia tri cu)
        run_insn("mfmin.s.mm acc0, acc1, acc2", enc_ew(FUNC4, 2'b10, 3'd7, ACC1, ACC2, ACC0), 0, 0); // phat lenh
        expect_fp(ACC0, ACC1, ACC2);                                 // tinh ket qua + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_fflags();                                              // so sanh fflags
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): gia tri dac biet: +-0, +-inf, qNaN, sNaN, FLT_MAX, subnormal (kiem tra NaN canonical + co NV/OF)
        // ----------------------------------------------------------------------
        case_begin("04", "edge: gia tri dac biet: +-0, +-inf, qNaN, sNaN, FLT_MAX, subnormal (kiem tra NaN canonical + co NV/OF)");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        // nap acc1 (ms2):
        rf_set(ACC1, 0, 0, 32'h0000_0000);                           // acc1[0][0] = +0.0
        rf_set(ACC1, 0, 1, 32'h8000_0000);                           // acc1[0][1] = -0.0
        rf_set(ACC1, 0, 2, 32'h7F80_0000);                           // acc1[0][2] = +inf
        rf_set(ACC1, 0, 3, 32'hFF80_0000);                           // acc1[0][3] = -inf
        rf_set(ACC1, 1, 0, 32'h7FC0_0000);                           // acc1[1][0] = qNaN
        rf_set(ACC1, 1, 1, 32'h7F80_0001);                           // acc1[1][1] = sNaN
        rf_set(ACC1, 1, 2, 32'h3F80_0000);                           // acc1[1][2] = 1.0
        rf_set(ACC1, 1, 3, 32'hBF80_0000);                           // acc1[1][3] = -1.0
        rf_set(ACC1, 2, 0, 32'h7F7F_FFFF);                           // acc1[2][0] = +FLT_MAX
        rf_set(ACC1, 2, 1, 32'hFF7F_FFFF);                           // acc1[2][1] = -FLT_MAX
        rf_set(ACC1, 2, 2, 32'h0000_0001);                           // acc1[2][2] = +min subnormal 2^-149
        rf_set(ACC1, 2, 3, 32'h007F_FFFF);                           // acc1[2][3] = +max subnormal
        rf_set(ACC1, 3, 0, 32'h0080_0000);                           // acc1[3][0] = +FLT_MIN (2^-126)
        rf_set(ACC1, 3, 1, 32'h4040_0000);                           // acc1[3][1] = 3.0
        rf_set(ACC1, 3, 2, 32'h8000_0000);                           // acc1[3][2] = -0.0
        rf_set(ACC1, 3, 3, 32'h7F80_0000);                           // acc1[3][3] = +inf
        // nap acc2 (ms1):
        rf_set(ACC2, 0, 0, 32'h8000_0000);                           // acc2[0][0] = -0.0
        rf_set(ACC2, 0, 1, 32'h8000_0000);                           // acc2[0][1] = -0.0
        rf_set(ACC2, 0, 2, 32'hFF80_0000);                           // acc2[0][2] = -inf
        rf_set(ACC2, 0, 3, 32'hFF80_0000);                           // acc2[0][3] = -inf
        rf_set(ACC2, 1, 0, 32'h3F80_0000);                           // acc2[1][0] = 1.0
        rf_set(ACC2, 1, 1, 32'h3F80_0000);                           // acc2[1][1] = 1.0
        rf_set(ACC2, 1, 2, 32'h7FC0_0000);                           // acc2[1][2] = qNaN
        rf_set(ACC2, 1, 3, 32'h7F80_0001);                           // acc2[1][3] = sNaN
        rf_set(ACC2, 2, 0, 32'h7F7F_FFFF);                           // acc2[2][0] = +FLT_MAX
        rf_set(ACC2, 2, 1, 32'h7F7F_FFFF);                           // acc2[2][1] = +FLT_MAX
        rf_set(ACC2, 2, 2, 32'h0000_0001);                           // acc2[2][2] = +min subnormal 2^-149
        rf_set(ACC2, 2, 3, 32'h8000_0001);                           // acc2[2][3] = -min subnormal 2^-149
        rf_set(ACC2, 3, 0, 32'h8080_0000);                           // acc2[3][0] = -FLT_MIN (2^-126)
        rf_set(ACC2, 3, 1, 32'h0000_0000);                           // acc2[3][1] = +0.0
        rf_set(ACC2, 3, 2, 32'h0000_0000);                           // acc2[3][2] = +0.0
        rf_set(ACC2, 3, 3, 32'h0000_0000);                           // acc2[3][3] = +0.0
        run_insn("mfmin.s.mm acc0, acc1, acc2", enc_ew(FUNC4, 2'b10, 3'd7, ACC1, ACC2, ACC0), 0, 0); // phat lenh
        expect_fp(ACC0, ACC1, ACC2);                                 // tinh ket qua + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_fflags();                                              // so sanh fflags
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): lam tron hoa (tie-to-even), tran so, underflow ve subnormal/0, triet tieu -> +0
        // ----------------------------------------------------------------------
        case_begin("05", "edge: lam tron hoa (tie-to-even), tran so, underflow ve subnormal/0, triet tieu -> +0");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        // nap acc1 (ms2):
        rf_set(ACC1, 0, 0, 32'h3F80_0000);                           // acc1[0][0] = 1.0
        rf_set(ACC1, 0, 1, 32'h3F80_0000);                           // acc1[0][1] = 1.0
        rf_set(ACC1, 0, 2, 32'h7F7F_FFFF);                           // acc1[0][2] = +FLT_MAX
        rf_set(ACC1, 0, 3, 32'h0080_0000);                           // acc1[0][3] = +FLT_MIN (2^-126)
        rf_set(ACC1, 1, 0, 32'h0000_0001);                           // acc1[1][0] = +min subnormal 2^-149
        rf_set(ACC1, 1, 1, 32'h8000_0001);                           // acc1[1][1] = -min subnormal 2^-149
        rf_set(ACC1, 1, 2, 32'h7149_F2CA);                           // acc1[1][2] = 1.00000002e+30
        rf_set(ACC1, 1, 3, 32'h4040_0000);                           // acc1[1][3] = 3.0
        rf_set(ACC1, 2, 0, 32'hBFC0_0000);                           // acc1[2][0] = -1.5
        rf_set(ACC1, 2, 1, 32'h3F80_0001);                           // acc1[2][1] = 1.00000012
        rf_set(ACC1, 2, 2, 32'h1A00_0000);                           // acc1[2][2] = 2.64697796e-23
        rf_set(ACC1, 2, 3, 32'h5F80_0000);                           // acc1[2][3] = 1.84467441e+19
        rf_set(ACC1, 3, 0, 32'h8000_0000);                           // acc1[3][0] = -0.0
        rf_set(ACC1, 3, 1, 32'h0000_0000);                           // acc1[3][1] = +0.0
        rf_set(ACC1, 3, 2, 32'h0080_0001);                           // acc1[3][2] = 1.17549449e-38
        rf_set(ACC1, 3, 3, 32'h3F80_0000);                           // acc1[3][3] = 1.0
        // nap acc2 (ms1):
        rf_set(ACC2, 0, 0, 32'h3380_0000);                           // acc2[0][0] = 5.96046448e-08
        rf_set(ACC2, 0, 1, 32'h3440_0000);                           // acc2[0][1] = 1.78813934e-07
        rf_set(ACC2, 0, 2, 32'h7F7F_FFFF);                           // acc2[0][2] = +FLT_MAX
        rf_set(ACC2, 0, 3, 32'h8000_0001);                           // acc2[0][3] = -min subnormal 2^-149
        rf_set(ACC2, 1, 0, 32'h0000_0001);                           // acc2[1][0] = +min subnormal 2^-149
        rf_set(ACC2, 1, 1, 32'h8000_0001);                           // acc2[1][1] = -min subnormal 2^-149
        rf_set(ACC2, 1, 2, 32'h3F80_0000);                           // acc2[1][2] = 1.0
        rf_set(ACC2, 1, 3, 32'h3EAA_AAAB);                           // acc2[1][3] = 0.333333343
        rf_set(ACC2, 2, 0, 32'h3FC0_0000);                           // acc2[2][0] = 1.5
        rf_set(ACC2, 2, 1, 32'h3F80_0001);                           // acc2[2][1] = 1.00000012
        rf_set(ACC2, 2, 2, 32'h1A00_0000);                           // acc2[2][2] = 2.64697796e-23
        rf_set(ACC2, 2, 3, 32'h5F80_0000);                           // acc2[2][3] = 1.84467441e+19
        rf_set(ACC2, 3, 0, 32'h8000_0000);                           // acc2[3][0] = -0.0
        rf_set(ACC2, 3, 1, 32'h8000_0000);                           // acc2[3][1] = -0.0
        rf_set(ACC2, 3, 2, 32'h8080_0000);                           // acc2[3][2] = -FLT_MIN (2^-126)
        rf_set(ACC2, 3, 3, 32'hBF80_0000);                           // acc2[3][3] = -1.0
        run_insn("mfmin.s.mm acc3, acc1, acc2", enc_ew(FUNC4, 2'b10, 3'd7, ACC1, ACC2, ACC3), 0, 0); // phat lenh
        expect_fp(ACC3, ACC1, ACC2);                                 // tinh ket qua + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_fflags();                                              // so sanh fflags
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): trung thanh ghi md = ms1 = ms2 (acc3 OP acc3)
        // ----------------------------------------------------------------------
        case_begin("06", "edge: trung thanh ghi md = ms1 = ms2 (acc3 OP acc3)");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        rf_fill_fp_rand(ACC3);                                       // md = ms1 = ms2 = acc3
        run_insn("mfmin.s.mm acc3, acc3, acc3", enc_ew(FUNC4, 2'b10, 3'd7, ACC3, ACC3, ACC3), 0, 0); // phat lenh
        expect_fp(ACC3, ACC3, ACC3);                                 // tinh ket qua + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_fflags();                                              // so sanh fflags
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): tile rong mtilem = 0: khong tinh phan tu nao, fflags = 0
        // ----------------------------------------------------------------------
        case_begin("07", "edge: tile rong mtilem = 0: khong tinh phan tu nao, fflags = 0");
        set_tile(0, 4, 4);                                           // mtilem = 0, mtilen = 4
        rf_fill_fp_rand(ACC1);                                       // ms2 = acc1
        rf_fill_fp_rand(ACC2);                                       // ms1 = acc2
        run_insn("mfmin.s.mm acc0, acc1, acc2", enc_ew(FUNC4, 2'b10, 3'd7, ACC1, ACC2, ACC0), 0, 0); // phat lenh
        expect_fp(ACC0, ACC1, ACC2);                                 // tinh ket qua + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_fflags();                                              // so sanh fflags
        case_end();

        // ----------------------------------------------------------------------
        // CASE 08 (edge): cau hinh vuot gioi han msettilemi 6 / msettileni 5 -> illegal, khong ghi md (proposal 5.5.2)
        // ----------------------------------------------------------------------
        case_begin("08", "edge: cau hinh vuot gioi han msettilemi 6 / msettileni 5 -> illegal, khong ghi md (proposal 5.5.2)");
        set_tile(6, 5, 4);                                           // mtilem = 6, mtilen = 5 (vuot gioi han 4x4)
        rf_fill_fp_rand(ACC1);                                       // ms2 = acc1
        rf_fill_fp_rand(ACC2);                                       // ms1 = acc2
        exp_flags = 5'b0;                                            // lenh illegal khong bao co
        run_insn("mfmin.s.mm acc0, acc1, acc2", enc_ew(FUNC4, 2'b10, 3'd7, ACC1, ACC2, ACC0), 0, 0); // phat lenh
        expect_accept(1);                                            // encoding hop le, hoan thanh voi co illegal
        check_val("fp_ew_illegal", 32'd1, {31'b0, dut.fp_ew_illegal}); // tile vuot gioi han -> illegal
        check_all_regs();                                            // khong ghi md, 8 thanh ghi giu nguyen
        check_fflags();                                              // fflags = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 09 (edge): dang .mv.i (imm3 = 0) cua lenh FP chua duoc ho tro -> DUT phai tu choi
        // ----------------------------------------------------------------------
        case_begin("09", "edge: dang .mv.i (imm3 = 0) cua lenh FP chua duoc ho tro -> DUT phai tu choi");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        rf_fill_fp_rand(ACC1);                                       // ms2 = acc1
        rf_fill_fp_rand(ACC2);                                       // ms1 = acc2
        run_insn("mfmin.s.mm acc0, acc1, acc2", enc_ew(FUNC4, 2'b10, 3'd0, ACC1, ACC2, ACC0), 0, 0); // phat lenh
        expect_accept(0);                                            // encoding khong ho tro -> phai bi tu choi
        check_all_regs();                                            // trang thai khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 10 (edge): do rong FP16 (s_size = d_size = 01, ban .h) chua ho tro -> DUT phai tu choi
        // ----------------------------------------------------------------------
        case_begin("10", "edge: do rong FP16 (s_size = d_size = 01, ban .h) chua ho tro -> DUT phai tu choi");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        run_insn("mfmin.s.mm acc0, acc1, acc2", enc_raw(FUNC4, 2'b10, 3'd7, ACC1, 2'b01, ACC2, 3'b001, 2'b01, ACC0), 0, 0); // phat lenh
        expect_accept(0);                                            // encoding khong ho tro -> phai bi tu choi
        check_all_regs();                                            // trang thai khong doi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
