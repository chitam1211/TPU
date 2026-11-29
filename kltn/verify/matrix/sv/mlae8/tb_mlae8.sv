`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mlae8
// Nhom lenh      : Load/Store tile (load, ma tran A, e8)
// Cu phap        : mlae8 md, (rs1), rs2
// Ngu nghia      : thanh ghi tile[r][...] <- mem[rs1 + r*rs2 ...]
//                  rs1 = dia chi base (byte), rs2 = stride hang (byte); so hang = M, so cot = K (e8)
// Encoding       : func4=0000 | uop=01 | ls=0 | rs2 | rs1 | func3=000 | d_size=00 | md/ms3 | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Bo nho mo hinh 4 KB trong harness (giao thuc request -> valid 1 chu ky).
// Danh sach case :
//   01 [normal] tile day du: M=4, K=16, base=0x100, stride=16 (cac hang lien tiep)
//   02 [normal] stride = 32 (giua cac hang co khoang trong), base=0x200
//   03 [normal] tile chua day: M=3, K=8, base=0x340, stride=24
//   04 [edge  ] K=5: hang co 1 word day + 1 byte le (word cuoi chua day)
//   05 [edge  ] K=3: chi 3 byte dau moi hang
//   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi
//   07 [edge  ] base o cuoi bo nho: 0xFC0, 4 hang x 16 byte -> 0xFC0..0xFFF
//   08 [edge  ] M = 0: tile rong -> khong truyen du lieu nao
//   09 [edge  ] K = 0: hang rong -> khong truyen du lieu nao
//   10 [edge  ] cau hinh vuot gioi han: M=9, K=20 -> illegal, khong truyen du lieu (proposal 5.3)
//   11 [edge  ] thanh ghi chi so lon nhat tr3, cac thanh ghi khac phai giu nguyen
//   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> DUT phai tu choi
// Ket qua        : mlae8.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mlae8;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    localparam logic [3:0] FUNC4    = 4'b0000;   // 0000 = tile A, 0001 = tile B, 0010 = tile C (acc)
    localparam logic       IS_STORE = 1'b0;        // 0 = load, 1 = store
    localparam logic [1:0] DSIZE    = 2'b00;      // 00 = e8, 10 = e32
    localparam int         ESIZE    = 1;             // so byte moi phan tu

    // Kich thuoc tile cua ma tran A: so hang = M, so cot = K (lay tu CSR mtile*)
    function automatic int ls_rows();
        return (exp_mtilem > 4) ? 4 : exp_mtilem;
    endfunction
    function automatic int ls_row_bytes();                // byte moi hang, toi da 16 (TRLEN = 128 bit)
        return (exp_mtilek * ESIZE > 16) ? 16 : exp_mtilek * ESIZE;
    endfunction

    // ------------------------------------------------------------------
    // LOAD: reg[r][w] = mem[base + r*stride + 4*w] voi r < rows, 4*w < row_bytes.
    // Byte nam ngoai row_bytes (word cuoi chua day) va hang/word ngoai tile: agnostic.
    // ------------------------------------------------------------------
    task automatic expect_load(input logic [2:0] md, input int base, input int stride);
        int nb;
        for (int r = 0; r < 4; r++)
            for (int w = 0; w < 4; w++) begin
                nb = ls_row_bytes() - 4 * w;              // so byte hop le trong word nay
                if (r < ls_rows() && nb > 0) begin
                    exp_rf[md][r][w] = exp_mem[(base + r * stride + 4 * w) >> 2];
                    if (nb < 4) care_rf[md][r][w] = (32'h1 << (8 * nb)) - 1;   // chi so byte thap
                end else begin
                    care_rf[md][r][w] = 32'h0;
                end
            end
    endtask

    // ------------------------------------------------------------------
    // STORE: mem[base + r*stride + b] = reg[r] byte b, voi r < rows, b < row_bytes.
    // Moi byte khac cua bo nho phai GIU NGUYEN (kiem tra toan bo 4 KB).
    // ------------------------------------------------------------------
    task automatic expect_store(input logic [2:0] ms, input int base, input int stride);
        int a;
        for (int r = 0; r < ls_rows(); r++)
            for (int b = 0; b < ls_row_bytes(); b++) begin
                a = base + r * stride + b;
                exp_mem[a >> 2][8 * (a % 4) +: 8] = pre_rf[ms][r][b / 4][8 * (b % 4) +: 8];
            end
    endtask

    initial begin
        tb_begin("mlae8", "mlae8.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'hF696_4B81;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): tile day du: M=4, K=16, base=0x100, stride=16 (cac hang lien tiep)
        // ----------------------------------------------------------------------
        case_begin("01", "normal: tile day du: M=4, K=16, base=0x100, stride=16 (cac hang lien tiep)");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 16);                                          // M=4 N=2 K=16 -> M = 4 hang, K = 16 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h100, 32'h10); // rs1(x10) = 0x100 base, rs2(x11) = 16 stride
        expect_load(TR0, 32'h100, 16);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): stride = 32 (giua cac hang co khoang trong), base=0x200
        // ----------------------------------------------------------------------
        case_begin("02", "normal: stride = 32 (giua cac hang co khoang trong), base=0x200");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 16);                                          // M=4 N=2 K=16 -> M = 4 hang, K = 16 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h200, 32'h20); // rs1(x10) = 0x200 base, rs2(x11) = 32 stride
        expect_load(TR0, 32'h200, 32);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): tile chua day: M=3, K=8, base=0x340, stride=24
        // ----------------------------------------------------------------------
        case_begin("03", "normal: tile chua day: M=3, K=8, base=0x340, stride=24");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(3, 2, 8);                                           // M=3 N=2 K=8 -> M = 3 hang, K = 8 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h340, 32'h18); // rs1(x10) = 0x340 base, rs2(x11) = 24 stride
        expect_load(TR0, 32'h340, 24);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): K=5: hang co 1 word day + 1 byte le (word cuoi chua day)
        // ----------------------------------------------------------------------
        case_begin("04", "edge: K=5: hang co 1 word day + 1 byte le (word cuoi chua day)");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 5);                                           // M=4 N=2 K=5 -> M = 4 hang, K = 5 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h400, 32'h10); // rs1(x10) = 0x400 base, rs2(x11) = 16 stride
        expect_load(TR0, 32'h400, 16);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): K=3: chi 3 byte dau moi hang
        // ----------------------------------------------------------------------
        case_begin("05", "edge: K=3: chi 3 byte dau moi hang");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 3);                                           // M=4 N=2 K=3 -> M = 4 hang, K = 3 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h480, 32'h10); // rs1(x10) = 0x480 base, rs2(x11) = 16 stride
        expect_load(TR0, 32'h480, 16);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): stride = 0: moi hang dung chung 1 dia chi
        // ----------------------------------------------------------------------
        case_begin("06", "edge: stride = 0: moi hang dung chung 1 dia chi");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 16);                                          // M=4 N=2 K=16 -> M = 4 hang, K = 16 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h500, 32'h0); // rs1(x10) = 0x500 base, rs2(x11) = 0 stride
        expect_load(TR0, 32'h500, 0);                                // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): base o cuoi bo nho: 0xFC0, 4 hang x 16 byte -> 0xFC0..0xFFF
        // ----------------------------------------------------------------------
        case_begin("07", "edge: base o cuoi bo nho: 0xFC0, 4 hang x 16 byte -> 0xFC0..0xFFF");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 16);                                          // M=4 N=2 K=16 -> M = 4 hang, K = 16 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'hFC0, 32'h10); // rs1(x10) = 0xFC0 base, rs2(x11) = 16 stride
        expect_load(TR0, 32'hFC0, 16);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 08 (edge): M = 0: tile rong -> khong truyen du lieu nao
        // ----------------------------------------------------------------------
        case_begin("08", "edge: M = 0: tile rong -> khong truyen du lieu nao");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(0, 2, 16);                                          // M=0 N=2 K=16 -> M = 0 hang, K = 16 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h100, 32'h10); // rs1(x10) = 0x100 base, rs2(x11) = 16 stride
        expect_load(TR0, 32'h100, 16);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 09 (edge): K = 0: hang rong -> khong truyen du lieu nao
        // ----------------------------------------------------------------------
        case_begin("09", "edge: K = 0: hang rong -> khong truyen du lieu nao");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 0);                                           // M=4 N=2 K=0 -> M = 4 hang, K = 0 phan tu/hang
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h100, 32'h10); // rs1(x10) = 0x100 base, rs2(x11) = 16 stride
        expect_load(TR0, 32'h100, 16);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 10 (edge): cau hinh vuot gioi han: M=9, K=20 -> illegal, khong truyen du lieu (proposal 5.3)
        // ----------------------------------------------------------------------
        case_begin("10", "edge: cau hinh vuot gioi han: M=9, K=20 -> illegal, khong truyen du lieu (proposal 5.3)");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(9, 2, 20);                                          // M=9 N=2 K=20 -> M = 9 hang, K = 20 phan tu/hang (vuot gioi han)
        run_insn("mlae8 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR0), 32'h600, 32'h10); // rs1(x10) = 0x600 base, rs2(x11) = 16 stride
        expect_accept(1);                                            // encoding hop le, hoan thanh voi co illegal
        check_val("ls_illegal", 32'd1, {31'b0, dut.ls_illegal});     // tile vuot gioi han -> illegal
        check_all_regs();                                            // regfile khong doi
        check_mem_all();                                             // bo nho khong doi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 11 (edge): thanh ghi chi so lon nhat tr3, cac thanh ghi khac phai giu nguyen
        // ----------------------------------------------------------------------
        case_begin("11", "edge: thanh ghi chi so lon nhat tr3, cac thanh ghi khac phai giu nguyen");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 16);                                          // M=4 N=2 K=16 -> M = 4 hang, K = 16 phan tu/hang
        run_insn("mlae8 tr3, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, DSIZE, TR3), 32'h700, 32'h10); // rs1(x10) = 0x700 base, rs2(x11) = 16 stride
        expect_load(TR3, 32'h700, 16);                               // cap nhat thanh ghi mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_all_regs();                                            // so sanh 8 thanh ghi
        check_mem_all();                                             // load khong duoc lam thay doi bo nho
        case_end();

        // ----------------------------------------------------------------------
        // CASE 12 (edge): do rong e16 (d_size = 01) chua ho tro -> DUT phai tu choi
        // ----------------------------------------------------------------------
        case_begin("12", "edge: do rong e16 (d_size = 01) chua ho tro -> DUT phai tu choi");
        mem_fill_rand(0, 4096, seed);                                // bo nho 4 KB = du lieu ngau nhien
        rf_fill_rand(TR0, seed);                                     // dich tr0 = gia tri cu
        rf_fill_rand(TR3, seed);                                     // dich tr3 = gia tri cu
        rf_fill_rand(TR1, seed);                                     // thanh ghi khac (phai giu nguyen)
        set_tile(4, 2, 16);                                          // M=4 N=2 K=16 -> M = 4 hang, K = 16 phan tu/hang
        run_insn("mlae16 tr0, (x10), x11", enc_ls(FUNC4, IS_STORE, 5'd11, 5'd10, 2'b01, TR0), 32'h100, 32'h10); // rs1(x10) = 0x100 base, rs2(x11) = 16 stride
        expect_accept(0);                                            // encoding khong ho tro -> phai bi tu choi
        check_all_regs();                                            // regfile khong doi
        check_mem_all();                                             // bo nho khong doi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
