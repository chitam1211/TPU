`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mcslidedown.w
// Nhom lenh      : MISC (thao tac du lieu thanh ghi ma tran)
// Cu phap        : mcslidedown.w md, ms1, imm3
// Ngu nghia      : md[:][j] = ms1[:][j+imm] neu j+imm < 4, nguoc lai 0
//                  Chi log2(4) = 2 bit thap cua imm3 duoc dung (dac ta); md, ms1 cung loai (tile/acc)
// Encoding       : func4=0111 | uop=11 | imm3 | 000 | s_size=10 | ms1 | func3=000 | d_size=10 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
// Danh sach case :
//   01 [normal] dich 1 cot (phan tu 32-bit): tr1 <- tr0
//   02 [normal] dich 2 cot (phan tu 32-bit): acc1 <- acc0
//   03 [normal] dich 3 cot (phan tu 32-bit): tr3 <- tr2
//   04 [edge  ] imm = 0: md = ms1 (sao chep nguyen)
//   05 [edge  ] md = ms1 (tr2 dich tai cho 1 cot (phan tu 32-bit))
//   06 [edge  ] tile config M=1 N=1 khong anh huong: dich ca thanh ghi acc2 <- acc3, imm=1
//   07 [edge  ] imm = 5 -> dac ta chi dung 2 bit thap -> dich 1 cot (phan tu 32-bit)
//   08 [edge  ] md la tile, ms1 la acc (khac loai) -> encoding khong hop le, phai tu choi
// Ket qua        : mcslidedown.w.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mcslidedown_w;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    // Ket qua mong doi (dung gia tri TRUOC lenh -> dung ca khi md = ms1)
    task automatic expect_slide(input logic [2:0] md, input logic [2:0] ms1, input int imm);
        int s;
        s = imm % 4;                          // dac ta: chi dung 2 bit thap cua imm3
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                exp_rf[md][i][j] = (j + s < 4) ? pre_rf[ms1][i][j + s] : 32'h0;
        dbg_mode = DBG_SLIDE; dbg_ms1 = ms1; dbg_md = md;        // in vi tri nguon khi FAIL
        dbg_row = s; dbg_k = 0;
    endtask

    initial begin
        tb_begin("mcslidedown.w", "mcslidedown.w.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h9882_EC5E;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): dich 1 cot (phan tu 32-bit): tr1 <- tr0
        // ----------------------------------------------------------------------
        case_begin("01", "normal: dich 1 cot (phan tu 32-bit): tr1 <- tr0");
        set_tile(4, 4, 16);                                          // cau hinh
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mcslidedown.w tr1, tr0, 1", enc_raw(4'b0111, 2'b11, 3'd1, 3'd0, 2'b10, TR0, 3'b000, 2'b10, TR1), 0, 0); // phat lenh
        expect_slide(TR1, TR0, 1);                                   // tinh ket qua mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): dich 2 cot (phan tu 32-bit): acc1 <- acc0
        // ----------------------------------------------------------------------
        case_begin("02", "normal: dich 2 cot (phan tu 32-bit): acc1 <- acc0");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mcslidedown.w acc1, acc0, 2", enc_raw(4'b0111, 2'b11, 3'd2, 3'd0, 2'b10, ACC0, 3'b000, 2'b10, ACC1), 0, 0); // phat lenh
        expect_slide(ACC1, ACC0, 2);                                 // tinh ket qua mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): dich 3 cot (phan tu 32-bit): tr3 <- tr2
        // ----------------------------------------------------------------------
        case_begin("03", "normal: dich 3 cot (phan tu 32-bit): tr3 <- tr2");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mcslidedown.w tr3, tr2, 3", enc_raw(4'b0111, 2'b11, 3'd3, 3'd0, 2'b10, TR2, 3'b000, 2'b10, TR3), 0, 0); // phat lenh
        expect_slide(TR3, TR2, 3);                                   // tinh ket qua mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): imm = 0: md = ms1 (sao chep nguyen)
        // ----------------------------------------------------------------------
        case_begin("04", "edge: imm = 0: md = ms1 (sao chep nguyen)");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mcslidedown.w acc2, acc3, 0", enc_raw(4'b0111, 2'b11, 3'd0, 3'd0, 2'b10, ACC3, 3'b000, 2'b10, ACC2), 0, 0); // phat lenh
        expect_slide(ACC2, ACC3, 0);                                 // tinh ket qua mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): md = ms1 (tr2 dich tai cho 1 cot (phan tu 32-bit))
        // ----------------------------------------------------------------------
        case_begin("05", "edge: md = ms1 (tr2 dich tai cho 1 cot (phan tu 32-bit))");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mcslidedown.w tr2, tr2, 1", enc_raw(4'b0111, 2'b11, 3'd1, 3'd0, 2'b10, TR2, 3'b000, 2'b10, TR2), 0, 0); // phat lenh
        expect_slide(TR2, TR2, 1);                                   // tinh ket qua mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): tile config M=1 N=1 khong anh huong: dich ca thanh ghi acc2 <- acc3, imm=1
        // ----------------------------------------------------------------------
        case_begin("06", "edge: tile config M=1 N=1 khong anh huong: dich ca thanh ghi acc2 <- acc3, imm=1");
        set_tile(1, 1, 1);                                           // M = N = K = 1
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mcslidedown.w acc2, acc3, 1", enc_raw(4'b0111, 2'b11, 3'd1, 3'd0, 2'b10, ACC3, 3'b000, 2'b10, ACC2), 0, 0); // phat lenh
        expect_slide(ACC2, ACC3, 1);                                 // tinh ket qua mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): imm = 5 -> dac ta chi dung 2 bit thap -> dich 1 cot (phan tu 32-bit)
        // ----------------------------------------------------------------------
        case_begin("07", "edge: imm = 5 -> dac ta chi dung 2 bit thap -> dich 1 cot (phan tu 32-bit)");
        set_tile(4, 4, 16);                                          // cau hinh
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mcslidedown.w tr0, tr1, 5", enc_raw(4'b0111, 2'b11, 3'd5, 3'd0, 2'b10, TR1, 3'b000, 2'b10, TR0), 0, 0); // phat lenh (imm3 = 101)
        expect_slide(TR0, TR1, 5);                                   // tinh ket qua mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 08 (edge): md la tile, ms1 la acc (khac loai) -> encoding khong hop le, phai tu choi
        // ----------------------------------------------------------------------
        case_begin("08", "edge: md la tile, ms1 la acc (khac loai) -> encoding khong hop le, phai tu choi");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mcslidedown.w tr1, acc0, 1", enc_raw(4'b0111, 2'b11, 3'd1, 3'd0, 2'b10, ACC0, 3'b000, 2'b10, TR1), 0, 0); // phat lenh
        expect_accept(0);                                            // encoding khong ho tro -> phai bi tu choi
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
