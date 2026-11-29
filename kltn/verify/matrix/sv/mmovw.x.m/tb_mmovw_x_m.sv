`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mmovw.x.m
// Nhom lenh      : MISC (thao tac du lieu thanh ghi ma tran)
// Cu phap        : mmovw.x.m rd, ms2, rs1
// Ngu nghia      : x[rd] = ms2[idx / 4][idx % 4], idx = rs1 (lay 4 bit thap: TLEN/EEW = 16 phan tu)
//                  Thanh ghi ma tran khong doi; ket qua di qua cong ghi nguoc GPR (matrix_wb_*)
// Encoding       : func4=0010 | uop=11 | 0 | size=10 | ms2 | rs1 | func3=000 | rd | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
// Danh sach case :
//   01 [normal] doc phan tu 0 cua tr0 vao x5
//   02 [normal] doc phan tu 6 ([1][2]) cua acc1 vao x10
//   03 [normal] doc phan tu 9 ([2][1]) cua tr2 vao x7
//   04 [edge  ] phan tu cuoi idx = 15 ([3][3]) cua acc3, rd = x31
//   05 [edge  ] gia tri 0x80000000 (bit dau) -> x8 nhan nguyen 32 bit
//   06 [edge  ] rd = x0 -> khong duoc ghi nguoc GPR
//   07 [edge  ] idx = 17 vuot 16 phan tu -> dac ta lay 4 bit thap = 1 ([0][1])
// Ket qua        : mmovw.x.m.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mmovw_x_m;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    // Gia tri mong doi cua x[rd]: phan tu so idx (dem theo hang) cua ms2
    function automatic logic [31:0] elem(input logic [2:0] ms2, input logic [31:0] idx);
        logic [3:0] e;
        e = idx[3:0];                       // dac ta: dung log2(16) = 4 bit thap cua rs1
        return pre_rf[ms2][e / 4][e % 4];
    endfunction

    initial begin
        tb_begin("mmovw.x.m", "mmovw.x.m.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h2CDA_C465;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): doc phan tu 0 cua tr0 vao x5
        // ----------------------------------------------------------------------
        case_begin("01", "normal: doc phan tu 0 cua tr0 vao x5");
        set_tile(4, 4, 16);                                          // cau hinh
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mmovw.x.m x5, tr0, x12", enc_mmovw_x_m(5'd5, TR0, 5'd12), 32'd0, 0); // rs1(x12) = 0 -> phan tu [0][0]
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b1, 5'd5, elem(TR0, 0));                          // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): doc phan tu 6 ([1][2]) cua acc1 vao x10
        // ----------------------------------------------------------------------
        case_begin("02", "normal: doc phan tu 6 ([1][2]) cua acc1 vao x10");
        run_insn("mmovw.x.m x10, acc1, x12", enc_mmovw_x_m(5'd10, ACC1, 5'd12), 32'd6, 0); // rs1(x12) = 6 -> phan tu [1][2]
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b1, 5'd10, elem(ACC1, 6));                        // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): doc phan tu 9 ([2][1]) cua tr2 vao x7
        // ----------------------------------------------------------------------
        case_begin("03", "normal: doc phan tu 9 ([2][1]) cua tr2 vao x7");
        run_insn("mmovw.x.m x7, tr2, x12", enc_mmovw_x_m(5'd7, TR2, 5'd12), 32'd9, 0); // rs1(x12) = 9 -> phan tu [2][1]
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b1, 5'd7, elem(TR2, 9));                          // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): phan tu cuoi idx = 15 ([3][3]) cua acc3, rd = x31
        // ----------------------------------------------------------------------
        case_begin("04", "edge: phan tu cuoi idx = 15 ([3][3]) cua acc3, rd = x31");
        run_insn("mmovw.x.m x31, acc3, x12", enc_mmovw_x_m(5'd31, ACC3, 5'd12), 32'd15, 0); // rs1(x12) = 15 -> phan tu [3][3]
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b1, 5'd31, elem(ACC3, 15));                       // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): gia tri 0x80000000 (bit dau) -> x8 nhan nguyen 32 bit
        // ----------------------------------------------------------------------
        case_begin("05", "edge: gia tri 0x80000000 (bit dau) -> x8 nhan nguyen 32 bit");
        rf_set(TR3, 2, 3, 32'h8000_0000);                            // tr3[2][3] = INT32_MIN
        run_insn("mmovw.x.m x8, tr3, x12", enc_mmovw_x_m(5'd8, TR3, 5'd12), 32'd11, 0); // rs1(x12) = 11 -> phan tu [2][3]
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b1, 5'd8, elem(TR3, 11));                         // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): rd = x0 -> khong duoc ghi nguoc GPR
        // ----------------------------------------------------------------------
        case_begin("06", "edge: rd = x0 -> khong duoc ghi nguoc GPR");
        run_insn("mmovw.x.m x0, acc0, x12", enc_mmovw_x_m(5'd0, ACC0, 5'd12), 32'd3, 0); // rs1(x12) = 3 -> phan tu [0][3]
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): idx = 17 vuot 16 phan tu -> dac ta lay 4 bit thap = 1 ([0][1])
        // ----------------------------------------------------------------------
        case_begin("07", "edge: idx = 17 vuot 16 phan tu -> dac ta lay 4 bit thap = 1 ([0][1])");
        run_insn("mmovw.x.m x9, tr1, x12", enc_mmovw_x_m(5'd9, TR1, 5'd12), 32'd17, 0); // rs1(x12) = 17 -> phan tu [0][1] theo dac ta
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b1, 5'd9, elem(TR1, 17));                         // kiem tra ghi nguoc GPR
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
