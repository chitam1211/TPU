`timescale 1ns / 1ps
// =============================================================================
// Testbench lenh : mmaccus.w.b
// Nhom lenh      : Matrix multiplication integer (int8 -> int32)
// Cu phap        : mmaccus.w.b md, ms2, ms1
// Ngu nghia      : md(acc) += ms1(tile A, MxK) * ms2(tile B luu chuyen vi NxK)^T ; tich luy 32-bit wrap
//                  A: khong dau (uint8), B: co dau (int8)
// Encoding       : func4=0001 | uop=10 | size_sup=001 | ms2 | s_size=00 | ms1 | func3=000 | d_size=10 | md | 0101011
// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len
//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.
// Danh sach case :
//   01 [normal] tile day du M=4 N=4 K=16, A/B/C ngau nhien
//   02 [normal] K=4, gia tri nho de doc, C ban dau = 0; byte ngoai K la rac (phai bi bo qua)
//   03 [normal] tile chua day M=2 N=3 K=7 (K khong chia het cho 4)
//   04 [edge  ] moi byte = 0x80 (-128 / 128), K=16: tong tich lon nhat ve do lon
//   05 [edge  ] moi byte = 0xFF (-1 / 255), C = 0x7FFFFFF0 -> tran so 32-bit phai wrap (khong bao hoa)
//   06 [edge  ] K = 1 (chi 1 tich A[i][0]*B[j][0]), byte 0x7F/0x80 xen ke
//   07 [edge  ] K = 5: phan tu k=4 nam o word 1, byte 5..15 la rac phai bi bo qua
//   08 [edge  ] ms1 = ms2 (A va B cung la tr1): C += A * A^T
//   09 [edge  ] K = 0: tong rong -> C giu nguyen (C + 0)
//   10 [edge  ] cau hinh vuot gioi han: M=9 N=6 K=20 -> illegal, khong ghi C, giu nguyen C_init
//   11 [edge  ] bien the int4 (inst[25]=1, s_size=00 -> mmacc*.w.q, Zmint4) chua ho tro -> phai tu choi (RVME cung khong giai ma)
// Ket qua        : mmaccus.w.b.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket
//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)
// =============================================================================
module tb_mmaccus_w_b;
`include "ip_harness.svh"

    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)

    localparam logic [2:0] SIZE_SUP = 3'b001;   // chon bien the: 000 u*u, 001 u*s, 010 s*u, 011 s*s
    localparam bit A_UNS = 1'b1;                     // phan tu A (ms1) khong dau?
    localparam bit B_UNS = 1'b0;                     // phan tu B (ms2) khong dau?

    integer mac_write_count = 0;
    integer mac_writes_before;
    always @(posedge clk)
        if (resetn && dut.mac_reg_we) mac_write_count <= mac_write_count + 1;

    // ------------------------------------------------------------------
    // Ket qua mong doi (tu pre_rf):
    //   C[i][j] = C[i][j] + sum_{k<K} A[i][k] * B[j][k]   (32-bit, wrap)
    //   A = ms1 (tile): byte k cua hang i  -> word k/4, byte k%4
    //   B = ms2 (tile, luu dang chuyen vi): byte k cua hang j
    //   C = md (acc): word [i][j]. Ngoai tile M x N: agnostic.
    // ------------------------------------------------------------------
    task automatic expect_mac(input logic [2:0] md, input logic [2:0] ms1, input logic [2:0] ms2);
        logic [31:0] acc;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                if (i < exp_mtilem && j < exp_mtilen) begin
                    acc = pre_rf[md][i][j];
                    for (int k = 0; k < exp_mtilek; k++)
                        acc = acc + ext8(pre_rf[ms1][i][k / 4], k % 4, A_UNS) *
                                    ext8(pre_rf[ms2][j][k / 4], k % 4, B_UNS);
                    exp_rf[md][i][j] = acc;
                end else begin
                    care_rf[md][i][j] = 32'h0;
                end
            end
        dbg_mode = DBG_MAC; dbg_md = md; dbg_ms1 = ms1; dbg_ms2 = ms2; dbg_k = exp_mtilek;
    endtask

    initial begin
        tb_begin("mmaccus.w.b", "mmaccus.w.b.log");
        reset_dut();                                                 // reset DUT, xoa regfile/bo nho
        seed = 32'h922B_9D40;

        // ----------------------------------------------------------------------
        // CASE 01 (normal): tile day du M=4 N=4 K=16, A/B/C ngau nhien
        // ----------------------------------------------------------------------
        case_begin("01", "normal: tile day du M=4 N=4 K=16, A/B/C ngau nhien");
        set_tile(4, 4, 16);                                          // M = 4, N = 4, K = 16
        rf_fill_rand(TR0, seed);                                     // A = tr0 (16 byte moi hang)
        rf_fill_rand(TR1, seed);                                     // B = tr1 (hang j = cot j cua B)
        rf_fill_rand(ACC0, seed);                                    // C = acc0 (gia tri tich luy ban dau)
        run_insn("mmaccus.w.b acc0, tr1, tr0", enc_mma(4'b0001, SIZE_SUP, TR1, 2'b00, TR0, 2'b10, ACC0), 0, 0); // phat lenh
        expect_mac(ACC0, TR0, TR1);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 02 (normal): K=4, gia tri nho de doc, C ban dau = 0; byte ngoai K la rac (phai bi bo qua)
        // ----------------------------------------------------------------------
        case_begin("02", "normal: K=4, gia tri nho de doc, C ban dau = 0; byte ngoai K la rac (phai bi bo qua)");
        set_tile(4, 4, 4);                                           // M = 4, N = 4, K = 4
        // A = tr2: word 0 cua moi hang chua 4 phan tu (k = 0..3), word 1..3 = rac 0x7F7F7F7F
        rf_set(TR2, 0, 0, 32'h0403_0201);                            // tr2[0][0] = A[0][0..3] = [1, 2, 3, 4]
        rf_set(TR2, 0, 1, 32'h7F7F_7F7F);                            // tr2[0][1] = rac ngoai K
        rf_set(TR2, 0, 2, 32'h7F7F_7F7F);                            // tr2[0][2] = rac ngoai K
        rf_set(TR2, 0, 3, 32'h7F7F_7F7F);                            // tr2[0][3] = rac ngoai K
        rf_set(TR2, 1, 0, 32'h0807_0605);                            // tr2[1][0] = A[1][0..3] = [5, 6, 7, 8]
        rf_set(TR2, 1, 1, 32'h7F7F_7F7F);                            // tr2[1][1] = rac ngoai K
        rf_set(TR2, 1, 2, 32'h7F7F_7F7F);                            // tr2[1][2] = rac ngoai K
        rf_set(TR2, 1, 3, 32'h7F7F_7F7F);                            // tr2[1][3] = rac ngoai K
        rf_set(TR2, 2, 0, 32'h281E_140A);                            // tr2[2][0] = A[2][0..3] = [10, 20, 30, 40]
        rf_set(TR2, 2, 1, 32'h7F7F_7F7F);                            // tr2[2][1] = rac ngoai K
        rf_set(TR2, 2, 2, 32'h7F7F_7F7F);                            // tr2[2][2] = rac ngoai K
        rf_set(TR2, 2, 3, 32'h7F7F_7F7F);                            // tr2[2][3] = rac ngoai K
        rf_set(TR2, 3, 0, 32'h0302_0164);                            // tr2[3][0] = A[3][0..3] = [100, 1, 2, 3]
        rf_set(TR2, 3, 1, 32'h7F7F_7F7F);                            // tr2[3][1] = rac ngoai K
        rf_set(TR2, 3, 2, 32'h7F7F_7F7F);                            // tr2[3][2] = rac ngoai K
        rf_set(TR2, 3, 3, 32'h7F7F_7F7F);                            // tr2[3][3] = rac ngoai K
        // B = tr3: hang j la cot j cua B
        rf_set(TR3, 0, 0, 32'h0000_0001);                            // tr3[0][0] = B[0..3][0] = [1, 0, 0, 0]
        rf_set(TR3, 0, 1, 32'h8181_8181);                            // tr3[0][1] = rac ngoai K
        rf_set(TR3, 0, 2, 32'h8181_8181);                            // tr3[0][2] = rac ngoai K
        rf_set(TR3, 0, 3, 32'h8181_8181);                            // tr3[0][3] = rac ngoai K
        rf_set(TR3, 1, 0, 32'h0000_0100);                            // tr3[1][0] = B[0..3][1] = [0, 1, 0, 0]
        rf_set(TR3, 1, 1, 32'h8181_8181);                            // tr3[1][1] = rac ngoai K
        rf_set(TR3, 1, 2, 32'h8181_8181);                            // tr3[1][2] = rac ngoai K
        rf_set(TR3, 1, 3, 32'h8181_8181);                            // tr3[1][3] = rac ngoai K
        rf_set(TR3, 2, 0, 32'h0101_0101);                            // tr3[2][0] = B[0..3][2] = [1, 1, 1, 1]
        rf_set(TR3, 2, 1, 32'h8181_8181);                            // tr3[2][1] = rac ngoai K
        rf_set(TR3, 2, 2, 32'h8181_8181);                            // tr3[2][2] = rac ngoai K
        rf_set(TR3, 2, 3, 32'h8181_8181);                            // tr3[2][3] = rac ngoai K
        rf_set(TR3, 3, 0, 32'hFB04_FD02);                            // tr3[3][0] = B[0..3][3] = [2, -3, 4, -5]
        rf_set(TR3, 3, 1, 32'h8181_8181);                            // tr3[3][1] = rac ngoai K
        rf_set(TR3, 3, 2, 32'h8181_8181);                            // tr3[3][2] = rac ngoai K
        rf_set(TR3, 3, 3, 32'h8181_8181);                            // tr3[3][3] = rac ngoai K
        rf_fill(ACC1, 32'h0);                                        // C = acc1 = 0
        run_insn("mmaccus.w.b acc1, tr3, tr2", enc_mma(4'b0001, SIZE_SUP, TR3, 2'b00, TR2, 2'b10, ACC1), 0, 0); // phat lenh
        expect_mac(ACC1, TR2, TR3);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 03 (normal): tile chua day M=2 N=3 K=7 (K khong chia het cho 4)
        // ----------------------------------------------------------------------
        case_begin("03", "normal: tile chua day M=2 N=3 K=7 (K khong chia het cho 4)");
        set_tile(2, 3, 7);                                           // M = 2, N = 3, K = 7
        rf_fill_rand(TR0, seed);                                     // A = tr0
        rf_fill_rand(TR2, seed);                                     // B = tr2
        rf_fill_rand(ACC2, seed);                                    // C = acc2
        run_insn("mmaccus.w.b acc2, tr2, tr0", enc_mma(4'b0001, SIZE_SUP, TR2, 2'b00, TR0, 2'b10, ACC2), 0, 0); // phat lenh
        expect_mac(ACC2, TR0, TR2);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 04 (edge): moi byte = 0x80 (-128 / 128), K=16: tong tich lon nhat ve do lon
        // ----------------------------------------------------------------------
        case_begin("04", "edge: moi byte = 0x80 (-128 / 128), K=16: tong tich lon nhat ve do lon");
        set_tile(4, 4, 16);                                          // M = 4, N = 4, K = 16
        rf_fill(TR0, 32'h8080_8080);                                 // A: tat ca byte = 0x80
        rf_fill(TR1, 32'h8080_8080);                                 // B: tat ca byte = 0x80
        rf_fill(ACC0, 32'h0);                                        // C = 0
        run_insn("mmaccus.w.b acc0, tr1, tr0", enc_mma(4'b0001, SIZE_SUP, TR1, 2'b00, TR0, 2'b10, ACC0), 0, 0); // phat lenh
        expect_mac(ACC0, TR0, TR1);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 05 (edge): moi byte = 0xFF (-1 / 255), C = 0x7FFFFFF0 -> tran so 32-bit phai wrap (khong bao hoa)
        // ----------------------------------------------------------------------
        case_begin("05", "edge: moi byte = 0xFF (-1 / 255), C = 0x7FFFFFF0 -> tran so 32-bit phai wrap (khong bao hoa)");
        set_tile(4, 4, 16);                                          // M = 4, N = 4, K = 16
        rf_fill(TR0, 32'hFFFF_FFFF);                                 // A: tat ca byte = 0xFF
        rf_fill(TR1, 32'hFFFF_FFFF);                                 // B: tat ca byte = 0xFF
        rf_fill(ACC3, 32'h7FFF_FFF0);                                // C = INT32_MAX - 15
        run_insn("mmaccus.w.b acc3, tr1, tr0", enc_mma(4'b0001, SIZE_SUP, TR1, 2'b00, TR0, 2'b10, ACC3), 0, 0); // phat lenh
        expect_mac(ACC3, TR0, TR1);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 06 (edge): K = 1 (chi 1 tich A[i][0]*B[j][0]), byte 0x7F/0x80 xen ke
        // ----------------------------------------------------------------------
        case_begin("06", "edge: K = 1 (chi 1 tich A[i][0]*B[j][0]), byte 0x7F/0x80 xen ke");
        set_tile(4, 4, 1);                                           // M = 4, N = 4, K = 1
        rf_fill(TR0, 32'h807F_807F);                                 // A: byte0 = 0x7F (127)
        rf_fill(TR1, 32'h7F80_7F80);                                 // B: byte0 = 0x80 (-128 / 128)
        rf_fill_rand(ACC1, seed);                                    // C = acc1 ngau nhien
        run_insn("mmaccus.w.b acc1, tr1, tr0", enc_mma(4'b0001, SIZE_SUP, TR1, 2'b00, TR0, 2'b10, ACC1), 0, 0); // phat lenh
        expect_mac(ACC1, TR0, TR1);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 07 (edge): K = 5: phan tu k=4 nam o word 1, byte 5..15 la rac phai bi bo qua
        // ----------------------------------------------------------------------
        case_begin("07", "edge: K = 5: phan tu k=4 nam o word 1, byte 5..15 la rac phai bi bo qua");
        set_tile(4, 4, 5);                                           // M = 4, N = 4, K = 5
        rf_fill_rand(TR2, seed);                                     // A = tr2 ngau nhien (ca phan rac)
        rf_fill_rand(TR3, seed);                                     // B = tr3 ngau nhien
        rf_fill_rand(ACC0, seed);                                    // C = acc0
        run_insn("mmaccus.w.b acc0, tr3, tr2", enc_mma(4'b0001, SIZE_SUP, TR3, 2'b00, TR2, 2'b10, ACC0), 0, 0); // phat lenh
        expect_mac(ACC0, TR2, TR3);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 08 (edge): ms1 = ms2 (A va B cung la tr1): C += A * A^T
        // ----------------------------------------------------------------------
        case_begin("08", "edge: ms1 = ms2 (A va B cung la tr1): C += A * A^T");
        set_tile(4, 4, 16);                                          // M = 4, N = 4, K = 16
        rf_fill_rand(TR1, seed);                                     // A = B = tr1
        rf_fill_rand(ACC2, seed);                                    // C = acc2
        run_insn("mmaccus.w.b acc2, tr1, tr1", enc_mma(4'b0001, SIZE_SUP, TR1, 2'b00, TR1, 2'b10, ACC2), 0, 0); // phat lenh
        expect_mac(ACC2, TR1, TR1);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 09 (edge): K = 0: tong rong -> C giu nguyen (C + 0)
        // ----------------------------------------------------------------------
        case_begin("09", "edge: K = 0: tong rong -> C giu nguyen (C + 0)");
        set_tile(4, 4, 0);                                           // M = 4, N = 4, K = 0
        rf_fill_rand(TR0, seed);                                     // A = tr0
        rf_fill_rand(TR1, seed);                                     // B = tr1
        rf_fill_rand(ACC1, seed);                                    // C = acc1 (phai khong doi)
        run_insn("mmaccus.w.b acc1, tr1, tr0", enc_mma(4'b0001, SIZE_SUP, TR1, 2'b00, TR0, 2'b10, ACC1), 0, 0); // phat lenh
        expect_mac(ACC1, TR0, TR1);                                  // tinh C mong doi
        expect_accept(1);                                            // lenh phai duoc chap nhan + hoan thanh
        check_val("int_mac_illegal", 32'd0, {31'b0, dut.int_mac_illegal}); // lenh hop le
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 10 (edge): cau hinh vuot gioi han: M=9 N=6 K=20 -> illegal, khong ghi C, giu nguyen C_init
        // ----------------------------------------------------------------------
        case_begin("10", "edge: cau hinh vuot gioi han: M=9 N=6 K=20 -> illegal, khong ghi C, giu nguyen C_init");
        set_tile(9, 6, 20);                                          // M = 9, N = 6, K = 20
        check_tile_csr();                                            // CSR phai giu nguyen M=9 N=6 K=20
        rf_fill_rand(TR3, seed);                                     // A = tr3
        rf_fill_rand(TR0, seed);                                     // B = tr0
        rf_fill_rand(ACC3, seed);                                    // C = acc3
        mac_writes_before = mac_write_count;                         // dem so lan ghi C cua lenh
        run_insn("mmaccus.w.b acc3, tr0, tr3", enc_mma(4'b0001, SIZE_SUP, TR0, 2'b00, TR3, 2'b10, ACC3), 0, 0); // phat lenh
        expect_accept(1);                                            // encoding hop le, hoan thanh voi co illegal
        check_val("int_mac_illegal", 32'd1, {31'b0, dut.int_mac_illegal}); // cau hinh vuot gioi han
        check_val("MAC write count", 32'd0, mac_write_count - mac_writes_before); // khong duoc ghi C
        logln("    expected: C giu nguyen C_init; illegal=1; khong ghi C"); // khong tinh phep MAC cho lenh illegal
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        // ----------------------------------------------------------------------
        // CASE 11 (edge): bien the int4 (inst[25]=1, s_size=00 -> mmacc*.w.q, Zmint4) chua ho tro -> phai tu choi (RVME cung khong giai ma)
        // ----------------------------------------------------------------------
        case_begin("11", "edge: bien the int4 (inst[25]=1, s_size=00 -> mmacc*.w.q, Zmint4) chua ho tro -> phai tu choi (RVME cung khong giai ma)");
        set_tile(4, 4, 16);                                          // M = 4, N = 4, K = 16
        run_insn("mmaccus.w.b acc0, tr1, tr0", enc_mma(4'b0001, SIZE_SUP | 3'b100, TR1, 2'b00, TR0, 2'b10, ACC0), 0, 0); // phat lenh
        expect_accept(0);                                            // encoding khong ho tro -> phai bi tu choi
        check_all_regs();                                            // so sanh 8 thanh ghi
        case_end();

        tb_finish();                                                 // in tong ket PASS/FAIL
    end
endmodule
