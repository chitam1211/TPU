`timescale 1ns / 1ps
// =============================================================================
// Testbench he thong : tb_system
// -----------------------------------------------------------------------------
// DUT      : rv32if_matrix_microprocessor = CPU RV32IF pipeline 5 tang + core ma tran
//            (matrix_core_v2) + bo nho lenh 1 KB + bo nho du lieu 1 KB.
// Muc dich : chay 1 chuong trinh tron lenh scalar va CA 58 lenh ma tran ma RTL ho
//            tro, kiem tra he thong (fetch/decode/stall/forward/ghi nguoc GPR,
//            chia se cong bo nho giua CPU va load/store ma tran) hoat dong dung.
//
// Phuong phap: dong bo theo lenh commit (lockstep co-simulation)
//   * Lenh ma tran "commit" khi matrix_done = 1 (lenh dang o tang EX).
//   * Lenh scalar commit khi toi tang WB (instruction_wb != 0, bo qua bubble).
//   * Moi lenh commit duoc doi chieu voi chuong trinh (theo thu tu):
//       - dung lenh ke tiep           -> chay ISS (matrix_iss.svh) va so ket qua
//       - lenh truoc do lap lai       -> FAIL "bi thuc thi 2 lan"
//       - nhay toi lenh phia sau      -> cac lenh bi nhay qua FAIL "bi bo qua"
//   * ISS chay theo DUNG luong lenh DUT thuc thi va duoc dong bo lai sau moi loi
//     -> 1 loi khong lam sai day chuyen cac lenh sau.
//   * Lenh ma tran: so 8 thanh ghi ma tran, CSR tile, toan bo bo nho, ghi GPR.
//   * Lenh scalar: so lan ghi GPR (rd, du lieu); sw: so o nho dich.
//
// Che do bien dich:
//   (mac dinh)            chuong trinh viet tu nhien -> phan anh dung hanh vi he thong.
//   +define+FETCH_WORKAROUND  chen NOP quanh cac chuoi lenh ma tran de tranh loi
//                         fetch khi stall (xem README) -> kiem tra phan con lai.
// Log      : system_test.log / system_test_workaround.log (PASS/FAIL tung lenh, du lieu
//            sai, tong ket); dut_trace*.txt (trang thai sau moi lenh ma tran, doi chieu rvme)
// Luu y hazard cua CPU: chi forward tu tang MEM -> lenh phu thuoc phai lien ke
//            (khoang cach 1) hoac cach >= 4 lenh; chuong trinh chen NOP dung cho.
// =============================================================================
module tb_system;
    import tb_matrix_pkg::*;

    // ---------------------------------------------------------------------
    // Clock / reset / DUT
    // ---------------------------------------------------------------------
    logic clk = 1'b0;
    logic rst = 1'b0;                 // rst tich cuc muc thap
    always #5 clk = ~clk;

    logic [31:0] host_rdata, dbg_m, dbg_n, dbg_k;
    logic        mx_busy, mx_done;

    rv32if_matrix_microprocessor dut (
        .clk(clk), .rst(rst), .instruction(32'h0),
        .matrix_host_reg_we(1'b0), .matrix_host_reg_id(3'd0), .matrix_host_reg_row_idx(3'd0),
        .matrix_host_reg_beat_idx(3'd0), .matrix_host_reg_wdata(32'h0),
        .matrix_host_read_id(3'd0), .matrix_host_read_row(3'd0), .matrix_host_read_beat(3'd0),
        .matrix_host_reg_rdata(host_rdata),
        .matrix_debug_mtilem(dbg_m), .matrix_debug_mtilen(dbg_n), .matrix_debug_mtilek(dbg_k),
        .matrix_busy(mx_busy), .matrix_done(mx_done)
    );

    `include "matrix_iss.svh"

    // ---------------------------------------------------------------------
    // Chuong trinh
    // ---------------------------------------------------------------------
    localparam int MAXP = 256;                     // bo nho lenh 256 word
    localparam logic [31:0] NOP = 32'h0000_0013;   // addi x0, x0, 0
    localparam logic [31:0] JAL_SELF = 32'h0000_006F;   // jal x0, 0

    logic [31:0] prog      [0:MAXP-1];
    string       prog_asm  [0:MAXP-1];
    int          prog_kind [0:MAXP-1];  // 0 = nop/jal (khong tinh), 1 = scalar, 2 = matrix
    int          prog_err  [0:MAXP-1];  // so loi du lieu
    int          prog_cnt  [0:MAXP-1];  // so lan DUT thuc thi lenh nay
    bit          prog_drop [0:MAXP-1];  // bi bo qua
    int          nprog = 0;
    int          chain = 0;             // so lenh ma tran lien tiep vua phat (cho workaround)

    int logf, tracef;
    int n_unknown = 0;
    int p_next = 0;                     // chi so lenh ke tiep ky vong trong chuong trinh
    int n_commit = 0;

    task automatic logln(input string s);
        $display("%s", s);
        $fdisplay(logf, "%s", s);
    endtask

    // ---------------------------------------------------------------------
    // Ma hoa lenh scalar RV32I
    // ---------------------------------------------------------------------
    function automatic logic [31:0] e_addi(input int rd, input int rs1, input int imm);
        return {12'(imm), 5'(rs1), 3'b000, 5'(rd), 7'b0010011};
    endfunction
    function automatic logic [31:0] e_xori(input int rd, input int rs1, input int imm);
        return {12'(imm), 5'(rs1), 3'b100, 5'(rd), 7'b0010011};
    endfunction
    function automatic logic [31:0] e_lui(input int rd, input logic [19:0] imm20);
        return {imm20, 5'(rd), 7'b0110111};
    endfunction
    function automatic logic [31:0] e_rtype(input logic [6:0] f7, input int rd, input int rs1,
                                            input int rs2, input logic [2:0] f3);
        return {f7, 5'(rs2), 5'(rs1), f3, 5'(rd), 7'b0110011};
    endfunction
    function automatic logic [31:0] e_sw(input int rs2, input int rs1, input int imm);
        logic [11:0] i;
        i = 12'(imm);
        return {i[11:5], 5'(rs2), 5'(rs1), 3'b010, i[4:0], 7'b0100011};
    endfunction
    function automatic logic [31:0] e_lw(input int rd, input int rs1, input int imm);
        return {12'(imm), 5'(rs1), 3'b010, 5'(rd), 7'b0000011};
    endfunction
    function automatic logic [31:0] e_ew(input logic [3:0] f4, input logic [1:0] uop, input int row,
                                         input logic [2:0] md, input logic [2:0] ms2, input logic [2:0] ms1);
        return enc_ew(f4, uop, (row < 0) ? 3'd7 : 3'(row), ms2, ms1, md);
    endfunction

    // ---------------------------------------------------------------------
    // Ghi lenh vao chuong trinh
    // ---------------------------------------------------------------------
    task automatic put(input logic [31:0] insn, input string asm_txt, input int kind);
        prog[nprog] = insn; prog_asm[nprog] = asm_txt; prog_kind[nprog] = kind;
        nprog++;
    endtask

    task automatic nops(input int n);
        for (int i = 0; i < n; i++) put(NOP, "nop", 0);
    endtask

    task automatic emit_scalar(input logic [31:0] insn, input string asm_txt);
`ifdef FETCH_WORKAROUND
        // ket thuc 1 chuoi lenh ma tran: NOP de lenh bi mat/bi lap chi la NOP
        if (chain > 0) put(NOP, "nop  (workaround)", 0);
        if (chain > 0) put(NOP, "nop  (workaround)", 0);
        if (chain > 0 && chain < 3) put(NOP, "nop  (workaround)", 0);
`endif
        chain = 0;
        put(insn, asm_txt, (insn == NOP || insn == JAL_SELF) ? 0 : 1);
    endtask

    task automatic emit_mx(input logic [31:0] insn, input string asm_txt);
`ifdef FETCH_WORKAROUND
        // lenh o vi tri thu 3 cua chuoi se bi mat khi stall bat dau -> dat NOP o do
        if (chain == 2) put(NOP, "nop  (workaround)", 0);
`endif
        chain++;
        put(insn, asm_txt, 2);
    endtask

    // ---------------------------------------------------------------------
    // Du lieu ban dau trong bo nho (ca DUT va ISS)
    // ---------------------------------------------------------------------
    task automatic mem_init(input int byte_addr, input logic [31:0] v);
        dut.u_data_memory.u_memory.mem[byte_addr >> 2] = v;
        iss_mem[byte_addr >> 2] = v;
    endtask

    task automatic build_data();
        logic [31:0] s;
        s = 32'h5EED_0001;
        for (int w = 0; w < 256; w++) mem_init(w * 4, 32'h0);
        // 0x000: A int8 (4 hang x 16 byte) ; 0x040: B int8 ; 0x080: C int32 4x4
        for (int a = 32'h000; a < 32'h0C0; a += 4) begin s = lcg_next(s); mem_init(a, s); end
        // 0x0C0: A FP32 ; 0x100: B FP32 ; 0x140: C FP32 (so ngau nhien 2^-8..2^8)
        for (int a = 32'h0C0; a < 32'h180; a += 4) begin s = lcg_next(s); mem_init(a, fp_from_rand(s)); end
        // 0x180: vung du lieu se bi ghi de boi store tile chua day (phan 6)
        for (int a = 32'h180; a < 32'h1C0; a += 4) begin s = lcg_next(s); mem_init(a, s); end
    endtask

    // ---------------------------------------------------------------------
    // CHUONG TRINH KIEM TRA
    // ---------------------------------------------------------------------
    task automatic build_program();
`ifdef FETCH_WORKAROUND
        nops(1);                                                   // lenh dau bi fetch 2 lan sau reset
`endif
        // ===== P0: khoi tao GPR (dia chi, stride, hang so) =====
        emit_scalar(e_addi(1, 0, 'h000), "addi x1, x0, 0x000     # base A int8");
        emit_scalar(e_addi(2, 0, 16),    "addi x2, x0, 16        # stride 16 byte");
        emit_scalar(e_addi(3, 0, 'h040), "addi x3, x0, 0x040     # base B int8");
        emit_scalar(e_addi(4, 0, 'h080), "addi x4, x0, 0x080     # base C int32");
        emit_scalar(e_addi(5, 0, 'h0C0), "addi x5, x0, 0x0C0     # base A fp32");
        emit_scalar(e_addi(6, 0, 'h100), "addi x6, x0, 0x100     # base B fp32");
        emit_scalar(e_addi(7, 0, 'h140), "addi x7, x0, 0x140     # base C fp32");
        emit_scalar(e_addi(8, 0, 'h180), "addi x8, x0, 0x180     # vung ghi tile chua day");
        emit_scalar(e_addi(9, 0, 'h200), "addi x9, x0, 0x200     # out: C int");
        emit_scalar(e_addi(10, 0, 'h240), "addi x10, x0, 0x240   # out: A int8");
        emit_scalar(e_addi(11, 0, 'h280), "addi x11, x0, 0x280   # out: B int8");
        emit_scalar(e_addi(12, 0, 'h2C0), "addi x12, x0, 0x2C0   # out: element-wise");
        emit_scalar(e_addi(13, 0, 'h300), "addi x13, x0, 0x300   # out: misc");
        emit_scalar(e_addi(14, 0, 'h380), "addi x14, x0, 0x380   # out: C fp32");
        emit_scalar(e_addi(15, 0, -7),    "addi x15, x0, -7      # gia tri am cho mdupw");
        emit_scalar(e_lui(17, 20'h12345), "lui  x17, 0x12345");
        emit_scalar(e_addi(17, 17, 'h678), "addi x17, x17, 0x678 # x17 = 0x12345678 (forward MEM->EX)");
        emit_scalar(e_addi(16, 0, 3),     "addi x16, x0, 3");
        emit_scalar(e_addi(18, 0, 9),     "addi x18, x0, 9       # chi so phan tu [2][1]");
        emit_scalar(e_addi(19, 0, 2),     "addi x19, x0, 2");
        emit_scalar(e_addi(20, 0, 'h3C0), "addi x20, x0, 0x3C0   # out: B fp32");
        emit_scalar(e_lui(25, 20'hFFFFF), "lui  x25, 0xFFFFF     # x25 = 0xFFFFF000 (K vuot gioi han)");
        nops(3);                                                   // tranh hazard RAW

        // ===== P1: cau hinh tile =====
        emit_mx(enc_cfg(4'b0010, 1'b0, 10'd4, 5'd0),  "msettilemi 4");
        emit_mx(enc_cfg(4'b0011, 1'b0, 10'd4, 5'd0),  "msettileni 4");
        emit_mx(enc_cfg(4'b0001, 1'b0, 10'd16, 5'd0), "msettileki 16");

        // ===== P2: load + nhan ma tran so nguyen + store =====
        emit_mx(enc_ls(4'b0000, 1'b0, 5'd2, 5'd1, 2'b00, TR0),  "mlae8  tr0, (x1), x2");
        emit_mx(enc_ls(4'b0001, 1'b0, 5'd2, 5'd3, 2'b00, TR1),  "mlbe8  tr1, (x3), x2");
        emit_mx(enc_ls(4'b0010, 1'b0, 5'd2, 5'd4, 2'b10, ACC0), "mlce32 acc0, (x4), x2");
        emit_mx(enc_mma(4'b0001, 3'b011, TR1, 2'b00, TR0, 2'b10, ACC0), "mmacc.w.b   acc0, tr1, tr0");
        emit_mx(enc_mma(4'b0001, 3'b000, TR1, 2'b00, TR0, 2'b10, ACC1), "mmaccu.w.b  acc1, tr1, tr0");
        emit_mx(enc_mma(4'b0001, 3'b001, TR1, 2'b00, TR0, 2'b10, ACC2), "mmaccus.w.b acc2, tr1, tr0");
        emit_mx(enc_mma(4'b0001, 3'b010, TR1, 2'b00, TR0, 2'b10, ACC3), "mmaccsu.w.b acc3, tr1, tr0");
        emit_mx(enc_ls(4'b0010, 1'b1, 5'd2, 5'd9, 2'b10, ACC0),  "msce32 acc0, (x9), x2");
        emit_mx(enc_ls(4'b0000, 1'b1, 5'd2, 5'd10, 2'b00, TR0),  "msae8  tr0, (x10), x2");
        emit_mx(enc_ls(4'b0001, 1'b1, 5'd2, 5'd11, 2'b00, TR1),  "msbe8  tr1, (x11), x2");

        // ===== P3: element-wise so nguyen (22 lenh, chuoi phu thuoc giua acc) =====
        emit_mx(e_ew(4'b0000, 2'b01, -1, ACC1, ACC0, ACC3), "madd.w.mm  acc1, acc0, acc3");
        emit_mx(e_ew(4'b0001, 2'b01, -1, ACC2, ACC1, ACC0), "msub.w.mm  acc2, acc1, acc0");
        emit_mx(e_ew(4'b0010, 2'b01, -1, ACC3, ACC2, ACC1), "mmul.w.mm  acc3, acc2, acc1");
        emit_mx(e_ew(4'b0011, 2'b01, -1, ACC1, ACC3, ACC0), "mmulh.w.mm acc1, acc3, acc0");
        emit_mx(e_ew(4'b0100, 2'b01, -1, ACC2, ACC1, ACC3), "mmax.w.mm  acc2, acc1, acc3");
        emit_mx(e_ew(4'b0101, 2'b01, -1, ACC3, ACC2, ACC0), "mumax.w.mm acc3, acc2, acc0");
        emit_mx(e_ew(4'b0110, 2'b01, -1, ACC1, ACC3, ACC2), "mmin.w.mm  acc1, acc3, acc2");
        emit_mx(e_ew(4'b0111, 2'b01, -1, ACC2, ACC1, ACC0), "mumin.w.mm acc2, acc1, acc0");
        emit_mx(e_ew(4'b1000, 2'b01, -1, ACC3, ACC0, ACC2), "msrl.w.mm  acc3, acc0, acc2");
        emit_mx(e_ew(4'b1001, 2'b01, -1, ACC1, ACC3, ACC0), "msll.w.mm  acc1, acc3, acc0");
        emit_mx(e_ew(4'b1010, 2'b01, -1, ACC2, ACC0, ACC1), "msra.w.mm  acc2, acc0, acc1");
        emit_mx(e_ew(4'b0000, 2'b01, 0, ACC3, ACC2, ACC1), "madd.w.mv.i  acc3, acc2, acc1[0]");
        emit_mx(e_ew(4'b0001, 2'b01, 1, ACC1, ACC3, ACC0), "msub.w.mv.i  acc1, acc3, acc0[1]");
        emit_mx(e_ew(4'b0010, 2'b01, 2, ACC2, ACC1, ACC3), "mmul.w.mv.i  acc2, acc1, acc3[2]");
        emit_mx(e_ew(4'b0011, 2'b01, 3, ACC3, ACC0, ACC2), "mmulh.w.mv.i acc3, acc0, acc2[3]");
        emit_mx(e_ew(4'b0100, 2'b01, 0, ACC1, ACC3, ACC2), "mmax.w.mv.i  acc1, acc3, acc2[0]");
        emit_mx(e_ew(4'b0101, 2'b01, 1, ACC2, ACC1, ACC0), "mumax.w.mv.i acc2, acc1, acc0[1]");
        emit_mx(e_ew(4'b0110, 2'b01, 2, ACC3, ACC2, ACC1), "mmin.w.mv.i  acc3, acc2, acc1[2]");
        emit_mx(e_ew(4'b0111, 2'b01, 3, ACC1, ACC0, ACC3), "mumin.w.mv.i acc1, acc0, acc3[3]");
        emit_mx(e_ew(4'b1000, 2'b01, 0, ACC2, ACC1, ACC0), "msrl.w.mv.i  acc2, acc1, acc0[0]");
        emit_mx(e_ew(4'b1001, 2'b01, 1, ACC3, ACC2, ACC1), "msll.w.mv.i  acc3, acc2, acc1[1]");
        emit_mx(e_ew(4'b1010, 2'b01, 2, ACC1, ACC3, ACC2), "msra.w.mv.i  acc1, acc3, acc2[2]");
        emit_mx(enc_ls(4'b0010, 1'b1, 5'd2, 5'd12, 2'b10, ACC1), "msce32 acc1, (x12), x2");

        // ===== P4: misc + trao doi du lieu voi GPR =====
        emit_mx(enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, ACC1, 3'b000, 2'b00, TR2), "mmov.mm tr2, acc1");
        emit_mx(enc_mmovw_x_m(5'd21, ACC3, 5'd18),  "mmovw.x.m x21, acc3, x18   # x21 = acc3[2][1]");
        emit_mx(enc_mmovw_m_x(TR2, 5'd17, 5'd16),   "mmovw.m.x tr2, x17, x16    # tr2[0][3] = 0x12345678");
        emit_mx(enc_mdupw_m_x(TR3, 5'd15),          "mdupw.m.x tr3, x15         # tr3[*][*] = -7");
        emit_mx(enc_raw(4'b0101, 2'b11, 3'd1, 3'd0, 2'b00, TR2, 3'b000, 2'b00, TR3),  "mrslidedown tr3, tr2, 1");
        emit_mx(enc_raw(4'b0110, 2'b11, 3'd2, 3'd0, 2'b00, ACC1, 3'b000, 2'b00, ACC0), "mrslideup acc0, acc1, 2");
        emit_mx(enc_raw(4'b0111, 2'b11, 3'd1, 3'd0, 2'b10, ACC3, 3'b000, 2'b10, ACC2), "mcslidedown.w acc2, acc3, 1");
        emit_mx(enc_raw(4'b1000, 2'b11, 3'd3, 3'd0, 2'b10, TR2, 3'b000, 2'b10, TR3),   "mcslideup.w tr3, tr2, 3");
        emit_mx(enc_raw(4'b0000, 2'b11, 3'd0, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, ACC3), "mzero acc3");
        nops(3);                                                   // cho x21 (ghi tu mmovw.x.m)
        emit_scalar(e_sw(21, 0, 'h340),            "sw   x21, 0x340(x0)     # luu ket qua mmovw.x.m");
        emit_scalar(e_rtype(7'b0, 22, 21, 17, 3'b000), "add  x22, x21, x17");
        emit_scalar(e_xori(24, 17, -1),            "xori x24, x17, -1       # NOT x17 (imm[10] = 1)");
        nops(3);
        emit_scalar(e_sw(22, 0, 'h344),            "sw   x22, 0x344(x0)");
        emit_mx(enc_ls(4'b0000, 1'b1, 5'd2, 5'd13, 2'b10, TR2), "msae32 tr2, (x13), x2");

        // ===== P5: so thuc FP32 =====
        emit_mx(enc_cfg(4'b0001, 1'b0, 10'd4, 5'd0), "msettileki 4");
        emit_mx(enc_ls(4'b0000, 1'b0, 5'd2, 5'd5, 2'b10, TR0),  "mlae32 tr0, (x5), x2");
        emit_mx(enc_ls(4'b0001, 1'b0, 5'd2, 5'd6, 2'b10, TR1),  "mlbe32 tr1, (x6), x2");
        emit_mx(enc_ls(4'b0010, 1'b0, 5'd2, 5'd7, 2'b10, ACC0), "mlce32 acc0, (x7), x2");
        emit_mx(enc_mma(4'b0000, 3'b000, TR1, 2'b10, TR0, 2'b10, ACC0), "mfmacc.s acc0, tr1, tr0");
        emit_mx(enc_ls(4'b0010, 1'b0, 5'd2, 5'd5, 2'b10, ACC1), "mlce32 acc1, (x5), x2");
        emit_mx(e_ew(4'd0, 2'b10, -1, ACC2, ACC0, ACC1), "mfadd.s.mm acc2, acc0, acc1");
        emit_mx(e_ew(4'd1, 2'b10, -1, ACC3, ACC0, ACC1), "mfsub.s.mm acc3, acc0, acc1");
        emit_mx(e_ew(4'd2, 2'b10, -1, ACC1, ACC2, ACC3), "mfmul.s.mm acc1, acc2, acc3");
        emit_mx(e_ew(4'd3, 2'b10, -1, ACC2, ACC1, ACC0), "mfmax.s.mm acc2, acc1, acc0");
        emit_mx(e_ew(4'd4, 2'b10, -1, ACC3, ACC1, ACC0), "mfmin.s.mm acc3, acc1, acc0");
        emit_mx(enc_ls(4'b0010, 1'b1, 5'd2, 5'd14, 2'b10, ACC0), "msce32 acc0, (x14), x2");
        emit_mx(enc_ls(4'b0001, 1'b1, 5'd2, 5'd20, 2'b10, TR1),  "msbe32 tr1, (x20), x2");

        // ===== P6: cau hinh bang thanh ghi + tile chua day =====
        emit_mx(enc_cfg(4'b0010, 1'b1, 10'd0, 5'd16), "msettilem x16           # M = 3");
        emit_mx(enc_cfg(4'b0011, 1'b1, 10'd0, 5'd19), "msettilen x19           # N = 2");
        emit_mx(enc_cfg(4'b0001, 1'b1, 10'd0, 5'd25), "msettilek x25           # mtilek = 0xFFFFF000 (CSR giu nguyen)");
        emit_mx(enc_mma(4'b0001, 3'b011, TR1, 2'b00, TR0, 2'b10, ACC3), "mmacc.w.b acc3, tr1, tr0 # K > 16 -> illegal, khong ghi acc3");
        emit_mx(e_ew(4'b0000, 2'b01, -1, ACC2, ACC3, ACC0), "madd.w.mm acc2, acc3, acc0 # tile 3x2");
        emit_mx(enc_ls(4'b0010, 1'b1, 5'd2, 5'd8, 2'b10, ACC3), "msce32 acc3, (x8), x2  # 3 hang x 2 word");
        emit_mx(enc_cfg(4'b0000, 1'b0, 10'd0, 5'd0), "mrelease");

        // ===== P7: CPU doc lai ket qua ma tran tu bo nho =====
        emit_scalar(e_lw(23, 0, 'h200),            "lw   x23, 0x200(x0)     # word dau cua C int (lw don le)");
        nops(3);
        emit_scalar(e_lw(26, 0, 'h384),            "lw   x26, 0x384(x0)     # 1 word cua C fp32 (2 lw lien tiep)");
        emit_scalar(e_lw(28, 0, 'h2C0),            "lw   x28, 0x2C0(x0)     # 1 word ket qua element-wise");
        nops(3);
        emit_scalar(e_rtype(7'b0, 27, 23, 26, 3'b000), "add  x27, x23, x26");
        nops(3);
        emit_scalar(e_sw(27, 0, 'h348),            "sw   x27, 0x348(x0)");

        // ===== P8: edge - 2 lenh ma tran GIONG HET NHAU lien tiep =====
        emit_mx(e_ew(4'b0000, 2'b01, -1, ACC1, ACC1, ACC0), "madd.w.mm acc1, acc1, acc0 # lan 1");
        emit_mx(e_ew(4'b0000, 2'b01, -1, ACC1, ACC1, ACC0), "madd.w.mm acc1, acc1, acc0 # lan 2 (giong het)");
        emit_scalar(JAL_SELF, "jal  x0, 0              # vong lap ket thuc");
    endtask

    // ---------------------------------------------------------------------
    // Chay ISS "ly tuong" theo dung thu tu chuong trinh (khong co DUT) -> ket qua
    // cuoi ma phan mem mong doi. Dung de so trang thai cuoi cua DUT.
    // ---------------------------------------------------------------------
    logic [31:0] ideal_x   [0:31];
    logic [31:0] ideal_mem [0:255];
    logic [31:0] ideal_rf  [0:7][0:3][0:3];

    task automatic ideal_run();
        bit we; logic [4:0] rd; logic [31:0] d;
        for (int i = 0; i < nprog; i++) begin
            if (prog[i] == JAL_SELF) ;                       // vong lap cuoi: khong thuc thi
            else if (prog_kind[i] == 2) begin
                iss_matrix(prog[i], we, rd, d);
                if (we) iss_x[rd] = d;
            end else iss_scalar(prog[i], we, rd, d);
        end
        for (int r = 0; r < 32; r++) ideal_x[r] = iss_x[r];
        for (int a = 0; a < 256; a++) ideal_mem[a] = iss_mem[a];
        for (int r = 0; r < 8; r++)
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++) ideal_rf[r][i][j] = iss_rf[r][i][j];
    endtask

    // ---------------------------------------------------------------------
    // Doi chieu lenh commit voi chuong trinh -> tra ve chi so lenh (hoac -1)
    // ---------------------------------------------------------------------
    task automatic align(input logic [31:0] w, output int idx);
        int q;
        idx = -1;
        if (p_next < nprog && prog[p_next] == w) begin
            idx = p_next;                                   // dung thu tu
            p_next++;
        end else if (p_next > 0 && prog[p_next - 1] == w) begin
            idx = p_next - 1;                               // lenh vua xong lai commit lan nua
            if (prog_kind[idx] != 0 || w != JAL_SELF)
                logln($sformatf("[DUP ] PC=0x%03h %-48s : bi THUC THI LAP (lan %0d)",
                                idx * 4, prog_asm[idx], prog_cnt[idx] + 1));
        end else begin
            for (q = p_next + 1; q < nprog && q <= p_next + 8 && idx < 0; q++)
                if (prog[q] == w) idx = q;
            if (idx >= 0) begin
                for (q = p_next; q < idx; q++) begin
                    prog_drop[q] = 1;
                    logln($sformatf("[DROP] PC=0x%03h %-48s : bi BO QUA (khong duoc thuc thi)",
                                    q * 4, prog_asm[q]));
                end
                p_next = idx + 1;
            end else begin
                n_unknown++;
                logln($sformatf("[FAIL] lenh commit 0x%08h khong khop chuong trinh (ky vong PC=0x%03h 0x%08h)",
                                w, p_next * 4, prog[p_next]));
            end
        end
        if (idx >= 0) prog_cnt[idx]++;
        n_commit++;
    endtask

    // ---------------------------------------------------------------------
    // Monitor 1: lenh ma tran commit (matrix_done) -> chay ISS + so trang thai
    // ---------------------------------------------------------------------
    task automatic on_matrix_done();
        int idx, errs, shown;
        logic [31:0] w, act;
        bit we; logic [4:0] rd; logic [31:0] d;
        string res_txt, rn;
        w = dut.u_core.instruction_execute;
        align(w, idx);
        // ISS thuc thi dung lenh ma DUT vua thuc thi
        iss_matrix(w, we, rd, d);
        errs = 0; shown = 0;
        // ghi nguoc GPR (mmovw.x.m): so voi cong matrix_wb cua core
        if (we !== dut.u_core.matrix_wb_we ||
            (we && (rd !== dut.u_core.matrix_wb_rd || d !== dut.u_core.matrix_wb_data))) begin
            errs++;
            logln($sformatf("    [FAIL] ghi GPR: expected we=%0d x%0d=0x%08h actual we=%0d x%0d=0x%08h", we, rd, d,
                            dut.u_core.matrix_wb_we, dut.u_core.matrix_wb_rd, dut.u_core.matrix_wb_data));
        end
        if (we) iss_x[rd] = d;
        // 8 thanh ghi ma tran
        for (int r = 0; r < 8; r++)
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++) begin
                    act = (r < 4) ? dut.u_core.u_matrix.u_regfile.tr_regs[r][i][j]
                                  : dut.u_core.u_matrix.u_regfile.acc_regs[r - 4][i][j];
                    if (act !== iss_rf[r][i][j]) begin
                        errs++;
                        if (r < 4) rn = $sformatf("tr%0d", r); else rn = $sformatf("acc%0d", r - 4);
                        if (shown++ < 12)
                            logln($sformatf("    [FAIL] %s[%0d][%0d]: expected=0x%08h actual=0x%08h",
                                            rn, i, j, iss_rf[r][i][j], act));
                        iss_rf[r][i][j] = act;                  // dong bo lai
                    end
                end
        // CSR tile
        if (dbg_m !== iss_m || dbg_n !== iss_n || dbg_k !== iss_k) begin
            errs++;
            logln($sformatf("    [FAIL] CSR tile: expected M=%0d N=%0d K=%0d actual M=%0d N=%0d K=%0d",
                            iss_m, iss_n, iss_k, dbg_m, dbg_n, dbg_k));
            iss_m = dbg_m; iss_n = dbg_n; iss_k = dbg_k;
        end
        // toan bo bo nho du lieu
        for (int a = 0; a < 256; a++) begin
            act = dut.u_data_memory.u_memory.mem[a];
            if (act !== iss_mem[a]) begin
                errs++;
                if (shown++ < 24)
                    logln($sformatf("    [FAIL] mem[0x%03h]: expected=0x%08h actual=0x%08h", a * 4, iss_mem[a], act));
                iss_mem[a] = act;
            end
        end
        if (idx >= 0) prog_err[idx] += errs;
        else n_unknown += errs;
        if (errs == 0) res_txt = "PASS";
        else           res_txt = $sformatf("FAIL (%0d loi)", errs);
        if (idx >= 0) rn = prog_asm[idx]; else rn = "?";
        logln($sformatf("[MX  ] PC=0x%03h %-48s : %s (t=%0t)", (idx < 0) ? 0 : idx * 4, rn, res_txt, $time));
        // trace (de doi chieu rvme)
        $fdisplay(tracef, "MX PC=%03h insn=%08h %s", (idx < 0) ? 0 : idx * 4, w, rn);
        for (int r = 0; r < 8; r++) begin
            if (r < 4) rn = $sformatf("tr%0d ", r); else rn = $sformatf("acc%0d", r - 4);
            $fwrite(tracef, "  %s =", rn);
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++) $fwrite(tracef, " %08h", iss_rf[r][i][j]);
            $fwrite(tracef, "\n");
        end
    endtask

    always @(posedge clk) begin
        #1;
        if (rst && mx_done) on_matrix_done();
    end

    // ---------------------------------------------------------------------
    // Monitor 2: lenh scalar toi tang WB -> chay ISS + so ghi GPR / bo nho
    // ---------------------------------------------------------------------
    task automatic on_scalar_wb(input logic [31:0] w);
        int idx;
        bit we, act_we; logic [4:0] rd; logic [31:0] d, act;
        int addr;
        align(w, idx);
        if (!(idx >= 0 && w == JAL_SELF && prog_cnt[idx] > 1)) begin
            addr = iss_x[w[19:15]] + {{20{w[31]}}, w[31:25], w[11:7]};    // dia chi sw
            iss_scalar(w, we, rd, d);
            act_we = dut.u_core.reg_write_rf_wb && (dut.u_core.instruction_rf_wb[11:7] != 5'd0);
            if (we !== act_we || (we && (dut.u_core.instruction_rf_wb[11:7] !== rd ||
                                         dut.u_core.rd_wb_data !== d))) begin
                if (idx >= 0) prog_err[idx]++;
                logln($sformatf("[WB  ] PC=0x%03h %-48s : FAIL expected we=%0d x%0d=0x%08h actual we=%0d x%0d=0x%08h",
                                idx * 4, prog_asm[idx], we, rd, d, act_we,
                                dut.u_core.instruction_rf_wb[11:7], dut.u_core.rd_wb_data));
                if (act_we) iss_x[dut.u_core.instruction_rf_wb[11:7]] = dut.u_core.rd_wb_data;   // dong bo
            end else if (w[6:0] == 7'b0100011) begin
                act = dut.u_data_memory.u_memory.mem[(addr >> 2) & 255];
                if (act !== iss_mem[(addr >> 2) & 255]) begin
                    if (idx >= 0) prog_err[idx]++;
                    logln($sformatf("[SW  ] PC=0x%03h %-48s : FAIL mem[0x%03h] expected=0x%08h actual=0x%08h",
                                    idx * 4, prog_asm[idx], addr, iss_mem[(addr >> 2) & 255], act));
                    iss_mem[(addr >> 2) & 255] = act;
                end else
                    logln($sformatf("[SW  ] PC=0x%03h %-48s : PASS mem[0x%03h]=0x%08h", idx * 4, prog_asm[idx], addr, act));
            end else if (we)
                logln($sformatf("[WB  ] PC=0x%03h %-48s : PASS x%0d=0x%08h", idx * 4, prog_asm[idx], rd, d));
        end
    endtask

    always @(negedge clk) begin
        // CPU RV32IF: instruction_wb giu gia tri cu khi tang WB trong -> chi lay khi wb_valid
        if (rst && dut.u_core.wb_valid && dut.u_core.instruction_wb != 32'h0 &&
            dut.u_core.instruction_wb[6:0] != 7'b0101011)
            on_scalar_wb(dut.u_core.instruction_wb);
    end

    // ---------------------------------------------------------------------
    // Chay mo phong
    // ---------------------------------------------------------------------
    int cyc, last_idx;
    int n_pass, n_fail, n_scalar, n_matrix, n_drop, n_dup, gpr_bad, mem_bad, mrf_bad;
    logic [31:0] act;
    string st;

    initial begin
`ifdef FETCH_WORKAROUND
        logf   = $fopen("system_test_workaround.log", "w");
        tracef = $fopen("dut_trace_workaround.txt", "w");
`else
        logf   = $fopen("system_test.log", "w");
        tracef = $fopen("dut_trace.txt", "w");
`endif
        logln("==========================================================================");
        logln(" TESTBENCH HE THONG : rv32if_matrix_microprocessor (CPU RV32IF + core ma tran)");
        logln(" Golden             : mini ISS (matrix_iss.svh), dong bo theo lenh commit");
`ifdef FETCH_WORKAROUND
        logln(" Che do             : FETCH_WORKAROUND (chen NOP quanh chuoi lenh ma tran)");
`else
        logln(" Che do             : mac dinh (chuong trinh tu nhien, khong chen NOP tranh loi)");
`endif
        logln("==========================================================================");

        // 1. Du lieu + chuong trinh
        iss_reset();
        for (int i = 0; i < MAXP; i++) begin
            prog_err[i] = 0; prog_cnt[i] = 0; prog_drop[i] = 0; prog_kind[i] = 0; prog_asm[i] = "";
        end
        build_data();
        build_program();
        ideal_run();                                               // ket qua ly tuong cua chuong trinh
        iss_reset();
        build_data();                                              // nap lai du lieu cho lockstep
        for (int i = 0; i < MAXP; i++)
            dut.u_instruction_memory.u_memory.mem[i] = (i < nprog) ? prog[i] : NOP;
        last_idx = nprog - 1;                                      // jal x0, 0

        n_matrix = 0; n_scalar = 0;
        for (int i = 0; i < nprog; i++) begin
            if (prog_kind[i] == 2) n_matrix++;
            if (prog_kind[i] == 1) n_scalar++;
        end
        logln($sformatf(" Chuong trinh: %0d word = %0d lenh ma tran + %0d lenh scalar + nop/jal", nprog, n_matrix, n_scalar));
        logln("--------------------------------------------------------------------------");
        for (int i = 0; i < nprog; i++)
            logln($sformatf("   0x%03h: %08h  %s", i * 4, prog[i], prog_asm[i]));
        logln("--------------------------------------------------------------------------");

        // 2. Reset roi chay toi khi toi lenh jal cuoi (hoac het gio -> CPU treo)
        rst = 1'b0;
        repeat (5) @(posedge clk);
        #1 rst = 1'b1;
        cyc = 0;
        while (cyc < 40000 && prog_cnt[last_idx] == 0) begin
            @(posedge clk);
            cyc++;
        end
        repeat (20) @(posedge clk);
        #2;
        if (prog_cnt[last_idx] == 0) begin
            logln($sformatf("[FAIL] HET GIO sau %0d chu ky: CPU khong toi duoc lenh cuoi", cyc));
            logln($sformatf("       -> dang ket o EX=0x%08h (matrix_busy=%0d), lenh ky vong tiep theo PC=0x%03h %s",
                            dut.u_core.instruction_execute, mx_busy, p_next * 4, prog_asm[p_next]));
        end

        // 3. Trang thai cuoi cua DUT so voi ket qua ly tuong cua chuong trinh
        logln("");
        logln("--------------------------------------------------------------------------");
        logln(" TRANG THAI CUOI so voi chay ly tuong (GPR, bo nho du lieu, thanh ghi ma tran)");
        logln("--------------------------------------------------------------------------");
        gpr_bad = 0; mem_bad = 0; mrf_bad = 0;
        for (int r = 1; r < 32; r++) begin
            act = dut.u_core.u_decodestage.u_regfile0.register[r];
            if (act !== ideal_x[r]) begin
                gpr_bad++;
                logln($sformatf("[FINAL][FAIL] x%0d: expected=0x%08h actual=0x%08h", r, ideal_x[r], act));
            end
        end
        for (int a = 0; a < 256; a++) begin
            act = dut.u_data_memory.u_memory.mem[a];
            if (act !== ideal_mem[a]) begin
                mem_bad++;
                if (mem_bad <= 16)
                    logln($sformatf("[FINAL][FAIL] mem[0x%03h]: expected=0x%08h actual=0x%08h", a * 4, ideal_mem[a], act));
            end
        end
        for (int r = 0; r < 8; r++)
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++) begin
                    act = (r < 4) ? dut.u_core.u_matrix.u_regfile.tr_regs[r][i][j]
                                  : dut.u_core.u_matrix.u_regfile.acc_regs[r - 4][i][j];
                    if (act !== ideal_rf[r][i][j]) begin
                        mrf_bad++;
                        if (r < 4) st = $sformatf("tr%0d", r); else st = $sformatf("acc%0d", r - 4);
                        if (mrf_bad <= 16)
                            logln($sformatf("[FINAL][FAIL] %s[%0d][%0d]: expected=0x%08h actual=0x%08h",
                                            st, i, j, ideal_rf[r][i][j], act));
                    end
                end
        if (gpr_bad + mem_bad + mrf_bad == 0) logln(" Trang thai cuoi khop hoan toan voi chay ly tuong");

        // 4. Tong ket tung lenh
        n_pass = 0; n_fail = 0; n_drop = 0; n_dup = 0;
        logln("");
        logln("==========================================================================");
        logln(" KET QUA TUNG LENH (khong tinh nop / jal)");
        logln("--------------------------------------------------------------------------");
        for (int i = 0; i < nprog; i++) begin
            if (prog_kind[i] == 0) begin
                if (prog_drop[i] || prog_cnt[i] > 1)
                    logln($sformatf("   0x%03h (nop)   %-48s %s", i * 4, prog_asm[i],
                                    prog_drop[i] ? "bi bo qua" : "bi thuc thi lap"));
            end else begin
                if (prog_drop[i])          begin st = "FAIL - bi bo qua (khong thuc thi)"; n_drop++; end
                else if (prog_cnt[i] == 0) st = "FAIL - khong thuc thi (CPU dung/treo truoc lenh nay)";
                else if (prog_cnt[i] > 1)  begin
                    st = $sformatf("FAIL - bi thuc thi %0d lan", prog_cnt[i]);
                    if (prog_err[i] != 0) st = {st, $sformatf(" + sai du lieu (%0d loi)", prog_err[i])};
                    n_dup++;
                end
                else if (prog_err[i] != 0) st = $sformatf("FAIL - sai du lieu (%0d loi)", prog_err[i]);
                else                       st = "PASS";
                if (st == "PASS") n_pass++; else n_fail++;
                logln($sformatf("   0x%03h %-6s %-48s %s", i * 4, (prog_kind[i] == 2) ? "MATRIX" : "SCALAR",
                                prog_asm[i], st));
            end
        end
        logln("==========================================================================");
        logln(" TONG KET : system_test");
        logln("--------------------------------------------------------------------------");
        logln($sformatf("   So lenh trong chuong trinh (khong tinh nop/jal) : %0d  (ma tran %0d, scalar %0d)",
                        n_pass + n_fail, n_matrix, n_scalar));
        logln($sformatf("   So lenh PASS                                    : %0d", n_pass));
        logln($sformatf("   So lenh FAIL                                    : %0d", n_fail));
        logln($sformatf("     - trong do bi bo qua / bi thuc thi lap        : %0d / %0d", n_drop, n_dup));
        logln($sformatf("   Lenh commit khong khop chuong trinh             : %0d", n_unknown));
        logln($sformatf("   Trang thai cuoi sai (GPR / word bo nho / word mreg) : %0d / %0d / %0d", gpr_bad, mem_bad, mrf_bad));
        logln($sformatf("   So chu ky mo phong                              : %0d", cyc));
        logln($sformatf("   KET QUA                                         : %s",
                        (n_fail == 0 && n_unknown == 0 && gpr_bad + mem_bad + mrf_bad == 0) ? "PASS" : "FAIL"));
        logln("==========================================================================");
        $fclose(logf);
        $fclose(tracef);
        $finish;
    end
endmodule
