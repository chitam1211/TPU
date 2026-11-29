`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mmov.mm
// Nhom lenh      : MISC (thao tac du lieu thanh ghi ma tran)
// Cu phap        : mmov.mm md, ms1
// Ngu nghia      : md[i][j] = ms1[i][j] (md, ms1 co the la tile hoac acc)
// Encoding       : func4=0001 | uop=11 | 000 | 000 | 00 | ms1 | func3=000 | d_size=00 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
// Danh sach case :
//   01 [normal] tile -> tile: tr2 = tr1
//   02 [normal] acc -> acc: acc3 = acc0
//   03 [normal] tile -> acc: acc1 = tr3
//   04 [normal] acc -> tile: tr0 = acc2
//   05 [edge  ] md = ms1 (tr1 = tr1): gia tri khong doi
//   06 [edge  ] gia tri bien 0x00000000 / 0xFFFFFFFF / 0x80000000 xen ke
//   07 [edge  ] tile config M=1 N=1 khong anh huong: van copy ca 16 word (acc2 = tr0)
// Ket qua        : mmov.mm.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mmov_mm;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    // Ket qua mong doi: md = ms1 (16 word, dung gia tri TRUOC lenh)
    task automatic expect_copy(input logic [2:0] md, input logic [2:0] ms1);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) exp_rf[md][i][j] = pre_rf[ms1][i][j];
        dbg_mode = DBG_COPY; dbg_ms1 = ms1; dbg_md = md;
    endtask

    initial begin
        tb_begin("mmov.mm", "mmov.mm.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h2CF0_1A0F;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): tile -> tile: tr2 = tr1
        // ----------------------------------------------------------------------
        case_begin("01", "normal: tile -> tile: tr2 = tr1");
        set_tile(4, 4, 16);                                          // cau hinh
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mmov.mm tr2, tr1", enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, TR1, 3'b000, 2'b00, TR2), 0, 0); // phat lenh
        expect_copy(TR2, TR1);                                       // md = ms1
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): acc -> acc: acc3 = acc0
        // ----------------------------------------------------------------------
        case_begin("02", "normal: acc -> acc: acc3 = acc0");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mmov.mm acc3, acc0", enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, ACC0, 3'b000, 2'b00, ACC3), 0, 0); // phat lenh
        expect_copy(ACC3, ACC0);                                     // md = ms1
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): tile -> acc: acc1 = tr3
        // ----------------------------------------------------------------------
        case_begin("03", "normal: tile -> acc: acc1 = tr3");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mmov.mm acc1, tr3", enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, TR3, 3'b000, 2'b00, ACC1), 0, 0); // phat lenh
        expect_copy(ACC1, TR3);                                      // md = ms1
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (normal): acc -> tile: tr0 = acc2
        // ----------------------------------------------------------------------
        case_begin("04", "normal: acc -> tile: tr0 = acc2");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mmov.mm tr0, acc2", enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, ACC2, 3'b000, 2'b00, TR0), 0, 0); // phat lenh
        expect_copy(TR0, ACC2);                                      // md = ms1
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): md = ms1 (tr1 = tr1): gia tri khong doi
        // ----------------------------------------------------------------------
        case_begin("05", "edge: md = ms1 (tr1 = tr1): gia tri khong doi");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mmov.mm tr1, tr1", enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, TR1, 3'b000, 2'b00, TR1), 0, 0); // phat lenh
        expect_copy(TR1, TR1);                                       // md = ms1
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): gia tri bien 0x00000000 / 0xFFFFFFFF / 0x80000000 xen ke
        // ----------------------------------------------------------------------
        case_begin("06", "edge: gia tri bien 0x00000000 / 0xFFFFFFFF / 0x80000000 xen ke");
        rf_set(ACC0, 0, 0, 32'h0000_0000);                           // acc0[0][0] = 0
        rf_set(ACC0, 0, 1, 32'hFFFF_FFFF);                           // acc0[0][1] = -1 / UINT32_MAX
        rf_set(ACC0, 0, 2, 32'h8000_0000);                           // acc0[0][2] = INT32_MIN
        rf_set(ACC0, 0, 3, 32'h7FFF_FFFF);                           // acc0[0][3] = INT32_MAX
        rf_set(ACC0, 1, 0, 32'hFFFF_FFFF);                           // acc0[1][0] = -1 / UINT32_MAX
        rf_set(ACC0, 1, 1, 32'h8000_0000);                           // acc0[1][1] = INT32_MIN
        rf_set(ACC0, 1, 2, 32'h7FFF_FFFF);                           // acc0[1][2] = INT32_MAX
        rf_set(ACC0, 1, 3, 32'h0000_0000);                           // acc0[1][3] = 0
        rf_set(ACC0, 2, 0, 32'h8000_0000);                           // acc0[2][0] = INT32_MIN
        rf_set(ACC0, 2, 1, 32'h7FFF_FFFF);                           // acc0[2][1] = INT32_MAX
        rf_set(ACC0, 2, 2, 32'h0000_0000);                           // acc0[2][2] = 0
        rf_set(ACC0, 2, 3, 32'hFFFF_FFFF);                           // acc0[2][3] = -1 / UINT32_MAX
        rf_set(ACC0, 3, 0, 32'h7FFF_FFFF);                           // acc0[3][0] = INT32_MAX
        rf_set(ACC0, 3, 1, 32'h0000_0000);                           // acc0[3][1] = 0
        rf_set(ACC0, 3, 2, 32'hFFFF_FFFF);                           // acc0[3][2] = -1 / UINT32_MAX
        rf_set(ACC0, 3, 3, 32'h8000_0000);                           // acc0[3][3] = INT32_MIN
        run_insn("mmov.mm tr3, acc0", enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, ACC0, 3'b000, 2'b00, TR3), 0, 0); // phat lenh
        expect_copy(TR3, ACC0);                                      // md = ms1
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): tile config M=1 N=1 khong anh huong: van copy ca 16 word (acc2 = tr0)
        // ----------------------------------------------------------------------
        case_begin("07", "edge: tile config M=1 N=1 khong anh huong: van copy ca 16 word (acc2 = tr0)");
        set_tile(1, 1, 1);                                           // M = N = K = 1
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mmov.mm acc2, tr0", enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, TR0, 3'b000, 2'b00, ACC2), 0, 0); // phat lenh
        expect_copy(ACC2, TR0);                                      // md = ms1
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
