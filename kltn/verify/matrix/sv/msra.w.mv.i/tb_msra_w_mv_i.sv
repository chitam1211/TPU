`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : msra.w.mv.i
// Nhom lenh      : Element-wise integer (.w = 32-bit)
// Cu phap        : msra.w.mv.i md, ms2, ms1[imm3]
// Ngu nghia      : md[i][j] = ms2[i][j] >>> ms1[imm3][j][4:0]  (dich phai so hoc)
//                  ms1[imm3] = 1 hang vector (imm3 = 0..3); chi xet tile mtilem x mtilen
// Encoding       : func4=1010 | uop=01 | imm3=hang | ms2 | s_size=10 | ms1 | func3=001 | d_size=10 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Bao hoa: xmsaten = 0 (RTL chua co duong ghi CSR) -> ket qua wrap-around.
// Danh sach case :
//   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0
//   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2
//   03 [normal] tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)
//   04 [edge  ] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000, vector hang 1
//   05 [edge  ] vector la hang 3 cua ms1, cac gia tri bien
//   06 [edge  ] trung thanh ghi md = ms2 (ghi de len chinh nguon)
//   07 [edge  ] trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu)
//   08 [edge  ] tile 1x1 (chi phan tu [0][0])
//   09 [edge  ] tile rong mtilem = 0: khong phan tu nao trong tile, lenh van phai hoan thanh
//   10 [edge  ] cau hinh vuot gioi han: msettilemi 7, msettileni 9 -> illegal, khong ghi md (proposal 5.5.1)
//   11 [edge  ] encoding sai kich thuoc (s_size = d_size = 00, ban .b) -> DUT phai tu choi, khong doi trang thai
//   12 [edge  ] imm3 = 4 vuot ROWNUM = 4 -> chi dung log2(ROWNUM) = 2 bit thap -> hang 0
// Ket qua        : msra.w.mv.i.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_msra_w_mv_i;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    localparam logic [3:0] FUNC4 = 4'b1010;      // truong func4 cua lenh dang kiem tra

    // ------------------------------------------------------------------
    // Tinh ket qua mong doi tu trang thai TRUOC lenh (pre_rf):
    //   md[i][j] = ms2[i][j] OP a ; a = ms1[i][j] (dang .mm, vrow < 0)
    //                                  a = ms1[vrow][j] (dang .mv.i)
    // Chi phan tu trong tile mtilem x mtilen duoc ghi; phan tu ngoai tile
    // la "agnostic" theo dac ta -> danh dau care = 0 (khong so sanh).
    // ------------------------------------------------------------------
    task automatic expect_ew(input logic [2:0] md, input logic [2:0] ms2,
                             input logic [2:0] ms1, input int vrow);
        logic [31:0] a;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                if (i < exp_mtilem && j < exp_mtilen) begin
                    a = (vrow < 0) ? pre_rf[ms1][i][j] : pre_rf[ms1][vrow][j];
                    exp_rf[md][i][j] = ref_ew_int(FUNC4, a, pre_rf[ms2][i][j]);
                end else begin
                    care_rf[md][i][j] = 32'h0;     // ngoai tile -> agnostic
                end
            end
        dbg_mode = (vrow < 0) ? DBG_EW_MM : DBG_EW_MV;  // in toan hang khi FAIL
        dbg_md = md; dbg_ms1 = ms1; dbg_ms2 = ms2; dbg_row = vrow;
    endtask

    initial begin
        tb_begin("msra.w.mv.i", "msra.w.mv.i.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h2B02_C47C;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0
        // ----------------------------------------------------------------------
        case_begin("01", "normal: tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        rf_fill_rand(ACC1, seed);                                    // ms2 = acc1 <- 16 word ngau nhien
        rf_fill_rand(ACC2, seed);                                    // ms1 = acc2 <- 16 word ngau nhien
        rf_fill_rand(ACC0, seed);                                    // md  = acc0 <- gia tri cu (se bi ghi de)
        run_insn("msra.w.mv.i acc0, acc1, acc2[0]", enc_ew(FUNC4, 2'b01, 3'd0, ACC1, ACC2, ACC0), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC0, ACC1, ACC2, 0);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2
        // ----------------------------------------------------------------------
        case_begin("02", "normal: tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        // nap acc2 (ms2):
        rf_set(ACC2, 0, 0, 32'h8000_0000);                           // acc2[0][0] = INT32_MIN
        rf_set(ACC2, 0, 1, 32'h1234_5678);                           // acc2[0][1] = 305419896 (signed)
        rf_set(ACC2, 0, 2, 32'hFFFF_FFFF);                           // acc2[0][2] = -1 / UINT32_MAX
        rf_set(ACC2, 0, 3, 32'h7FFF_FFFF);                           // acc2[0][3] = INT32_MAX
        rf_set(ACC2, 1, 0, 32'hF0F0_F0F0);                           // acc2[1][0] = -252645136 (signed)
        rf_set(ACC2, 1, 1, 32'h0000_0001);                           // acc2[1][1] = 1
        rf_set(ACC2, 1, 2, 32'h0000_FFFF);                           // acc2[1][2] = 65535
        rf_set(ACC2, 1, 3, 32'hFFFF_0000);                           // acc2[1][3] = -65536
        rf_set(ACC2, 2, 0, 32'h8000_0001);                           // acc2[2][0] = -2147483647 (signed)
        rf_set(ACC2, 2, 1, 32'hDEAD_BEEF);                           // acc2[2][1] = -559038737 (signed)
        rf_set(ACC2, 2, 2, 32'h0000_0100);                           // acc2[2][2] = 256
        rf_set(ACC2, 2, 3, 32'h4000_0000);                           // acc2[2][3] = 1073741824 (signed)
        rf_set(ACC2, 3, 0, 32'hC000_0000);                           // acc2[3][0] = -1073741824 (signed)
        rf_set(ACC2, 3, 1, 32'h0F0F_0F0F);                           // acc2[3][1] = 252645135 (signed)
        rf_set(ACC2, 3, 2, 32'h0000_0003);                           // acc2[3][2] = 3
        rf_set(ACC2, 3, 3, 32'h8765_4321);                           // acc2[3][3] = -2023406815 (signed)
        // nap acc0 (ms1 (chi hang 2 duoc dung)):
        rf_set(ACC0, 0, 0, 32'h0000_0000);                           // acc0[0][0] = 0
        rf_set(ACC0, 0, 1, 32'h0000_0001);                           // acc0[0][1] = 1
        rf_set(ACC0, 0, 2, 32'h0000_0002);                           // acc0[0][2] = 2
        rf_set(ACC0, 0, 3, 32'h0000_0003);                           // acc0[0][3] = 3
        rf_set(ACC0, 1, 0, 32'h0000_0004);                           // acc0[1][0] = 4
        rf_set(ACC0, 1, 1, 32'h0000_0005);                           // acc0[1][1] = 5
        rf_set(ACC0, 1, 2, 32'h0000_0008);                           // acc0[1][2] = 8
        rf_set(ACC0, 1, 3, 32'h0000_0010);                           // acc0[1][3] = 16
        rf_set(ACC0, 2, 0, 32'h0000_001F);                           // acc0[2][0] = 31
        rf_set(ACC0, 2, 1, 32'h0000_0001);                           // acc0[2][1] = 1
        rf_set(ACC0, 2, 2, 32'h0000_0007);                           // acc0[2][2] = 7
        rf_set(ACC0, 2, 3, 32'h0000_000C);                           // acc0[2][3] = 12
        rf_set(ACC0, 3, 0, 32'h0000_0003);                           // acc0[3][0] = 3
        rf_set(ACC0, 3, 1, 32'h0000_001E);                           // acc0[3][1] = 30
        rf_set(ACC0, 3, 2, 32'h0000_0000);                           // acc0[3][2] = 0
        rf_set(ACC0, 3, 3, 32'h0000_000F);                           // acc0[3][3] = 15
        run_insn("msra.w.mv.i acc3, acc2, acc0[2]", enc_ew(FUNC4, 2'b01, 3'd2, ACC2, ACC0, ACC3), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC3, ACC2, ACC0, 2);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)
        // ----------------------------------------------------------------------
        case_begin("03", "normal: tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)");
        set_tile(2, 3, 4);                                           // mtilem = 2, mtilen = 3
        rf_fill_rand(ACC1, seed);                                    // ms2 = acc1
        rf_fill_rand(ACC2, seed);                                    // ms1 = acc2 (dung hang 3)
        rf_fill_rand(ACC3, seed);                                    // md  = acc3 (gia tri cu)
        run_insn("msra.w.mv.i acc3, acc1, acc2[3]", enc_ew(FUNC4, 2'b01, 3'd3, ACC1, ACC2, ACC3), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC3, ACC1, ACC2, 3);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000, vector hang 1
        // ----------------------------------------------------------------------
        case_begin("04", "edge: gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000, vector hang 1");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        // nap acc1 (ms2):
        rf_set(ACC1, 0, 0, 32'h8000_0000);                           // acc1[0][0] = INT32_MIN
        rf_set(ACC1, 0, 1, 32'h8000_0000);                           // acc1[0][1] = INT32_MIN
        rf_set(ACC1, 0, 2, 32'h8000_0000);                           // acc1[0][2] = INT32_MIN
        rf_set(ACC1, 0, 3, 32'h8000_0000);                           // acc1[0][3] = INT32_MIN
        rf_set(ACC1, 1, 0, 32'hFFFF_FFFF);                           // acc1[1][0] = -1 / UINT32_MAX
        rf_set(ACC1, 1, 1, 32'h7FFF_FFFF);                           // acc1[1][1] = INT32_MAX
        rf_set(ACC1, 1, 2, 32'h8000_0001);                           // acc1[1][2] = -2147483647 (signed)
        rf_set(ACC1, 1, 3, 32'h1234_5678);                           // acc1[1][3] = 305419896 (signed)
        rf_set(ACC1, 2, 0, 32'h0000_0001);                           // acc1[2][0] = 1
        rf_set(ACC1, 2, 1, 32'hFFFF_FFFF);                           // acc1[2][1] = -1 / UINT32_MAX
        rf_set(ACC1, 2, 2, 32'h8000_0000);                           // acc1[2][2] = INT32_MIN
        rf_set(ACC1, 2, 3, 32'hA5A5_A5A5);                           // acc1[2][3] = -1515870811 (signed)
        rf_set(ACC1, 3, 0, 32'h7FFF_FFFF);                           // acc1[3][0] = INT32_MAX
        rf_set(ACC1, 3, 1, 32'hFFFF_FFFF);                           // acc1[3][1] = -1 / UINT32_MAX
        rf_set(ACC1, 3, 2, 32'h0000_0001);                           // acc1[3][2] = 1
        rf_set(ACC1, 3, 3, 32'hCAFE_BABE);                           // acc1[3][3] = -889275714 (signed)
        // nap acc2 (ms1 (chi hang 1 duoc dung)):
        rf_set(ACC2, 0, 0, 32'h0000_0000);                           // acc2[0][0] = 0
        rf_set(ACC2, 0, 1, 32'h0000_001F);                           // acc2[0][1] = 31
        rf_set(ACC2, 0, 2, 32'h0000_0020);                           // acc2[0][2] = 32
        rf_set(ACC2, 0, 3, 32'h0000_0021);                           // acc2[0][3] = 33
        rf_set(ACC2, 1, 0, 32'h0000_003F);                           // acc2[1][0] = 63
        rf_set(ACC2, 1, 1, 32'hFFFF_FFFF);                           // acc2[1][1] = -1 / UINT32_MAX
        rf_set(ACC2, 1, 2, 32'h8000_0000);                           // acc2[1][2] = INT32_MIN
        rf_set(ACC2, 1, 3, 32'h7FFF_FFE1);                           // acc2[1][3] = 2147483617 (signed)
        rf_set(ACC2, 2, 0, 32'h0000_0001);                           // acc2[2][0] = 1
        rf_set(ACC2, 2, 1, 32'h0000_0010);                           // acc2[2][1] = 16
        rf_set(ACC2, 2, 2, 32'h0000_001F);                           // acc2[2][2] = 31
        rf_set(ACC2, 2, 3, 32'h0000_0000);                           // acc2[2][3] = 0
        rf_set(ACC2, 3, 0, 32'h0000_0020);                           // acc2[3][0] = 32
        rf_set(ACC2, 3, 1, 32'h0000_003F);                           // acc2[3][1] = 63
        rf_set(ACC2, 3, 2, 32'hFFFF_FFE0);                           // acc2[3][2] = -32
        rf_set(ACC2, 3, 3, 32'h0000_0005);                           // acc2[3][3] = 5
        run_insn("msra.w.mv.i acc0, acc1, acc2[1]", enc_ew(FUNC4, 2'b01, 3'd1, ACC1, ACC2, ACC0), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC0, ACC1, ACC2, 1);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): vector la hang 3 cua ms1, cac gia tri bien
        // ----------------------------------------------------------------------
        case_begin("05", "edge: vector la hang 3 cua ms1, cac gia tri bien");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        // nap acc1 (ms2):
        rf_set(ACC1, 0, 0, 32'h8000_0000);                           // acc1[0][0] = INT32_MIN
        rf_set(ACC1, 0, 1, 32'h8000_0000);                           // acc1[0][1] = INT32_MIN
        rf_set(ACC1, 0, 2, 32'h8000_0000);                           // acc1[0][2] = INT32_MIN
        rf_set(ACC1, 0, 3, 32'h8000_0000);                           // acc1[0][3] = INT32_MIN
        rf_set(ACC1, 1, 0, 32'hFFFF_FFFF);                           // acc1[1][0] = -1 / UINT32_MAX
        rf_set(ACC1, 1, 1, 32'h7FFF_FFFF);                           // acc1[1][1] = INT32_MAX
        rf_set(ACC1, 1, 2, 32'h8000_0001);                           // acc1[1][2] = -2147483647 (signed)
        rf_set(ACC1, 1, 3, 32'h1234_5678);                           // acc1[1][3] = 305419896 (signed)
        rf_set(ACC1, 2, 0, 32'h0000_0001);                           // acc1[2][0] = 1
        rf_set(ACC1, 2, 1, 32'hFFFF_FFFF);                           // acc1[2][1] = -1 / UINT32_MAX
        rf_set(ACC1, 2, 2, 32'h8000_0000);                           // acc1[2][2] = INT32_MIN
        rf_set(ACC1, 2, 3, 32'hA5A5_A5A5);                           // acc1[2][3] = -1515870811 (signed)
        rf_set(ACC1, 3, 0, 32'h7FFF_FFFF);                           // acc1[3][0] = INT32_MAX
        rf_set(ACC1, 3, 1, 32'hFFFF_FFFF);                           // acc1[3][1] = -1 / UINT32_MAX
        rf_set(ACC1, 3, 2, 32'h0000_0001);                           // acc1[3][2] = 1
        rf_set(ACC1, 3, 3, 32'hCAFE_BABE);                           // acc1[3][3] = -889275714 (signed)
        // nap acc2 (ms1 (chi hang 3 duoc dung)):
        rf_set(ACC2, 0, 0, 32'h0000_0000);                           // acc2[0][0] = 0
        rf_set(ACC2, 0, 1, 32'h0000_001F);                           // acc2[0][1] = 31
        rf_set(ACC2, 0, 2, 32'h0000_0020);                           // acc2[0][2] = 32
        rf_set(ACC2, 0, 3, 32'h0000_0021);                           // acc2[0][3] = 33
        rf_set(ACC2, 1, 0, 32'h0000_003F);                           // acc2[1][0] = 63
        rf_set(ACC2, 1, 1, 32'hFFFF_FFFF);                           // acc2[1][1] = -1 / UINT32_MAX
        rf_set(ACC2, 1, 2, 32'h8000_0000);                           // acc2[1][2] = INT32_MIN
        rf_set(ACC2, 1, 3, 32'h7FFF_FFE1);                           // acc2[1][3] = 2147483617 (signed)
        rf_set(ACC2, 2, 0, 32'h0000_0001);                           // acc2[2][0] = 1
        rf_set(ACC2, 2, 1, 32'h0000_0010);                           // acc2[2][1] = 16
        rf_set(ACC2, 2, 2, 32'h0000_001F);                           // acc2[2][2] = 31
        rf_set(ACC2, 2, 3, 32'h0000_0000);                           // acc2[2][3] = 0
        rf_set(ACC2, 3, 0, 32'h0000_0020);                           // acc2[3][0] = 32
        rf_set(ACC2, 3, 1, 32'h0000_003F);                           // acc2[3][1] = 63
        rf_set(ACC2, 3, 2, 32'hFFFF_FFE0);                           // acc2[3][2] = -32
        rf_set(ACC2, 3, 3, 32'h0000_0005);                           // acc2[3][3] = 5
        run_insn("msra.w.mv.i acc0, acc1, acc2[3]", enc_ew(FUNC4, 2'b01, 3'd3, ACC1, ACC2, ACC0), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC0, ACC1, ACC2, 3);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): trung thanh ghi md = ms2 (ghi de len chinh nguon)
        // ----------------------------------------------------------------------
        case_begin("06", "edge: trung thanh ghi md = ms2 (ghi de len chinh nguon)");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        rf_fill_rand(ACC1, seed);                                    // ms2 = md = acc1
        rf_fill_rand(ACC2, seed);                                    // ms1 = acc2
        run_insn("msra.w.mv.i acc1, acc1, acc2[0]", enc_ew(FUNC4, 2'b01, 3'd0, ACC1, ACC2, ACC1), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC1, ACC1, ACC2, 0);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu)
        // ----------------------------------------------------------------------
        case_begin("07", "edge: trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu)");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        rf_fill_rand(ACC1, seed);                                    // ms2 = acc1
        rf_fill_rand(ACC2, seed);                                    // ms1 = md = acc2
        run_insn("msra.w.mv.i acc2, acc1, acc2[1]", enc_ew(FUNC4, 2'b01, 3'd1, ACC1, ACC2, ACC2), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC2, ACC1, ACC2, 1);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 08 (edge): tile 1x1 (chi phan tu [0][0])
        // ----------------------------------------------------------------------
        case_begin("08", "edge: tile 1x1 (chi phan tu [0][0])");
        set_tile(1, 1, 4);                                           // mtilem = 1, mtilen = 1
        rf_fill_rand(ACC0, seed);                                    // ms2 = acc0
        rf_fill_rand(ACC3, seed);                                    // ms1 = acc3
        rf_fill_rand(ACC1, seed);                                    // md  = acc1 (gia tri cu)
        run_insn("msra.w.mv.i acc1, acc0, acc3[2]", enc_ew(FUNC4, 2'b01, 3'd2, ACC0, ACC3, ACC1), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC1, ACC0, ACC3, 2);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 09 (edge): tile rong mtilem = 0: khong phan tu nao trong tile, lenh van phai hoan thanh
        // ----------------------------------------------------------------------
        case_begin("09", "edge: tile rong mtilem = 0: khong phan tu nao trong tile, lenh van phai hoan thanh");
        set_tile(0, 4, 4);                                           // mtilem = 0, mtilen = 4
        rf_fill_rand(ACC1, seed);                                    // ms2 = acc1
        rf_fill_rand(ACC2, seed);                                    // ms1 = acc2
        run_insn("msra.w.mv.i acc0, acc1, acc2[0]", enc_ew(FUNC4, 2'b01, 3'd0, ACC1, ACC2, ACC0), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC0, ACC1, ACC2, 0);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 10 (edge): cau hinh vuot gioi han: msettilemi 7, msettileni 9 -> illegal, khong ghi md (proposal 5.5.1)
        // ----------------------------------------------------------------------
        case_begin("10", "edge: cau hinh vuot gioi han: msettilemi 7, msettileni 9 -> illegal, khong ghi md (proposal 5.5.1)");
        set_tile(7, 9, 4);                                           // mtilem = 7, mtilen = 9 (vuot gioi han 4x4)
        rf_fill_rand(ACC3, seed);                                    // ms2 = acc3
        rf_fill_rand(ACC0, seed);                                    // ms1 = acc0
        run_insn("msra.w.mv.i acc1, acc3, acc0[0]", enc_ew(FUNC4, 2'b01, 3'd0, ACC3, ACC0, ACC1), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_accept(1);                                            // encoding hop le, hoan thanh voi co illegal
        check_val("ew_illegal", 32'd1, {31'b0, dut.ew_illegal});     // tile vuot gioi han -> illegal
        logln("    expected: illegal=1; khong ghi md, 8 thanh ghi giu nguyen"); // proposal 5.5.1
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 11 (edge): encoding sai kich thuoc (s_size = d_size = 00, ban .b) -> DUT phai tu choi, khong doi trang thai
        // ----------------------------------------------------------------------
        case_begin("11", "edge: encoding sai kich thuoc (s_size = d_size = 00, ban .b) -> DUT phai tu choi, khong doi trang thai");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        rf_fill_rand(ACC1, seed);                                    // ms2 = acc1
        rf_fill_rand(ACC2, seed);                                    // ms1 = acc2
        run_insn("msra.w.mv.i acc0, acc1, acc2[0]", enc_raw(FUNC4, 2'b01, 3'd0, ACC1, 2'b00, ACC2, 3'b001, 2'b00, ACC0), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_accept(0);                                            // encoding khong hop le -> phai bi tu choi
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        // ----------------------------------------------------------------------
        // CASE 12 (edge): imm3 = 4 vuot ROWNUM = 4 -> chi dung log2(ROWNUM) = 2 bit thap -> hang 0
        // ----------------------------------------------------------------------
        case_begin("12", "edge: imm3 = 4 vuot ROWNUM = 4 -> chi dung log2(ROWNUM) = 2 bit thap -> hang 0");
        set_tile(4, 4, 4);                                           // mtilem = 4, mtilen = 4
        rf_fill_rand(ACC1, seed);                                    // ms2 = acc1
        rf_fill_rand(ACC2, seed);                                    // ms1 = acc2 (hang 4 -> hang 0)
        run_insn("msra.w.mv.i acc0, acc1, acc2[4]", enc_ew(FUNC4, 2'b01, 3'd4, ACC1, ACC2, ACC0), 0, 0); // phat lenh (rs1/rs2 khong dung)
        expect_ew(ACC0, ACC1, ACC2, 0);                              // tinh ket qua mong doi tu gia tri truoc lenh
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi voi reference
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
