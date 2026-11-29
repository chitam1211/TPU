`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mzero
// Nhom lenh      : MISC (thao tac du lieu thanh ghi ma tran)
// Cu phap        : mzero md
// Ngu nghia      : md[i][j] = 0 voi moi i, j (ca thanh ghi, tile hoac acc)
// Encoding       : func4=0000 | uop=11 | imm3=000 | 000 | 00 | 000 | func3=000 | d_size=00 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
// Danh sach case :
//   01 [normal] xoa tile register tr1 (cac thanh ghi khac ngau nhien, phai giu nguyen)
//   02 [normal] xoa thanh ghi tich luy acc2
//   03 [normal] xoa tr0 va acc3 (chi so bien cua 2 bank) - lenh thu nhat: tr0
//   04 [normal] xoa acc3
//   05 [edge  ] xoa thanh ghi da bang 0 (acc3) -> van = 0
//   06 [edge  ] tile config nho (M=1 N=1) khong anh huong: van xoa ca 16 word cua tr2
//   07 [edge  ] mzero2r (imm3 = 001, xoa 2 thanh ghi) chua ho tro -> phai tu choi
// Ket qua        : mzero.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mzero;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    // Ket qua mong doi: toan bo 16 word cua md = 0
    task automatic expect_zero(input logic [2:0] md);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) exp_rf[md][i][j] = 32'h0;
    endtask

    initial begin
        tb_begin("mzero", "mzero.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'hB9E7_1BF5;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): xoa tile register tr1 (cac thanh ghi khac ngau nhien, phai giu nguyen)
        // ----------------------------------------------------------------------
        case_begin("01", "normal: xoa tile register tr1 (cac thanh ghi khac ngau nhien, phai giu nguyen)");
        set_tile(4, 4, 16);                                          // cau hinh tile day du
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mzero tr1", enc_raw(4'b0000, 2'b11, 3'd0, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, TR1), 0, 0); // phat lenh
        expect_zero(TR1);                                            // md = 0
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): xoa thanh ghi tich luy acc2
        // ----------------------------------------------------------------------
        case_begin("02", "normal: xoa thanh ghi tich luy acc2");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mzero acc2", enc_raw(4'b0000, 2'b11, 3'd0, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, ACC2), 0, 0); // phat lenh
        expect_zero(ACC2);                                           // md = 0
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): xoa tr0 va acc3 (chi so bien cua 2 bank) - lenh thu nhat: tr0
        // ----------------------------------------------------------------------
        case_begin("03", "normal: xoa tr0 va acc3 (chi so bien cua 2 bank) - lenh thu nhat: tr0");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mzero tr0", enc_raw(4'b0000, 2'b11, 3'd0, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, TR0), 0, 0); // phat lenh
        expect_zero(TR0);                                            // md = 0
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (normal): xoa acc3
        // ----------------------------------------------------------------------
        case_begin("04", "normal: xoa acc3");
        run_insn("mzero acc3", enc_raw(4'b0000, 2'b11, 3'd0, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, ACC3), 0, 0); // phat lenh
        expect_zero(ACC3);                                           // md = 0
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): xoa thanh ghi da bang 0 (acc3) -> van = 0
        // ----------------------------------------------------------------------
        case_begin("05", "edge: xoa thanh ghi da bang 0 (acc3) -> van = 0");
        run_insn("mzero acc3", enc_raw(4'b0000, 2'b11, 3'd0, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, ACC3), 0, 0); // phat lenh
        expect_zero(ACC3);                                           // md = 0
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): tile config nho (M=1 N=1) khong anh huong: van xoa ca 16 word cua tr2
        // ----------------------------------------------------------------------
        case_begin("06", "edge: tile config nho (M=1 N=1) khong anh huong: van xoa ca 16 word cua tr2");
        set_tile(1, 1, 1);                                           // M = N = K = 1
        rf_fill(TR2, 32'hFFFF_FFFF);                                 // tr2 = toan bit 1
        run_insn("mzero tr2", enc_raw(4'b0000, 2'b11, 3'd0, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, TR2), 0, 0); // phat lenh
        expect_zero(TR2);                                            // md = 0
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): mzero2r (imm3 = 001, xoa 2 thanh ghi) chua ho tro -> phai tu choi
        // ----------------------------------------------------------------------
        case_begin("07", "edge: mzero2r (imm3 = 001, xoa 2 thanh ghi) chua ho tro -> phai tu choi");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mzero2r acc0", enc_raw(4'b0000, 2'b11, 3'd1, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, ACC0), 0, 0); // phat lenh
        expect_accept(0);                                            // encoding khong ho tro -> phai bi tu choi
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
