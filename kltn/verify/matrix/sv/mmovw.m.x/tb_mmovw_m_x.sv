`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mmovw.m.x
// Nhom lenh      : MISC (thao tac du lieu thanh ghi ma tran)
// Cu phap        : mmovw.m.x md, rs2, rs1
// Ngu nghia      : md[idx / 4][idx % 4] = x[rs2], idx = rs1 (4 bit thap: 16 phan tu)
//                  Cac phan tu khac cua md giu nguyen
// Encoding       : func4=0011 | uop=11 | 1 | rs2 | rs1 | func3=000 | d_size=10 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
// Danh sach case :
//   01 [normal] ghi 0x12345678 vao phan tu 0 cua tr0
//   02 [normal] ghi vao phan tu 9 ([2][1]) cua acc2
//   03 [normal] ghi vao phan tu 6 ([1][2]) cua tr1
//   04 [edge  ] phan tu cuoi idx = 15 ([3][3]) cua acc3, gia tri 0xFFFFFFFF
//   05 [edge  ] ghi gia tri 0 de xoa 1 phan tu cua tr3
//   06 [edge  ] tile config M=1 N=1 khong anh huong: ghi phan tu 14 ([3][2]) cua acc0
//   07 [edge  ] idx = 18 vuot 16 phan tu -> dac ta lay 4 bit thap = 2 ([0][2])
// Ket qua        : mmovw.m.x.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mmovw_m_x;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    initial begin
        tb_begin("mmovw.m.x", "mmovw.m.x.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h9CCB_8BCD;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): ghi 0x12345678 vao phan tu 0 cua tr0
        // ----------------------------------------------------------------------
        case_begin("01", "normal: ghi 0x12345678 vao phan tu 0 cua tr0");
        set_tile(4, 4, 16);                                          // cau hinh
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mmovw.m.x tr0, x13, x12", enc_mmovw_m_x(TR0, 5'd13, 5'd12), 32'd0, 32'h1234_5678); // rs1 = 0 (phan tu [0][0]), rs2 = 0x12345678
        exp_rf[TR0][0][0] = 32'h1234_5678;                           // chi phan tu idx bi ghi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): ghi vao phan tu 9 ([2][1]) cua acc2
        // ----------------------------------------------------------------------
        case_begin("02", "normal: ghi vao phan tu 9 ([2][1]) cua acc2");
        run_insn("mmovw.m.x acc2, x13, x12", enc_mmovw_m_x(ACC2, 5'd13, 5'd12), 32'd9, 32'hCAFE_BABE); // rs1 = 9 (phan tu [2][1]), rs2 = 0xCAFEBABE
        exp_rf[ACC2][2][1] = 32'hCAFE_BABE;                          // chi phan tu idx bi ghi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): ghi vao phan tu 6 ([1][2]) cua tr1
        // ----------------------------------------------------------------------
        case_begin("03", "normal: ghi vao phan tu 6 ([1][2]) cua tr1");
        run_insn("mmovw.m.x tr1, x13, x12", enc_mmovw_m_x(TR1, 5'd13, 5'd12), 32'd6, 32'h0000_0042); // rs1 = 6 (phan tu [1][2]), rs2 = 0x00000042
        exp_rf[TR1][1][2] = 32'h0000_0042;                           // chi phan tu idx bi ghi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): phan tu cuoi idx = 15 ([3][3]) cua acc3, gia tri 0xFFFFFFFF
        // ----------------------------------------------------------------------
        case_begin("04", "edge: phan tu cuoi idx = 15 ([3][3]) cua acc3, gia tri 0xFFFFFFFF");
        run_insn("mmovw.m.x acc3, x13, x12", enc_mmovw_m_x(ACC3, 5'd13, 5'd12), 32'd15, 32'hFFFF_FFFF); // rs1 = 15 (phan tu [3][3]), rs2 = 0xFFFFFFFF
        exp_rf[ACC3][3][3] = 32'hFFFF_FFFF;                          // chi phan tu idx bi ghi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): ghi gia tri 0 de xoa 1 phan tu cua tr3
        // ----------------------------------------------------------------------
        case_begin("05", "edge: ghi gia tri 0 de xoa 1 phan tu cua tr3");
        run_insn("mmovw.m.x tr3, x13, x12", enc_mmovw_m_x(TR3, 5'd13, 5'd12), 32'd5, 32'h0000_0000); // rs1 = 5 (phan tu [1][1]), rs2 = 0x00000000
        exp_rf[TR3][1][1] = 32'h0000_0000;                           // chi phan tu idx bi ghi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): tile config M=1 N=1 khong anh huong: ghi phan tu 14 ([3][2]) cua acc0
        // ----------------------------------------------------------------------
        case_begin("06", "edge: tile config M=1 N=1 khong anh huong: ghi phan tu 14 ([3][2]) cua acc0");
        set_tile(1, 1, 1);                                           // M = N = K = 1
        run_insn("mmovw.m.x acc0, x13, x12", enc_mmovw_m_x(ACC0, 5'd13, 5'd12), 32'd14, 32'h8000_0000); // rs1 = 14 (phan tu [3][2]), rs2 = 0x80000000
        exp_rf[ACC0][3][2] = 32'h8000_0000;                          // chi phan tu idx bi ghi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): idx = 18 vuot 16 phan tu -> dac ta lay 4 bit thap = 2 ([0][2])
        // ----------------------------------------------------------------------
        case_begin("07", "edge: idx = 18 vuot 16 phan tu -> dac ta lay 4 bit thap = 2 ([0][2])");
        run_insn("mmovw.m.x acc1, x13, x12", enc_mmovw_m_x(ACC1, 5'd13, 5'd12), 32'd18, 32'h5A5A_5A5A); // rs1 = 18 (phan tu [0][2] theo dac ta), rs2 = 0x5A5A5A5A
        exp_rf[ACC1][0][2] = 32'h5A5A_5A5A;                          // chi phan tu idx bi ghi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
