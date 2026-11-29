`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mfmacc.s
// Nhom lenh      : Matrix multiplication floating-point (FP32 -> FP32)
// Cu phap        : mfmacc.s md, ms2, ms1
// Ngu nghia      : md(acc) = md + ms1(tile A, MxK) * ms2(tile B chuyen vi NxK)^T, FP32, RNE
//                  M, N, K <= 4 (TRLEN = 128 bit = 4 phan tu FP32)
// Encoding       : func4=0000 | uop=10 | size_sup=000 | ms2 | s_size=10 | ms1 | func3=000 | d_size=10 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// fflags / illegal kiem tra qua tin hieu noi dut.fp_mac_fflags, dut.fp_mac_illegal.
// Danh sach case :
//   01 [normal] M=N=K=4, so nguyen nho/so 2^-n -> ket qua chinh xac, de doc
//   02 [normal] M=N=K=4, A/B/C ngau nhien (kiem tra lam tron moi buoc FMA)
//   03 [normal] tile chua day M=3 N=2 K=3, ngau nhien; ngoai tile agnostic
//   04 [normal] K = 1: C += A[:,0] * B[:,0]^T (tich ngoai)
//   05 [edge  ] gia tri dac biet: inf*0 -> NaN (NV), inf-inf, NaN lan truyen, -0 + -0
//   06 [edge  ] triet tieu lon: 1e20 + 1 - 1e20 (ket qua phu thuoc thu tu cong, so voi thu tu DiP)
//   07 [edge  ] tran so -> +inf (OF|NX), underflow -> subnormal (UF|NX)
//   08 [edge  ] K = 8 > 4 (vuot TRLEN) -> cau hinh illegal: khong ghi C, fp_mac_illegal = 1
//   09 [edge  ] M = 0: khong co phan tu nao -> C giu nguyen, fflags = 0
//   10 [edge  ] ms1 = ms2 = tr3 (C += A * A^T), md = acc3
//   11 [edge  ] bien the mfmacc.s.h (s_size = 01, nguon FP16) chua ho tro -> phai tu choi
// Ket qua        : mfmacc.s.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mfmacc_s;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    logic [4:0] exp_flags;      // fflags mong doi {NV, DZ, OF, UF, NX}

    // ------------------------------------------------------------------
    // Ket qua mong doi mfmacc.s (tu pre_rf):
    //   C[i][j] = chuoi FMA: acc = C ; acc = fma(A[i][k], B[j][k], acc)
    //   moi FMA lam tron RNE 1 lan (dac ta: "rounding after addition to accumulator").
    //   Dac ta cho phep thu tu cong tuy y (unordered sum); RTL (mang DiP 4x4) cong
    //   theo thu tu k = j, j+1, j+2, j+3 (mod 4) -> reference dung dung thu tu do.
    //   A = ms1 (tile, hang i, word k), B = ms2 (tile chuyen vi, hang j, word k).
    //   Hop le khi M, N, K <= 4 (1 hang tile = 4 phan tu FP32); ngoai tile: agnostic.
    // ------------------------------------------------------------------
    task automatic expect_fmac(input logic [2:0] md, input logic [2:0] ms1, input logic [2:0] ms2);
        logic [31:0] acc;
        logic [36:0] r;
        int k;
        exp_flags = 5'b0;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                if (i < exp_mtilem && j < exp_mtilen) begin
                    acc = pre_rf[md][i][j];
                    for (int t = 0; t < 4; t++) begin
                        k = (j + t) % 4;
                        if (k < exp_mtilek) begin
                            r = ref_fma32(pre_rf[ms1][i][k], pre_rf[ms2][j][k], acc);
                            acc = r[31:0];
                            exp_flags = exp_flags | r[36:32];
                        end
                    end
                    exp_rf[md][i][j] = acc;
                end else begin
                    care_rf[md][i][j] = 32'h0;
                end
            end
        dbg_mode = DBG_MAC; dbg_md = md; dbg_ms1 = ms1; dbg_ms2 = ms2; dbg_k = exp_mtilek;
    endtask

    // Nap thanh ghi bang so FP32 ngau nhien
    task automatic rf_fill_fp_rand(input logic [2:0] id);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                seed = lcg_next(seed);
                rf_set(id, i, j, fp_from_rand(seed));
            end
    endtask

    // fflags + co illegal cua don vi FP MAC (tin hieu noi dut.fp_mac_*)
    task automatic check_status(input bit exp_illegal);
        check_val("fflags {NV,DZ,OF,UF,NX}", {27'b0, exp_flags}, {27'b0, dut.fp_mac_fflags});
        check_val("fp_mac_illegal", {31'b0, exp_illegal}, {31'b0, dut.fp_mac_illegal});
    endtask

    initial begin
        tb_begin("mfmacc.s", "mfmacc.s.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h27D4_4D92;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): M=N=K=4, so nguyen nho/so 2^-n -> ket qua chinh xac, de doc
        // ----------------------------------------------------------------------
        case_begin("01", "normal: M=N=K=4, so nguyen nho/so 2^-n -> ket qua chinh xac, de doc");
        set_tile(4, 4, 4);                                           // M = 4, N = 4, K = 4
        // nap tr0 (A = ms1):
        rf_set(TR0, 0, 0, 32'h3F80_0000);                            // tr0[0][0] = 1.0
        rf_set(TR0, 0, 1, 32'h4000_0000);                            // tr0[0][1] = 2.0
        rf_set(TR0, 0, 2, 32'h4040_0000);                            // tr0[0][2] = 3.0
        rf_set(TR0, 0, 3, 32'h4080_0000);                            // tr0[0][3] = 4.0
        rf_set(TR0, 1, 0, 32'h0000_0000);                            // tr0[1][0] = +0.0
        rf_set(TR0, 1, 1, 32'h3F80_0000);                            // tr0[1][1] = 1.0
        rf_set(TR0, 1, 2, 32'h0000_0000);                            // tr0[1][2] = +0.0
        rf_set(TR0, 1, 3, 32'h3F80_0000);                            // tr0[1][3] = 1.0
        rf_set(TR0, 2, 0, 32'hBF80_0000);                            // tr0[2][0] = -1.0
        rf_set(TR0, 2, 1, 32'hC000_0000);                            // tr0[2][1] = -2.0
        rf_set(TR0, 2, 2, 32'hC040_0000);                            // tr0[2][2] = -3.0
        rf_set(TR0, 2, 3, 32'hC080_0000);                            // tr0[2][3] = -4.0
        rf_set(TR0, 3, 0, 32'h3F00_0000);                            // tr0[3][0] = 0.5
        rf_set(TR0, 3, 1, 32'h3E80_0000);                            // tr0[3][1] = 0.25
        rf_set(TR0, 3, 2, 32'h4000_0000);                            // tr0[3][2] = 2.0
        rf_set(TR0, 3, 3, 32'h4100_0000);                            // tr0[3][3] = 8.0
        // nap tr1 (B = ms2, hang j = cot j):
        rf_set(TR1, 0, 0, 32'h3F80_0000);                            // tr1[0][0] = 1.0
        rf_set(TR1, 0, 1, 32'h0000_0000);                            // tr1[0][1] = +0.0
        rf_set(TR1, 0, 2, 32'h0000_0000);                            // tr1[0][2] = +0.0
        rf_set(TR1, 0, 3, 32'h0000_0000);                            // tr1[0][3] = +0.0
        rf_set(TR1, 1, 0, 32'h0000_0000);                            // tr1[1][0] = +0.0
        rf_set(TR1, 1, 1, 32'h3F80_0000);                            // tr1[1][1] = 1.0
        rf_set(TR1, 1, 2, 32'h0000_0000);                            // tr1[1][2] = +0.0
        rf_set(TR1, 1, 3, 32'h0000_0000);                            // tr1[1][3] = +0.0
        rf_set(TR1, 2, 0, 32'h3F80_0000);                            // tr1[2][0] = 1.0
        rf_set(TR1, 2, 1, 32'h3F80_0000);                            // tr1[2][1] = 1.0
        rf_set(TR1, 2, 2, 32'h3F80_0000);                            // tr1[2][2] = 1.0
        rf_set(TR1, 2, 3, 32'h3F80_0000);                            // tr1[2][3] = 1.0
        rf_set(TR1, 3, 0, 32'h4000_0000);                            // tr1[3][0] = 2.0
        rf_set(TR1, 3, 1, 32'hBF80_0000);                            // tr1[3][1] = -1.0
        rf_set(TR1, 3, 2, 32'h3F00_0000);                            // tr1[3][2] = 0.5
        rf_set(TR1, 3, 3, 32'hBE80_0000);                            // tr1[3][3] = -0.25
        // nap acc0 (C = md):
        rf_set(ACC0, 0, 0, 32'h0000_0000);                           // acc0[0][0] = +0.0
        rf_set(ACC0, 0, 1, 32'h0000_0000);                           // acc0[0][1] = +0.0
        rf_set(ACC0, 0, 2, 32'h0000_0000);                           // acc0[0][2] = +0.0
        rf_set(ACC0, 0, 3, 32'h0000_0000);                           // acc0[0][3] = +0.0
        rf_set(ACC0, 1, 0, 32'h4120_0000);                           // acc0[1][0] = 10.0
        rf_set(ACC0, 1, 1, 32'h41A0_0000);                           // acc0[1][1] = 20.0
        rf_set(ACC0, 1, 2, 32'h41F0_0000);                           // acc0[1][2] = 30.0
        rf_set(ACC0, 1, 3, 32'h4220_0000);                           // acc0[1][3] = 40.0
        rf_set(ACC0, 2, 0, 32'h3F00_0000);                           // acc0[2][0] = 0.5
        rf_set(ACC0, 2, 1, 32'hBF00_0000);                           // acc0[2][1] = -0.5
        rf_set(ACC0, 2, 2, 32'h3FC0_0000);                           // acc0[2][2] = 1.5
        rf_set(ACC0, 2, 3, 32'hBFC0_0000);                           // acc0[2][3] = -1.5
        rf_set(ACC0, 3, 0, 32'h42C8_0000);                           // acc0[3][0] = 100.0
        rf_set(ACC0, 3, 1, 32'h4348_0000);                           // acc0[3][1] = 200.0
        rf_set(ACC0, 3, 2, 32'h4396_0000);                           // acc0[3][2] = 300.0
        rf_set(ACC0, 3, 3, 32'h43C8_0000);                           // acc0[3][3] = 400.0
        run_insn("mfmacc.s acc0, tr1, tr0", enc_mma(4'b0000, 3'b000, TR1, 2'b10, TR0, 2'b10, ACC0), 0, 0); // phat lenh
        expect_fmac(ACC0, TR0, TR1);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): M=N=K=4, A/B/C ngau nhien (kiem tra lam tron moi buoc FMA)
        // ----------------------------------------------------------------------
        case_begin("02", "normal: M=N=K=4, A/B/C ngau nhien (kiem tra lam tron moi buoc FMA)");
        set_tile(4, 4, 4);                                           // M = 4, N = 4, K = 4
        rf_fill_fp_rand(TR2);                                        // A = tr2
        rf_fill_fp_rand(TR3);                                        // B = tr3
        rf_fill_fp_rand(ACC1);                                       // C = acc1
        run_insn("mfmacc.s acc1, tr3, tr2", enc_mma(4'b0000, 3'b000, TR3, 2'b10, TR2, 2'b10, ACC1), 0, 0); // phat lenh
        expect_fmac(ACC1, TR2, TR3);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): tile chua day M=3 N=2 K=3, ngau nhien; ngoai tile agnostic
        // ----------------------------------------------------------------------
        case_begin("03", "normal: tile chua day M=3 N=2 K=3, ngau nhien; ngoai tile agnostic");
        set_tile(3, 2, 3);                                           // M = 3, N = 2, K = 3
        rf_fill_fp_rand(TR0);                                        // A = tr0
        rf_fill_fp_rand(TR1);                                        // B = tr1
        rf_fill_fp_rand(ACC2);                                       // C = acc2
        run_insn("mfmacc.s acc2, tr1, tr0", enc_mma(4'b0000, 3'b000, TR1, 2'b10, TR0, 2'b10, ACC2), 0, 0); // phat lenh
        expect_fmac(ACC2, TR0, TR1);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (normal): K = 1: C += A[:,0] * B[:,0]^T (tich ngoai)
        // ----------------------------------------------------------------------
        case_begin("04", "normal: K = 1: C += A[:,0] * B[:,0]^T (tich ngoai)");
        set_tile(4, 4, 1);                                           // M = 4, N = 4, K = 1
        rf_fill_fp_rand(TR1);                                        // A = tr1
        rf_fill_fp_rand(TR2);                                        // B = tr2
        rf_fill_fp_rand(ACC3);                                       // C = acc3
        run_insn("mfmacc.s acc3, tr2, tr1", enc_mma(4'b0000, 3'b000, TR2, 2'b10, TR1, 2'b10, ACC3), 0, 0); // phat lenh
        expect_fmac(ACC3, TR1, TR2);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): gia tri dac biet: inf*0 -> NaN (NV), inf-inf, NaN lan truyen, -0 + -0
        // ----------------------------------------------------------------------
        case_begin("05", "edge: gia tri dac biet: inf*0 -> NaN (NV), inf-inf, NaN lan truyen, -0 + -0");
        set_tile(4, 4, 4);                                           // M = 4, N = 4, K = 4
        // nap tr0 (A = ms1):
        rf_set(TR0, 0, 0, 32'h7F80_0000);                            // tr0[0][0] = +inf
        rf_set(TR0, 0, 1, 32'h3F80_0000);                            // tr0[0][1] = 1.0
        rf_set(TR0, 0, 2, 32'h3F80_0000);                            // tr0[0][2] = 1.0
        rf_set(TR0, 0, 3, 32'h3F80_0000);                            // tr0[0][3] = 1.0
        rf_set(TR0, 1, 0, 32'h3F80_0000);                            // tr0[1][0] = 1.0
        rf_set(TR0, 1, 1, 32'h3F80_0000);                            // tr0[1][1] = 1.0
        rf_set(TR0, 1, 2, 32'h3F80_0000);                            // tr0[1][2] = 1.0
        rf_set(TR0, 1, 3, 32'h3F80_0000);                            // tr0[1][3] = 1.0
        rf_set(TR0, 2, 0, 32'h8000_0000);                            // tr0[2][0] = -0.0
        rf_set(TR0, 2, 1, 32'h8000_0000);                            // tr0[2][1] = -0.0
        rf_set(TR0, 2, 2, 32'h8000_0000);                            // tr0[2][2] = -0.0
        rf_set(TR0, 2, 3, 32'h8000_0000);                            // tr0[2][3] = -0.0
        rf_set(TR0, 3, 0, 32'h7FC0_0000);                            // tr0[3][0] = qNaN
        rf_set(TR0, 3, 1, 32'h4000_0000);                            // tr0[3][1] = 2.0
        rf_set(TR0, 3, 2, 32'h4040_0000);                            // tr0[3][2] = 3.0
        rf_set(TR0, 3, 3, 32'h4080_0000);                            // tr0[3][3] = 4.0
        // nap tr1 (B = ms2):
        rf_set(TR1, 0, 0, 32'h0000_0000);                            // tr1[0][0] = +0.0
        rf_set(TR1, 0, 1, 32'h3F80_0000);                            // tr1[0][1] = 1.0
        rf_set(TR1, 0, 2, 32'h3F80_0000);                            // tr1[0][2] = 1.0
        rf_set(TR1, 0, 3, 32'h3F80_0000);                            // tr1[0][3] = 1.0
        rf_set(TR1, 1, 0, 32'h3F80_0000);                            // tr1[1][0] = 1.0
        rf_set(TR1, 1, 1, 32'h3F80_0000);                            // tr1[1][1] = 1.0
        rf_set(TR1, 1, 2, 32'h3F80_0000);                            // tr1[1][2] = 1.0
        rf_set(TR1, 1, 3, 32'h3F80_0000);                            // tr1[1][3] = 1.0
        rf_set(TR1, 2, 0, 32'h3F80_0000);                            // tr1[2][0] = 1.0
        rf_set(TR1, 2, 1, 32'h3F80_0000);                            // tr1[2][1] = 1.0
        rf_set(TR1, 2, 2, 32'h3F80_0000);                            // tr1[2][2] = 1.0
        rf_set(TR1, 2, 3, 32'h3F80_0000);                            // tr1[2][3] = 1.0
        rf_set(TR1, 3, 0, 32'h3F80_0000);                            // tr1[3][0] = 1.0
        rf_set(TR1, 3, 1, 32'h7F80_0001);                            // tr1[3][1] = sNaN
        rf_set(TR1, 3, 2, 32'h3F80_0000);                            // tr1[3][2] = 1.0
        rf_set(TR1, 3, 3, 32'h3F80_0000);                            // tr1[3][3] = 1.0
        // nap acc0 (C = md):
        rf_set(ACC0, 0, 0, 32'h3F80_0000);                           // acc0[0][0] = 1.0
        rf_set(ACC0, 0, 1, 32'h3F80_0000);                           // acc0[0][1] = 1.0
        rf_set(ACC0, 0, 2, 32'h3F80_0000);                           // acc0[0][2] = 1.0
        rf_set(ACC0, 0, 3, 32'h3F80_0000);                           // acc0[0][3] = 1.0
        rf_set(ACC0, 1, 0, 32'hFF80_0000);                           // acc0[1][0] = -inf
        rf_set(ACC0, 1, 1, 32'h7F80_0000);                           // acc0[1][1] = +inf
        rf_set(ACC0, 1, 2, 32'h40A0_0000);                           // acc0[1][2] = 5.0
        rf_set(ACC0, 1, 3, 32'hC0A0_0000);                           // acc0[1][3] = -5.0
        rf_set(ACC0, 2, 0, 32'h8000_0000);                           // acc0[2][0] = -0.0
        rf_set(ACC0, 2, 1, 32'h0000_0000);                           // acc0[2][1] = +0.0
        rf_set(ACC0, 2, 2, 32'h8000_0000);                           // acc0[2][2] = -0.0
        rf_set(ACC0, 2, 3, 32'h3F80_0000);                           // acc0[2][3] = 1.0
        rf_set(ACC0, 3, 0, 32'h3F80_0000);                           // acc0[3][0] = 1.0
        rf_set(ACC0, 3, 1, 32'h3F80_0000);                           // acc0[3][1] = 1.0
        rf_set(ACC0, 3, 2, 32'h3F80_0000);                           // acc0[3][2] = 1.0
        rf_set(ACC0, 3, 3, 32'h3F80_0000);                           // acc0[3][3] = 1.0
        run_insn("mfmacc.s acc0, tr1, tr0", enc_mma(4'b0000, 3'b000, TR1, 2'b10, TR0, 2'b10, ACC0), 0, 0); // phat lenh
        expect_fmac(ACC0, TR0, TR1);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): triet tieu lon: 1e20 + 1 - 1e20 (ket qua phu thuoc thu tu cong, so voi thu tu DiP)
        // ----------------------------------------------------------------------
        case_begin("06", "edge: triet tieu lon: 1e20 + 1 - 1e20 (ket qua phu thuoc thu tu cong, so voi thu tu DiP)");
        set_tile(4, 4, 4);                                           // M = 4, N = 4, K = 4
        // nap tr2 (A = ms1):
        rf_set(TR2, 0, 0, 32'h60AD_78EC);                            // tr2[0][0] = 1.00000002e+20
        rf_set(TR2, 0, 1, 32'h3F80_0000);                            // tr2[0][1] = 1.0
        rf_set(TR2, 0, 2, 32'hE0AD_78EC);                            // tr2[0][2] = -1.00000002e+20
        rf_set(TR2, 0, 3, 32'h3F80_0000);                            // tr2[0][3] = 1.0
        rf_set(TR2, 1, 0, 32'h3F80_0000);                            // tr2[1][0] = 1.0
        rf_set(TR2, 1, 1, 32'h60AD_78EC);                            // tr2[1][1] = 1.00000002e+20
        rf_set(TR2, 1, 2, 32'h3F80_0000);                            // tr2[1][2] = 1.0
        rf_set(TR2, 1, 3, 32'hE0AD_78EC);                            // tr2[1][3] = -1.00000002e+20
        rf_set(TR2, 2, 0, 32'h4040_0000);                            // tr2[2][0] = 3.0
        rf_set(TR2, 2, 1, 32'hC040_0000);                            // tr2[2][1] = -3.0
        rf_set(TR2, 2, 2, 32'h3080_0000);                            // tr2[2][2] = 9.31322575e-10
        rf_set(TR2, 2, 3, 32'h3F80_0000);                            // tr2[2][3] = 1.0
        rf_set(TR2, 3, 0, 32'h3F80_0001);                            // tr2[3][0] = 1.00000012
        rf_set(TR2, 3, 1, 32'hBF80_0000);                            // tr2[3][1] = -1.0
        rf_set(TR2, 3, 2, 32'h3380_0000);                            // tr2[3][2] = 5.96046448e-08
        rf_set(TR2, 3, 3, 32'h3380_0000);                            // tr2[3][3] = 5.96046448e-08
        // nap tr3 (B = ms2):
        rf_set(TR3, 0, 0, 32'h3F80_0000);                            // tr3[0][0] = 1.0
        rf_set(TR3, 0, 1, 32'h3F80_0000);                            // tr3[0][1] = 1.0
        rf_set(TR3, 0, 2, 32'h3F80_0000);                            // tr3[0][2] = 1.0
        rf_set(TR3, 0, 3, 32'h3F80_0000);                            // tr3[0][3] = 1.0
        rf_set(TR3, 1, 0, 32'h3F80_0000);                            // tr3[1][0] = 1.0
        rf_set(TR3, 1, 1, 32'h3F80_0000);                            // tr3[1][1] = 1.0
        rf_set(TR3, 1, 2, 32'h3F80_0000);                            // tr3[1][2] = 1.0
        rf_set(TR3, 1, 3, 32'h3F80_0000);                            // tr3[1][3] = 1.0
        rf_set(TR3, 2, 0, 32'h3F80_0000);                            // tr3[2][0] = 1.0
        rf_set(TR3, 2, 1, 32'h3F80_0000);                            // tr3[2][1] = 1.0
        rf_set(TR3, 2, 2, 32'h3F80_0000);                            // tr3[2][2] = 1.0
        rf_set(TR3, 2, 3, 32'h3F80_0000);                            // tr3[2][3] = 1.0
        rf_set(TR3, 3, 0, 32'h3F80_0000);                            // tr3[3][0] = 1.0
        rf_set(TR3, 3, 1, 32'hBF80_0000);                            // tr3[3][1] = -1.0
        rf_set(TR3, 3, 2, 32'h3F80_0000);                            // tr3[3][2] = 1.0
        rf_set(TR3, 3, 3, 32'hBF80_0000);                            // tr3[3][3] = -1.0
        rf_fill(ACC0, 32'h0);                                        // C = +0
        run_insn("mfmacc.s acc0, tr3, tr2", enc_mma(4'b0000, 3'b000, TR3, 2'b10, TR2, 2'b10, ACC0), 0, 0); // phat lenh
        expect_fmac(ACC0, TR2, TR3);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): tran so -> +inf (OF|NX), underflow -> subnormal (UF|NX)
        // ----------------------------------------------------------------------
        case_begin("07", "edge: tran so -> +inf (OF|NX), underflow -> subnormal (UF|NX)");
        set_tile(4, 4, 4);                                           // M = 4, N = 4, K = 4
        // nap tr0 (A = ms1):
        rf_set(TR0, 0, 0, 32'h7F7F_FFFF);                            // tr0[0][0] = +FLT_MAX
        rf_set(TR0, 0, 1, 32'h7F7F_FFFF);                            // tr0[0][1] = +FLT_MAX
        rf_set(TR0, 0, 2, 32'h3F80_0000);                            // tr0[0][2] = 1.0
        rf_set(TR0, 0, 3, 32'h3F80_0000);                            // tr0[0][3] = 1.0
        rf_set(TR0, 1, 0, 32'h1C80_0000);                            // tr0[1][0] = 8.47032947e-22
        rf_set(TR0, 1, 1, 32'h1C80_0000);                            // tr0[1][1] = 8.47032947e-22
        rf_set(TR0, 1, 2, 32'h1C80_0000);                            // tr0[1][2] = 8.47032947e-22
        rf_set(TR0, 1, 3, 32'h1C80_0000);                            // tr0[1][3] = 8.47032947e-22
        rf_set(TR0, 2, 0, 32'h0080_0000);                            // tr0[2][0] = +FLT_MIN (2^-126)
        rf_set(TR0, 2, 1, 32'h0000_0001);                            // tr0[2][1] = +min subnormal 2^-149
        rf_set(TR0, 2, 2, 32'h3F00_0000);                            // tr0[2][2] = 0.5
        rf_set(TR0, 2, 3, 32'h3F00_0000);                            // tr0[2][3] = 0.5
        rf_set(TR0, 3, 0, 32'hFF7F_FFFF);                            // tr0[3][0] = -FLT_MAX
        rf_set(TR0, 3, 1, 32'h3F80_0000);                            // tr0[3][1] = 1.0
        rf_set(TR0, 3, 2, 32'h3F80_0000);                            // tr0[3][2] = 1.0
        rf_set(TR0, 3, 3, 32'h3F80_0000);                            // tr0[3][3] = 1.0
        // nap tr1 (B = ms2):
        rf_set(TR1, 0, 0, 32'h4000_0000);                            // tr1[0][0] = 2.0
        rf_set(TR1, 0, 1, 32'h4000_0000);                            // tr1[0][1] = 2.0
        rf_set(TR1, 0, 2, 32'h0000_0000);                            // tr1[0][2] = +0.0
        rf_set(TR1, 0, 3, 32'h0000_0000);                            // tr1[0][3] = +0.0
        rf_set(TR1, 1, 0, 32'h1C80_0000);                            // tr1[1][0] = 8.47032947e-22
        rf_set(TR1, 1, 1, 32'h1C80_0000);                            // tr1[1][1] = 8.47032947e-22
        rf_set(TR1, 1, 2, 32'h1C80_0000);                            // tr1[1][2] = 8.47032947e-22
        rf_set(TR1, 1, 3, 32'h1C80_0000);                            // tr1[1][3] = 8.47032947e-22
        rf_set(TR1, 2, 0, 32'h3F00_0000);                            // tr1[2][0] = 0.5
        rf_set(TR1, 2, 1, 32'h3F00_0000);                            // tr1[2][1] = 0.5
        rf_set(TR1, 2, 2, 32'h0080_0000);                            // tr1[2][2] = +FLT_MIN (2^-126)
        rf_set(TR1, 2, 3, 32'h0040_0000);                            // tr1[2][3] = 5.87747175e-39 (subnormal)
        rf_set(TR1, 3, 0, 32'h4080_0000);                            // tr1[3][0] = 4.0
        rf_set(TR1, 3, 1, 32'h0000_0000);                            // tr1[3][1] = +0.0
        rf_set(TR1, 3, 2, 32'h0000_0000);                            // tr1[3][2] = +0.0
        rf_set(TR1, 3, 3, 32'h0000_0000);                            // tr1[3][3] = +0.0
        rf_fill(ACC2, 32'h0);                                        // C = +0
        run_insn("mfmacc.s acc2, tr1, tr0", enc_mma(4'b0000, 3'b000, TR1, 2'b10, TR0, 2'b10, ACC2), 0, 0); // phat lenh
        expect_fmac(ACC2, TR0, TR1);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 08 (edge): K = 8 > 4 (vuot TRLEN) -> cau hinh illegal: khong ghi C, fp_mac_illegal = 1
        // ----------------------------------------------------------------------
        case_begin("08", "edge: K = 8 > 4 (vuot TRLEN) -> cau hinh illegal: khong ghi C, fp_mac_illegal = 1");
        set_tile(4, 4, 8);                                           // M = 4, N = 4, K = 8
        rf_fill_fp_rand(TR0);                                        // A = tr0
        rf_fill_fp_rand(TR1);                                        // B = tr1
        rf_fill_fp_rand(ACC1);                                       // C = acc1 (phai giu nguyen)
        run_insn("mfmacc.s acc1, tr1, tr0", enc_mma(4'b0000, 3'b000, TR1, 2'b10, TR0, 2'b10, ACC1), 0, 0); // phat lenh
        exp_flags = 5'b0;                                            // khong tinh toan -> fflags = 0, C giu nguyen
        expect_accept(1);                                            // lenh van hoan thanh (bao illegal)
        check_all_regs();                                            // C khong bi ghi
        check_status(1'b1);                                          // fp_mac_illegal phai = 1
        case_end();

        // ----------------------------------------------------------------------
        // CASE 09 (edge): M = 0: khong co phan tu nao -> C giu nguyen, fflags = 0
        // ----------------------------------------------------------------------
        case_begin("09", "edge: M = 0: khong co phan tu nao -> C giu nguyen, fflags = 0");
        set_tile(0, 4, 4);                                           // M = 0, N = 4, K = 4
        rf_fill_fp_rand(TR0);                                        // A = tr0
        rf_fill_fp_rand(TR1);                                        // B = tr1
        rf_fill_fp_rand(ACC0);                                       // C = acc0
        run_insn("mfmacc.s acc0, tr1, tr0", enc_mma(4'b0000, 3'b000, TR1, 2'b10, TR0, 2'b10, ACC0), 0, 0); // phat lenh
        expect_fmac(ACC0, TR0, TR1);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 10 (edge): ms1 = ms2 = tr3 (C += A * A^T), md = acc3
        // ----------------------------------------------------------------------
        case_begin("10", "edge: ms1 = ms2 = tr3 (C += A * A^T), md = acc3");
        set_tile(4, 4, 4);                                           // M = 4, N = 4, K = 4
        rf_fill_fp_rand(TR3);                                        // A = B = tr3
        rf_fill_fp_rand(ACC3);                                       // C = acc3
        run_insn("mfmacc.s acc3, tr3, tr3", enc_mma(4'b0000, 3'b000, TR3, 2'b10, TR3, 2'b10, ACC3), 0, 0); // phat lenh
        expect_fmac(ACC3, TR3, TR3);                                 // tinh C + fflags mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_status(1'b0);                                          // so sanh fflags, illegal = 0
        case_end();

        // ----------------------------------------------------------------------
        // CASE 11 (edge): bien the mfmacc.s.h (s_size = 01, nguon FP16) chua ho tro -> phai tu choi
        // ----------------------------------------------------------------------
        case_begin("11", "edge: bien the mfmacc.s.h (s_size = 01, nguon FP16) chua ho tro -> phai tu choi");
        set_tile(4, 4, 4);                                           // M = 4, N = 4, K = 4
        run_insn("mfmacc.s acc0, tr1, tr0", enc_mma(4'b0000, 3'b000, TR1, 2'b01, TR0, 2'b10, ACC0), 0, 0); // phat lenh
        expect_accept(0);                                            // encoding khong ho tro -> phai bi tu choi
        check_all_regs();                                            // trang thai khong doi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
