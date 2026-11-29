`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : msettilemi
// Nhom lenh      : Configuration
// Cu phap        : msettilemi uimm10
// Ngu nghia      : mtilem = uimm10; giu nguyen gia tri, lenh su dung tile kiem tra gioi han
//                  Cac CSR tile khac + regfile khong doi; khong ghi nguoc GPR (truong rd = 0)
// Encoding       : func4=0010 | uop=00 | ctrl=0 | uimm10[9:0] | func3=000 | 00000 | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// CSR doc qua cong debug_mtilem/mtilen/mtilek cua matrix_core_v2.
// Danh sach case :
//   01 [normal] imm = 4 (0x4): gia tri hop le
//   02 [normal] imm = 2 (0x2): gia tri lon nhat hop le
//   03 [normal] imm = 1 (0x1): gia tri 1
//   04 [edge  ] imm = 0 (0x0): gia tri 0 (tile rong)
//   05 [edge  ] imm = 5 (0x5): vuot kich thuoc tinh toan -> CSR giu nguyen 5
//   06 [edge  ] imm = 1023 (0x3FF): uimm10 lon nhat (1023) -> CSR giu nguyen 1023
//   07 [normal] imm = 7 (0x7): gia tri 7
// Ket qua        : msettilemi.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_msettilemi;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    initial begin
        tb_begin("msettilemi", "msettilemi.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h0134_9781;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): imm = 4 (0x4): gia tri hop le
        // ----------------------------------------------------------------------
        case_begin("01", "normal: imm = 4 (0x4): gia tri hop le");
        set_tile(2, 3, 5);                                           // trang thai ban dau: M=2 N=3 K=5 (de thay CSR khac khong doi)
        rf_fill_rand(TR0, seed);                                     // du lieu thanh ghi (phai giu nguyen)
        rf_fill_rand(ACC1, seed);                                    // du lieu thanh ghi (phai giu nguyen)
        run_insn("msettilemi 4", enc_cfg(4'b0010, 1'b0, 10'd4, 5'd0), 0, 0); // uimm10 = 4
        exp_mtilem = 32'h0000_0004;                                  // mtilem mong doi = 4
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): imm = 2 (0x2): gia tri lon nhat hop le
        // ----------------------------------------------------------------------
        case_begin("02", "normal: imm = 2 (0x2): gia tri lon nhat hop le");
        run_insn("msettilemi 2", enc_cfg(4'b0010, 1'b0, 10'd2, 5'd0), 0, 0); // uimm10 = 2
        exp_mtilem = 32'h0000_0002;                                  // mtilem mong doi = 2
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): imm = 1 (0x1): gia tri 1
        // ----------------------------------------------------------------------
        case_begin("03", "normal: imm = 1 (0x1): gia tri 1");
        run_insn("msettilemi 1", enc_cfg(4'b0010, 1'b0, 10'd1, 5'd0), 0, 0); // uimm10 = 1
        exp_mtilem = 32'h0000_0001;                                  // mtilem mong doi = 1
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): imm = 0 (0x0): gia tri 0 (tile rong)
        // ----------------------------------------------------------------------
        case_begin("04", "edge: imm = 0 (0x0): gia tri 0 (tile rong)");
        run_insn("msettilemi 0", enc_cfg(4'b0010, 1'b0, 10'd0, 5'd0), 0, 0); // uimm10 = 0
        exp_mtilem = 32'h0000_0000;                                  // mtilem mong doi = 0
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): imm = 5 (0x5): vuot kich thuoc tinh toan -> CSR giu nguyen 5
        // ----------------------------------------------------------------------
        case_begin("05", "edge: imm = 5 (0x5): vuot kich thuoc tinh toan -> CSR giu nguyen 5");
        run_insn("msettilemi 5", enc_cfg(4'b0010, 1'b0, 10'd5, 5'd0), 0, 0); // uimm10 = 5
        exp_mtilem = 32'h0000_0005;                                  // mtilem mong doi = 5
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): imm = 1023 (0x3FF): uimm10 lon nhat (1023) -> CSR giu nguyen 1023
        // ----------------------------------------------------------------------
        case_begin("06", "edge: imm = 1023 (0x3FF): uimm10 lon nhat (1023) -> CSR giu nguyen 1023");
        run_insn("msettilemi 1023", enc_cfg(4'b0010, 1'b0, 10'd1023, 5'd0), 0, 0); // uimm10 = 1023
        exp_mtilem = 32'h0000_03FF;                                  // mtilem mong doi = 1023
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (normal): imm = 7 (0x7): gia tri 7
        // ----------------------------------------------------------------------
        case_begin("07", "normal: imm = 7 (0x7): gia tri 7");
        run_insn("msettilemi 7", enc_cfg(4'b0010, 1'b0, 10'd7, 5'd0), 0, 0); // uimm10 = 7
        exp_mtilem = 32'h0000_0007;                                  // mtilem mong doi = 7
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
