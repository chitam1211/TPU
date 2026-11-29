`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : msettilek
// Nhom lenh      : Configuration
// Cu phap        : msettilek rs1
// Ngu nghia      : mtilek = x[rs1]; giu nguyen gia tri, lenh su dung tile kiem tra gioi han
//                  Cac CSR tile khac + regfile khong doi; khong ghi nguoc GPR (truong rd = 0)
// Encoding       : func4=0001 | uop=00 | ctrl=1 | 00000 | rs1 | func3=000 | 00000 | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// CSR doc qua cong debug_mtilem/mtilen/mtilek cua matrix_core_v2.
// Danh sach case :
//   01 [normal] rs1 = 3 (0x3): gia tri hop le
//   02 [normal] rs1 = 16 (0x10): gia tri lon nhat hop le
//   03 [normal] rs1 = 1 (0x1): gia tri 1
//   04 [edge  ] rs1 = 0 (0x0): gia tri 0 (tile rong)
//   05 [edge  ] rs1 = 17 (0x11): vuot kich thuoc tinh toan -> CSR giu nguyen 17
//   06 [edge  ] rs1 = 4294967295 (0xFFFFFFFF): rs1 = 0xFFFFFFFF -> CSR giu du 32 bit khong dau
//   07 [edge  ] rs1 = 2147483648 (0x80000000): rs1 = 0x80000000 -> CSR giu du 32 bit khong dau
//   08 [edge  ] rs1 = 65538 (0x10002): rs1 = 0x00010002: CSR giu nguyen 65538, khong cat bit
// Ket qua        : msettilek.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_msettilek;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    initial begin
        tb_begin("msettilek", "msettilek.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'hEFE2_5364;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): rs1 = 3 (0x3): gia tri hop le
        // ----------------------------------------------------------------------
        case_begin("01", "normal: rs1 = 3 (0x3): gia tri hop le");
        set_tile(2, 3, 5);                                           // trang thai ban dau: M=2 N=3 K=5 (de thay CSR khac khong doi)
        rf_fill_rand(TR0, seed);                                     // du lieu thanh ghi (phai giu nguyen)
        rf_fill_rand(ACC1, seed);                                    // du lieu thanh ghi (phai giu nguyen)
        run_insn("msettilek x6", enc_cfg(4'b0001, 1'b1, 10'd0, 5'd6), 32'h0000_0003, 0); // rs1(x6) = 3
        exp_mtilek = 32'h0000_0003;                                  // mtilek mong doi = 3
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): rs1 = 16 (0x10): gia tri lon nhat hop le
        // ----------------------------------------------------------------------
        case_begin("02", "normal: rs1 = 16 (0x10): gia tri lon nhat hop le");
        run_insn("msettilek x6", enc_cfg(4'b0001, 1'b1, 10'd0, 5'd6), 32'h0000_0010, 0); // rs1(x6) = 16
        exp_mtilek = 32'h0000_0010;                                  // mtilek mong doi = 16
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): rs1 = 1 (0x1): gia tri 1
        // ----------------------------------------------------------------------
        case_begin("03", "normal: rs1 = 1 (0x1): gia tri 1");
        run_insn("msettilek x6", enc_cfg(4'b0001, 1'b1, 10'd0, 5'd6), 32'h0000_0001, 0); // rs1(x6) = 1
        exp_mtilek = 32'h0000_0001;                                  // mtilek mong doi = 1
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): rs1 = 0 (0x0): gia tri 0 (tile rong)
        // ----------------------------------------------------------------------
        case_begin("04", "edge: rs1 = 0 (0x0): gia tri 0 (tile rong)");
        run_insn("msettilek x6", enc_cfg(4'b0001, 1'b1, 10'd0, 5'd6), 32'h0000_0000, 0); // rs1(x6) = 0
        exp_mtilek = 32'h0000_0000;                                  // mtilek mong doi = 0
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): rs1 = 17 (0x11): vuot kich thuoc tinh toan -> CSR giu nguyen 17
        // ----------------------------------------------------------------------
        case_begin("05", "edge: rs1 = 17 (0x11): vuot kich thuoc tinh toan -> CSR giu nguyen 17");
        run_insn("msettilek x6", enc_cfg(4'b0001, 1'b1, 10'd0, 5'd6), 32'h0000_0011, 0); // rs1(x6) = 17
        exp_mtilek = 32'h0000_0011;                                  // mtilek mong doi = 17
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): rs1 = 4294967295 (0xFFFFFFFF): rs1 = 0xFFFFFFFF -> CSR giu du 32 bit khong dau
        // ----------------------------------------------------------------------
        case_begin("06", "edge: rs1 = 4294967295 (0xFFFFFFFF): rs1 = 0xFFFFFFFF -> CSR giu du 32 bit khong dau");
        run_insn("msettilek x6", enc_cfg(4'b0001, 1'b1, 10'd0, 5'd6), 32'hFFFF_FFFF, 0); // rs1(x6) = 4294967295
        exp_mtilek = 32'hFFFF_FFFF;                                  // mtilek mong doi = 4294967295
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): rs1 = 2147483648 (0x80000000): rs1 = 0x80000000 -> CSR giu du 32 bit khong dau
        // ----------------------------------------------------------------------
        case_begin("07", "edge: rs1 = 2147483648 (0x80000000): rs1 = 0x80000000 -> CSR giu du 32 bit khong dau");
        run_insn("msettilek x6", enc_cfg(4'b0001, 1'b1, 10'd0, 5'd6), 32'h8000_0000, 0); // rs1(x6) = 2147483648
        exp_mtilek = 32'h8000_0000;                                  // mtilek mong doi = 2147483648
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 08 (edge): rs1 = 65538 (0x10002): rs1 = 0x00010002: CSR giu nguyen 65538, khong cat bit
        // ----------------------------------------------------------------------
        case_begin("08", "edge: rs1 = 65538 (0x10002): rs1 = 0x00010002: CSR giu nguyen 65538, khong cat bit");
        run_insn("msettilek x6", enc_cfg(4'b0001, 1'b1, 10'd0, 5'd6), 32'h0001_0002, 0); // rs1(x6) = 65538
        exp_mtilek = 32'h0001_0002;                                  // mtilek mong doi = 65538
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // so sanh mtilem/mtilen/mtilek
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong duoc ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
