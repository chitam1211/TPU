`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mdupw.m.x
// Nhom lenh      : MISC (thao tac du lieu thanh ghi ma tran)
// Cu phap        : mdupw.m.x md, rs2
// Ngu nghia      : md[i][j] = x[rs2] voi moi i, j (nhan ban 1 so 32-bit ra ca thanh ghi)
// Encoding       : func4=0011 | uop=11 | 0 | rs2 | 00000 | func3=000 | d_size=10 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
// Danh sach case :
//   01 [normal] tr1 = 0x12345678 o moi phan tu
//   02 [normal] acc0 = 0xDEADBEEF o moi phan tu
//   03 [edge  ] gia tri 0xFFFFFFFF vao acc3
//   04 [edge  ] gia tri 0 vao tr3 (tuong duong mzero)
//   05 [edge  ] tile config M=1 N=1 khong anh huong: van ghi ca 16 word cua tr0
//   06 [edge  ] mdupb.m.x (d_size = 00, ban 8-bit) chua ho tro -> phai tu choi
// Ket qua        : mdupw.m.x.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mdupw_m_x;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    // Dat gia tri mong doi cho ca thanh ghi (chi reference, khong ghi DUT)
    task automatic rf_fill_exp(input logic [2:0] id, input logic [31:0] v);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) exp_rf[id][i][j] = v;
    endtask

    initial begin
        tb_begin("mdupw.m.x", "mdupw.m.x.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h9C07_CFD6;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): tr1 = 0x12345678 o moi phan tu
        // ----------------------------------------------------------------------
        case_begin("01", "normal: tr1 = 0x12345678 o moi phan tu");
        set_tile(4, 4, 16);                                          // cau hinh
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mdupw.m.x tr1, x14", enc_mdupw_m_x(TR1, 5'd14), 0, 32'h1234_5678); // rs2(x14) = 0x12345678
        rf_fill_exp(TR1, 32'h1234_5678);                             // mong doi: ca 16 word = rs2
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): acc0 = 0xDEADBEEF o moi phan tu
        // ----------------------------------------------------------------------
        case_begin("02", "normal: acc0 = 0xDEADBEEF o moi phan tu");
        run_insn("mdupw.m.x acc0, x14", enc_mdupw_m_x(ACC0, 5'd14), 0, 32'hDEAD_BEEF); // rs2(x14) = 0xDEADBEEF
        rf_fill_exp(ACC0, 32'hDEAD_BEEF);                            // mong doi: ca 16 word = rs2
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (edge): gia tri 0xFFFFFFFF vao acc3
        // ----------------------------------------------------------------------
        case_begin("03", "edge: gia tri 0xFFFFFFFF vao acc3");
        run_insn("mdupw.m.x acc3, x14", enc_mdupw_m_x(ACC3, 5'd14), 0, 32'hFFFF_FFFF); // rs2(x14) = 0xFFFFFFFF
        rf_fill_exp(ACC3, 32'hFFFF_FFFF);                            // mong doi: ca 16 word = rs2
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): gia tri 0 vao tr3 (tuong duong mzero)
        // ----------------------------------------------------------------------
        case_begin("04", "edge: gia tri 0 vao tr3 (tuong duong mzero)");
        run_insn("mdupw.m.x tr3, x14", enc_mdupw_m_x(TR3, 5'd14), 0, 32'h0000_0000); // rs2(x14) = 0x00000000
        rf_fill_exp(TR3, 32'h0000_0000);                             // mong doi: ca 16 word = rs2
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): tile config M=1 N=1 khong anh huong: van ghi ca 16 word cua tr0
        // ----------------------------------------------------------------------
        case_begin("05", "edge: tile config M=1 N=1 khong anh huong: van ghi ca 16 word cua tr0");
        set_tile(1, 1, 1);                                           // M = N = K = 1
        run_insn("mdupw.m.x tr0, x14", enc_mdupw_m_x(TR0, 5'd14), 0, 32'h8000_0001); // rs2(x14) = 0x80000001
        rf_fill_exp(TR0, 32'h8000_0001);                             // mong doi: ca 16 word = rs2
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_wb(1'b0, 5'd0, 32'h0);                                 // kiem tra ghi nguoc GPR
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): mdupb.m.x (d_size = 00, ban 8-bit) chua ho tro -> phai tu choi
        // ----------------------------------------------------------------------
        case_begin("06", "edge: mdupb.m.x (d_size = 00, ban 8-bit) chua ho tro -> phai tu choi");
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mdupw.m.x tr2, x14", {4'b0011, 2'b11, 1'b0, 5'd14, 5'd0, 3'b000, 2'b00, TR2, OPC_MATRIX}, 0, 32'h0000_00AB); // rs2(x14) = 0x000000AB
        expect_accept(0);                                            // encoding khong ho tro -> phai bi tu choi
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
