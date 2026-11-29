`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mrelease
// Nhom lenh      : Configuration
// Cu phap        : mrelease
// Ngu nghia      : Bao hieu du lieu thanh ghi ma tran co the bo (dat mstatus.MS = initial).
//                  RTL hien chua co mstatus.MS -> lenh phai hoan thanh, KHONG thay doi CSR tile/regfile/GPR
// Encoding       : func4=0000 | uop=00 | 0 | 0000000000 | func3=000 | 00000 | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Danh sach case :
//   01 [normal] ngay sau reset (CSR = 0, regfile = 0)
//   02 [normal] sau khi cau hinh M=3 N=2 K=7 va nap du lieu: khong gi thay doi
//   03 [edge  ] 2 lenh mrelease lien tiep (lenh thu 2)
//   04 [edge  ] mrelease voi rs1 = 0xFFFFFFFF tren bus (khong duoc dung toi rs1)
// Ket qua        : mrelease.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mrelease;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    initial begin
        tb_begin("mrelease", "mrelease.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h9DC9_E076;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): ngay sau reset (CSR = 0, regfile = 0)
        // ----------------------------------------------------------------------
        case_begin("01", "normal: ngay sau reset (CSR = 0, regfile = 0)");
        run_insn("mrelease", enc_cfg(4'b0000, 1'b0, 10'd0, 5'd0), 0, 0); // phat lenh
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // CSR tile khong doi
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): sau khi cau hinh M=3 N=2 K=7 va nap du lieu: khong gi thay doi
        // ----------------------------------------------------------------------
        case_begin("02", "normal: sau khi cau hinh M=3 N=2 K=7 va nap du lieu: khong gi thay doi");
        set_tile(3, 2, 7);                                           // cau hinh tile
        rf_fill_rand(TR0, seed);                                     // tr0 ngau nhien
        rf_fill_rand(TR1, seed);                                     // tr1 ngau nhien
        rf_fill_rand(TR2, seed);                                     // tr2 ngau nhien
        rf_fill_rand(TR3, seed);                                     // tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // acc0 ngau nhien
        rf_fill_rand(ACC1, seed);                                    // acc1 ngau nhien
        rf_fill_rand(ACC2, seed);                                    // acc2 ngau nhien
        rf_fill_rand(ACC3, seed);                                    // acc3 ngau nhien
        run_insn("mrelease", enc_cfg(4'b0000, 1'b0, 10'd0, 5'd0), 0, 0); // phat lenh
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // CSR tile khong doi
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (edge): 2 lenh mrelease lien tiep (lenh thu 2)
        // ----------------------------------------------------------------------
        case_begin("03", "edge: 2 lenh mrelease lien tiep (lenh thu 2)");
        run_insn("mrelease", enc_cfg(4'b0000, 1'b0, 10'd0, 5'd0), 0, 0); // phat lenh
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // CSR tile khong doi
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): mrelease voi rs1 = 0xFFFFFFFF tren bus (khong duoc dung toi rs1)
        // ----------------------------------------------------------------------
        case_begin("04", "edge: mrelease voi rs1 = 0xFFFFFFFF tren bus (khong duoc dung toi rs1)");
        run_insn("mrelease (rs1 bus = -1)", enc_cfg(4'b0000, 1'b0, 10'd0, 5'd0), 32'hFFFF_FFFF, 32'hFFFF_FFFF); // rs1/rs2 rac
        expect_accept(1);                                            // lenh phai hoan thanh
        check_tile_csr();                                            // CSR tile khong doi
        check_wb(1'b0, 5'd0, 32'h0);                                 // khong ghi GPR
        check_all_regs();                                            // regfile khong doi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
