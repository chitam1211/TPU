`timescale 1ns / 1ps
// =============================================================================
// Testbench top : tb_top
// -----------------------------------------------------------------------------
// DUT      : rv32if_matrix_microprocessor (file top) = core_matrix (CPU RV32IF pipeline
//            5 tang + matrix_core_v2 noi truc tiep) + IMEM 1 KB + DMEM 1 KB.
// Cach chay: moi kich ban la 1 chuong trinh rieng:
//              rst = 0 -> nap IMEM/DMEM (hierarchical) -> rst = 1 -> chay toi khi lenh
//              "jal x0, 0" (dung chuong trinh) toi WB va matrix_busy = 0
//            roi so GPR / FPR / DMEM / thanh ghi ma tran (qua cong host cua top) /
//            CSR tile (cong debug cua top) / so xung matrix_done voi gia tri mong doi
//            tinh trong testbench.
// Kich ban :
//   T01 RV32I ALU (R/I/U-type, chuoi phu thuoc lien tiep)
//   T02 Load/store byte/half/word, co dau/khong dau, offset am
//   T03 Branch (6 loai, taken / not taken), vong lap, jal/jalr
//   T04 RV32F: flw/fsw, add/sub/mul/div/sqrt, 4 lenh FMA, min/max, sgnj*, so sanh,
//       cvt (nhieu che do lam tron), fmv, fclass, fcsr/fflags
//   T05 GEMM int8 4x4x16 bang chuong trinh (mlae8/mlbe8/mlce32/mmacc.w.b/msce32),
//       lw ngay sau msce32, mmovw.x.m -> lenh scalar phu thuoc, msettile dang thanh ghi
//   T06 GEMM FP32 4x4x4 (mfmacc.s), mfadd.s.mm, ket qua dung tiep bang lenh F scalar
//   T07 GEMM int8 K = 64 tach 4 khoi K = 16 trong vong lap (branch quanh lenh ma tran),
//       madd.w.mm, mdupw.m.x, mmovw.m.x
//   T08 Cong host: chuong trinh cho co trong DMEM, host ghi tr0/tr1 qua cong top,
//       chuong trinh nhan ma tran, host doc acc qua cong top
//   T09 Reset giua luc core ma tran dang chay, chay lai tu dau
//   T10 Tile vuot gioi han (M = 5): lenh ma tran la no-op, CPU khong treo; 2 lenh
//       ma tran giong het lien tiep
// Log      : top_test.log (PASS/FAIL tung diem kiem tra + tong ket)
// =============================================================================
module tb_top;
    import tb_matrix_pkg::*;

    // ---------------------------------------------------------------------
    // Clock / reset / DUT
    // ---------------------------------------------------------------------
    logic clk = 1'b0;
    logic rst = 1'b0;                     // tich cuc muc thap
    always #5 clk = ~clk;

    logic        host_we = 1'b0;
    logic [2:0]  host_id = 0, host_row = 0, host_beat = 0;
    logic [31:0] host_wdata = 0;
    logic [2:0]  host_rid = 0, host_rrow = 0, host_rbeat = 0;
    logic [31:0] host_rdata, dbg_m, dbg_n, dbg_k;
    logic        mx_busy, mx_done;

    rv32if_matrix_microprocessor dut (
        .clk(clk), .rst(rst), .instruction(32'h0),
        .matrix_host_reg_we(host_we), .matrix_host_reg_id(host_id),
        .matrix_host_reg_row_idx(host_row), .matrix_host_reg_beat_idx(host_beat),
        .matrix_host_reg_wdata(host_wdata),
        .matrix_host_read_id(host_rid), .matrix_host_read_row(host_rrow),
        .matrix_host_read_beat(host_rbeat), .matrix_host_reg_rdata(host_rdata),
        .matrix_debug_mtilem(dbg_m), .matrix_debug_mtilen(dbg_n), .matrix_debug_mtilek(dbg_k),
        .matrix_busy(mx_busy), .matrix_done(mx_done)
    );

    // Duong dan hierarchical (chi de nap chuong trinh va doc trang thai)
    `define IMEM  dut.u_instruction_memory.u_memory.mem
    `define DMEM  dut.u_data_memory.u_memory.mem
    `define GPR   dut.u_core.u_decodestage.u_regfile0.register
    `define FPR   dut.u_core.u_decodestage.u_fp_regfile0.register

    localparam logic [31:0] JAL_SELF = 32'h0000_006F;   // jal x0, 0 : dung chuong trinh
    localparam int MAXP = 256;
    localparam int MAX_CYC = 200_000;

    // ---------------------------------------------------------------------
    // Log / dem
    // ---------------------------------------------------------------------
    int logf;
    int n_pass = 0, n_fail = 0;
    int t_pass, t_fail;
    string cur_test;
    string failed_tests[$];

    task automatic logln(input string s);
        $display("%s", s);
        $fdisplay(logf, "%s", s);
    endtask

    task automatic check(input string what, input logic [31:0] got, input logic [31:0] exp);
        if (got === exp) begin
            n_pass++; t_pass++;
            $fdisplay(logf, "    [PASS] %-34s = 0x%08h", what, got);
        end else begin
            n_fail++; t_fail++;
            logln($sformatf("    [FAIL] %-34s got=0x%08h exp=0x%08h", what, got, exp));
        end
    endtask

    `include "rv32if_asm.svh"

    // ---------------------------------------------------------------------
    // Bo dung chuong trinh
    // ---------------------------------------------------------------------
    logic [31:0] prog [0:MAXP-1];
    int nprog;
    int n_mx;                                 // so lenh ma tran trong luong thuc thi mong doi

    task automatic prog_clear(); nprog = 0; n_mx = 0; endtask
    task automatic put(input logic [31:0] insn); prog[nprog] = insn; nprog++; endtask
    task automatic putm(input logic [31:0] insn); put(insn); n_mx++; endtask
    // li rd, value (luon 2 lenh: lui + addi)
    task automatic li(input int rd, input logic [31:0] v);
        logic [31:0] hi;
        hi = v + 32'h800;
        put(e_lui(rd, hi[31:12]));
        put(e_addi(rd, rd, int'($signed(v[11:0]))));
    endtask
    function automatic int here(); return nprog; endfunction

    // DMEM ban dau (TB dien truoc khi nap)
    logic [31:0] dinit [0:255];
    task automatic dmem_clear(); for (int i = 0; i < 256; i++) dinit[i] = 32'h0; endtask

    // ---------------------------------------------------------------------
    // Nap + chay
    // ---------------------------------------------------------------------
    int done_cnt;
    int cyc;
    always @(posedge clk) if (rst && mx_done) done_cnt++;

    task automatic load_all();
        for (int i = 0; i < 256; i++) `IMEM[i] = (i < nprog) ? prog[i] : JAL_SELF;
        for (int i = 0; i < 256; i++) `DMEM[i] = dinit[i];
    endtask

    task automatic reset_core(input int cycles);
        @(negedge clk); rst = 1'b0;
        repeat (cycles) @(negedge clk);
    endtask

    // Chay toi khi jal x0,0 toi WB, khong con lenh ma tran dang chay. ok = 0 neu timeout.
    task automatic run_to_halt(output bit ok);
        int seen;
        seen = 0; ok = 0; cyc = 0;
        while (!ok && cyc < MAX_CYC) begin
            @(posedge clk); #1;
            cyc++;
            if (dut.u_core.wb_valid && dut.u_core.instruction_wb == JAL_SELF && !mx_busy) seen++;
            if (seen >= 3) ok = 1;
        end
    endtask

    task automatic start_test(input string name);
        cur_test = name; t_pass = 0; t_fail = 0;
        logln("");
        logln($sformatf("==== %s ====", name));
    endtask

    task automatic run_program(output bit ok);
        reset_core(4);
        load_all();
        done_cnt = 0;
        @(negedge clk); rst = 1'b1;
        run_to_halt(ok);
        logln($sformatf("    chuong trinh %0d lenh, dung sau %0d chu ky, matrix_done = %0d",
                        nprog, cyc, done_cnt));
        check("chuong trinh dung (khong timeout)", ok, 1);
        check("PC dung o lenh jal x0,0 (+0..8 fetch)", (dut.pc_address - nprog * 4) <= 8, 1);
    endtask

    task automatic end_test();
        logln($sformatf("    -> %s : %0d PASS / %0d FAIL", cur_test, t_pass, t_fail));
        if (t_fail != 0) failed_tests.push_back(cur_test);
    endtask

    // Doc 1 word thanh ghi ma tran qua cong host cua top
    task automatic host_read(input logic [2:0] id, input int row, input int beat, output logic [31:0] v);
        @(negedge clk);
        host_rid = id; host_rrow = 3'(row); host_rbeat = 3'(beat);
        #1 v = host_rdata;
    endtask
    task automatic host_write(input logic [2:0] id, input int row, input int beat, input logic [31:0] v);
        @(negedge clk);
        host_id = id; host_row = 3'(row); host_beat = 3'(beat); host_wdata = v; host_we = 1'b1;
        @(negedge clk);
        host_we = 1'b0;
    endtask

    // ---------------------------------------------------------------------
    // Du lieu ma tran chung (int8 A: M x K, B: N x K, C: M x N int32)
    // ---------------------------------------------------------------------
    logic [7:0]  A8 [0:3][0:63];
    logic [7:0]  B8 [0:3][0:63];
    logic [31:0] C0 [0:3][0:3];
    logic [31:0] Cexp [0:3][0:3];
    logic [31:0] seed = 32'h1234_5678;

    function automatic logic [31:0] rnd();
        seed = lcg_next(seed);
        return seed;
    endfunction

    // C = C0 + A * B^T voi K phan tu (s8 x s8 -> int32)
    task automatic gemm_int8_ref(input int K);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                Cexp[i][j] = C0[i][j];
                for (int k = 0; k < K; k++)
                    Cexp[i][j] += $signed({{24{A8[i][k][7]}}, A8[i][k]}) * $signed({{24{B8[j][k][7]}}, B8[j][k]});
            end
    endtask

    // Dat ma tran int8 (rows x K byte) vao dinit tai byte addr base, stride byte
    // which = 0 -> A8, 1 -> B8
    task automatic put_bytes(input int which, input int base, input int stride, input int K);
        int a;
        for (int r = 0; r < 4; r++)
            for (int k = 0; k < K; k++) begin
                a = base + r * stride + k;
                dinit[a >> 2][8 * (a % 4) +: 8] = (which == 0) ? A8[r][k] : B8[r][k];
            end
    endtask

    // =====================================================================
    // T01 RV32I ALU
    // =====================================================================
    task automatic t01_alu();
        logic [31:0] a, b, c, pc_auipc0, pc_auipc1;
        bit ok;
        start_test("T01 RV32I ALU");
        prog_clear(); dmem_clear();
        a = 32'h1234_5678; b = 32'hFFFF_FFAB; c = 32'd5;
        li(1, a);
        put(e_addi(2, 0, -85));                  // x2 = 0xFFFFFFAB
        put(e_addi(3, 0, 5));
        put(e_add (4, 1, 2));
        put(e_sub (5, 1, 2));
        put(e_and (6, 1, 2));
        put(e_or  (7, 1, 2));
        put(e_xor (8, 1, 2));
        put(e_sll (9, 1, 3));
        put(e_srl (10, 2, 3));
        put(e_sra (11, 2, 3));
        put(e_slt (12, 2, 1));
        put(e_sltu(13, 2, 1));
        put(e_addi(14, 1, -1));
        put(e_andi(15, 1, 12'h0F0));
        put(e_ori (16, 2, 12'h123));
        put(e_xori(17, 1, -1));
        put(e_slti(18, 2, -84));
        put(e_sltiu(19, 3, 6));
        put(e_slli(20, 1, 4));
        put(e_srli(21, 2, 28));
        put(e_srai(22, 2, 4));
        put(e_lui (23, 20'hABCDE));
        pc_auipc0 = here() * 4; put(e_auipc(24, 20'h0));
        pc_auipc1 = here() * 4; put(e_auipc(25, 20'h1));
        put(e_add (26, 4, 5));                   // chuoi phu thuoc lien tiep (RAW)
        put(e_add (27, 26, 26));
        put(e_sub (28, 27, 1));
        put(e_add (0, 1, 1));                    // ghi x0 bi bo qua
        put(e_slli(29, 3, 31));                  // 0x80000000
        put(e_srai(30, 29, 31));                 // 0xFFFFFFFF
        put(e_sltu(31, 0, 3));                   // snez
        run_program(ok);
        check("x4  add",  `GPR[4],  a + b);
        check("x5  sub",  `GPR[5],  a - b);
        check("x6  and",  `GPR[6],  a & b);
        check("x7  or",   `GPR[7],  a | b);
        check("x8  xor",  `GPR[8],  a ^ b);
        check("x9  sll",  `GPR[9],  a << 5);
        check("x10 srl",  `GPR[10], b >> 5);
        check("x11 sra",  `GPR[11], $signed(b) >>> 5);
        check("x12 slt",  `GPR[12], 1);
        check("x13 sltu", `GPR[13], 0);
        check("x14 addi", `GPR[14], a - 1);
        check("x15 andi", `GPR[15], a & 32'h0F0);
        check("x16 ori",  `GPR[16], b | 32'h123);
        check("x17 xori", `GPR[17], ~a);
        check("x18 slti", `GPR[18], 1);
        check("x19 sltiu",`GPR[19], 1);
        check("x20 slli", `GPR[20], a << 4);
        check("x21 srli", `GPR[21], b >> 28);
        check("x22 srai", `GPR[22], $signed(b) >>> 4);
        check("x23 lui",  `GPR[23], 32'hABCD_E000);
        check("x24 auipc 0", `GPR[24], pc_auipc0);
        check("x25 auipc 1", `GPR[25], pc_auipc1 + 32'h1000);
        check("x26 RAW add", `GPR[26], (a + b) + (a - b));
        check("x27 RAW add", `GPR[27], 2 * ((a + b) + (a - b)));
        check("x28 RAW sub", `GPR[28], 2 * ((a + b) + (a - b)) - a);
        check("x0 luon = 0", `GPR[0], 0);
        check("x29 slli 31", `GPR[29], 32'h8000_0000);
        check("x30 srai 31", `GPR[30], 32'hFFFF_FFFF);
        check("x31 sltu x0", `GPR[31], 1);
        check("matrix_done = 0", done_cnt, 0);
        end_test();
    endtask

    // =====================================================================
    // T02 Load / store
    // =====================================================================
    task automatic t02_ldst();
        bit ok;
        start_test("T02 Load/store byte/half/word");
        prog_clear(); dmem_clear();
        dinit[32'h300 >> 2] = 32'h8899_AABB;
        li(1, 32'h200);                          // base
        li(2, 32'hCAFE_F00D);
        put(e_sw(2, 1, 0));                      // [0x200] = CAFEF00D
        put(e_addi(3, 0, 12'h0E1));
        put(e_sb(3, 1, 4));                      // byte 0x204
        put(e_addi(3, 0, 12'h0A2));
        put(e_sb(3, 1, 5));
        put(e_addi(3, 0, 12'h073));
        put(e_sb(3, 1, 6));
        put(e_addi(3, 0, -1));
        put(e_sb(3, 1, 7));                      // [0x204] = FF73A2E1
        li(4, 32'h0000_9234);
        put(e_sh(4, 1, 8));
        li(4, 32'h0000_1357);
        put(e_sh(4, 1, 10));                     // [0x208] = 13579234
        put(e_lw (10, 1, 0));
        put(e_lb (11, 1, 5));                    // A2 -> FFFFFFA2
        put(e_lbu(12, 1, 5));                    // 000000A2
        put(e_lh (13, 1, 8));                    // 9234 -> FFFF9234
        put(e_lhu(14, 1, 8));
        put(e_lh (15, 1, 10));                   // 1357
        put(e_lb (16, 1, 7));                    // FF -> FFFFFFFF
        li(5, 32'h310);
        put(e_lw (17, 5, -16));                  // offset am -> [0x300]
        put(e_lbu(18, 5, -13));                  // byte 3 cua 0x300 = 88
        put(e_lw (19, 1, 4));
        put(e_add(20, 19, 10));                  // dung ket qua load ngay (RAW)
        put(e_sw(20, 1, 12));                    // store ngay sau
        put(e_lw (21, 1, 12));                   // load lai dia chi vua store
        run_program(ok);
        check("DMEM[0x200] sw", `DMEM[32'h200 >> 2], 32'hCAFE_F00D);
        check("DMEM[0x204] 4 x sb", `DMEM[32'h204 >> 2], 32'hFF73_A2E1);
        check("DMEM[0x208] 2 x sh", `DMEM[32'h208 >> 2], 32'h1357_9234);
        check("x10 lw",  `GPR[10], 32'hCAFE_F00D);
        check("x11 lb",  `GPR[11], 32'hFFFF_FFA2);
        check("x12 lbu", `GPR[12], 32'h0000_00A2);
        check("x13 lh",  `GPR[13], 32'hFFFF_9234);
        check("x14 lhu", `GPR[14], 32'h0000_9234);
        check("x15 lh+", `GPR[15], 32'h0000_1357);
        check("x16 lb -1", `GPR[16], 32'hFFFF_FFFF);
        check("x17 lw offset am", `GPR[17], 32'h8899_AABB);
        check("x18 lbu offset am", `GPR[18], 32'h0000_0088);
        check("x20 add sau load", `GPR[20], 32'hFF73_A2E1 + 32'hCAFE_F00D);
        check("DMEM[0x20C] store sau RAW", `DMEM[32'h20C >> 2], 32'hFF73_A2E1 + 32'hCAFE_F00D);
        check("x21 load sau store", `GPR[21], 32'hFF73_A2E1 + 32'hCAFE_F00D);
        end_test();
    endtask

    // =====================================================================
    // T03 Branch / jump
    // =====================================================================
    // bXX a, b, +8 ; addi rd, x0, 1  -> rd = 0 neu taken, 1 neu khong
    task automatic br_case(input logic [2:0] f3, input int rd, input int a, input int b);
        put(e_addi(rd, 0, 0));
        put(b_t(8, b, a, f3));
        put(e_addi(rd, 0, 1));
    endtask

    task automatic t03_branch();
        bit ok;
        int loop_top, jal_at, func_at, skip_at, back_at;
        start_test("T03 Branch / jal / jalr / vong lap");
        prog_clear(); dmem_clear();
        put(e_addi(1, 0, -3));                   // x1 = -3
        put(e_addi(2, 0, 7));                    // x2 = 7
        put(e_addi(3, 0, 7));                    // x3 = 7
        br_case(3'b000, 10, 2, 3);               // beq 7,7 taken      -> 0
        br_case(3'b000, 11, 1, 2);               // beq -3,7 not taken -> 1
        br_case(3'b001, 12, 1, 2);               // bne taken          -> 0
        br_case(3'b001, 13, 2, 3);               // bne not taken      -> 1
        br_case(3'b100, 14, 1, 2);               // blt -3<7 taken     -> 0
        br_case(3'b100, 15, 2, 1);               // blt 7<-3 not taken -> 1
        br_case(3'b101, 16, 2, 1);               // bge taken          -> 0
        br_case(3'b101, 17, 1, 2);               // bge not taken      -> 1
        br_case(3'b110, 18, 2, 1);               // bltu 7 < 0xFFFFFFFD taken -> 0
        br_case(3'b110, 19, 1, 2);               // bltu not taken     -> 1
        br_case(3'b111, 20, 1, 2);               // bgeu taken         -> 0
        br_case(3'b111, 21, 2, 1);               // bgeu not taken     -> 1
        // vong lap: x5 = sum 1..10, x6 = so lan lap
        put(e_addi(4, 0, 10));
        put(e_addi(5, 0, 0));
        put(e_addi(6, 0, 0));
        loop_top = here();
        put(e_add (5, 5, 4));
        put(e_addi(6, 6, 1));
        put(e_addi(4, 4, -1));
        put(b_t((loop_top - here()) * 4, 0, 4, 3'b001));   // bne x4, x0, loop
        // jal toi ham, ham tra ve bang jalr
        jal_at = here(); put(32'h0);             // jal x1, func (va lai sau)
        put(e_addi(22, 22, 100));                // chay sau khi ham tra ve
        skip_at = here(); put(32'h0);            // jal x0, end (bo qua ham)
        func_at = here();
        put(e_addi(22, 0, 5));
        put(e_addi(23, 1, 0));                   // x23 = dia chi tra ve
        put(e_jalr(0, 1, 0));                    // ret
        put(e_addi(24, 0, 99));                  // khong duoc chay
        back_at = here();
        prog[jal_at]  = j_t((func_at - jal_at) * 4, 1);
        prog[skip_at] = j_t((back_at - skip_at) * 4, 0);
        // jalr voi offset va bit 0 bi xoa
        li(7, 32'h0);
        put(e_auipc(7, 0));                      // x7 = pc
        put(e_jalr(25, 7, 13));                  // dich = pc + 12 (bit 0 xoa)
        put(e_addi(26, 0, 1));                   // bi bo qua
        put(e_addi(27, 0, 1));                   // dich (pc + 12)
        run_program(ok);
        for (int r = 10; r <= 21; r++)
            check($sformatf("x%0d branch %s", r, (r % 2 == 0) ? "taken" : "not taken"),
                  `GPR[r], (r % 2 == 0) ? 0 : 1);
        check("x5 tong 1..10", `GPR[5], 55);
        check("x6 so lan lap", `GPR[6], 10);
        check("x22 ham + sau ret", `GPR[22], 105);
        check("x23 link jal", `GPR[23], (jal_at + 1) * 4);
        check("x24 sau ret khong chay", `GPR[24], 0);
        check("x25 link jalr", `GPR[25], (back_at + 4) * 4);
        check("x26 bi nhay qua", `GPR[26], 0);
        check("x27 dich jalr", `GPR[27], 1);
        end_test();
    endtask

    // =====================================================================
    // T04 RV32F
    // =====================================================================
    localparam logic [31:0] F1_5 = 32'h3FC0_0000, F2_25 = 32'h4010_0000, FM4 = 32'hC080_0000,
                            F9 = 32'h4110_0000, F2_5 = 32'h4020_0000, F1 = 32'h3F80_0000,
                            F3 = 32'h4040_0000, FINF = 32'h7F80_0000;

    task automatic t04_fp();
        bit ok;
        start_test("T04 RV32F");
        prog_clear(); dmem_clear();
        dinit[64] = F1_5; dinit[65] = F2_25; dinit[66] = FM4; dinit[67] = F9;
        dinit[68] = F2_5; dinit[69] = F1;    dinit[70] = F3;  dinit[71] = FINF;
        li(1, 32'h100);
        for (int i = 0; i < 8; i++) put(e_flw(i + 1, 1, 4 * i));    // f1..f8
        put(e_fop(7'h00, 10, 1, 2, 3'b000));     // fadd  f10 = 1.5 + 2.25
        put(e_fop(7'h04, 11, 1, 2, 3'b000));     // fsub  f11 = 1.5 - 2.25
        put(e_fop(7'h08, 12, 1, 2, 3'b000));     // fmul  f12 = 3.375
        put(e_fop(7'h0C, 13, 4, 1, 3'b000));     // fdiv  f13 = 9 / 1.5
        put(e_fop(7'h2C, 14, 4, 0, 3'b000));     // fsqrt f14 = 3
        put(e_r4(7'h43, 15, 1, 2, 3));           // fmadd  = 1.5*2.25 + (-4)
        put(e_r4(7'h47, 16, 1, 2, 3));           // fmsub  = 1.5*2.25 - (-4)
        put(e_r4(7'h4B, 17, 1, 2, 3));           // fnmsub = -(1.5*2.25) + (-4)
        put(e_r4(7'h4F, 18, 1, 2, 3));           // fnmadd = -(1.5*2.25) - (-4)
        put(e_fop(7'h14, 19, 1, 3, 3'b000));     // fmin
        put(e_fop(7'h14, 20, 1, 3, 3'b001));     // fmax
        put(e_fop(7'h10, 21, 1, 3, 3'b000));     // fsgnj
        put(e_fop(7'h10, 22, 1, 3, 3'b001));     // fsgnjn
        put(e_fop(7'h10, 23, 3, 3, 3'b010));     // fsgnjx (-4 ^ -4) = 4
        put(e_fop(7'h50, 10, 1, 1, 3'b010));     // feq x10 = 1
        put(e_fop(7'h50, 11, 3, 1, 3'b001));     // flt x11 = (-4 < 1.5) = 1
        put(e_fop(7'h50, 12, 2, 1, 3'b000));     // fle x12 = (2.25 <= 1.5) = 0
        put(e_fop(7'h60, 13, 3, 0, 3'b000));     // fcvt.w.s  -4 -> -4
        put(e_fop(7'h60, 14, 5, 0, 3'b000));     // fcvt.w.s  2.5 RNE -> 2
        put(e_fop(7'h60, 15, 5, 0, 3'b011));     // fcvt.w.s  2.5 RUP -> 3
        put(e_fop(7'h60, 16, 12, 0, 3'b001));    // fcvt.w.s  3.375 RTZ -> 3
        put(e_fop(7'h60, 17, 4, 1, 3'b001));     // fcvt.wu.s 9 -> 9
        put(e_addi(5, 0, -7));
        put(e_fop(7'h68, 24, 5, 0, 3'b000));     // fcvt.s.w  -7 -> -7.0
        put(e_addi(6, 0, 10));
        put(e_fop(7'h68, 25, 6, 1, 3'b000));     // fcvt.s.wu 10 -> 10.0
        put(e_fop(7'h70, 18, 1, 0, 3'b000));     // fmv.x.w  x18 = bits(1.5)
        li(7, 32'h4049_0FDB);
        put(e_fop(7'h78, 26, 7, 0, 3'b000));     // fmv.w.x  f26 = pi
        put(e_fop(7'h70, 19, 3, 0, 3'b001));     // fclass(-4)  = bit1
        put(e_fop(7'h70, 20, 8, 0, 3'b001));     // fclass(+inf) = bit7
        put(e_fsw(12, 1, 64));                   // [0x140] = 3.375
        put(e_lw (21, 1, 64));                   // doc lai bang lw
        put(e_csr(3'b001, 0, 12'h003, 0));       // csrrw x0, fcsr, x0  (xoa)
        put(e_fop(7'h0C, 27, 6, 7, 3'b000));     // fdiv f27 = 1 / 3 (inexact)
        put(e_csr(3'b010, 22, 12'h001, 0));      // csrrs x22, fflags
        put(e_addi(8, 0, 2));
        put(e_csr(3'b001, 23, 12'h002, 8));      // csrrw x23, frm, x8 (frm = RDN, x23 = frm cu)
        put(e_csr(3'b010, 24, 12'h003, 0));      // csrrs x24, fcsr
        run_program(ok);
        check("f10 fadd",  `FPR[10], 32'h4070_0000);
        check("f11 fsub",  `FPR[11], 32'hBF40_0000);
        check("f12 fmul",  `FPR[12], 32'h4058_0000);
        check("f13 fdiv",  `FPR[13], 32'h40C0_0000);
        check("f14 fsqrt", `FPR[14], 32'h4040_0000);
        check("f15 fmadd", `FPR[15], 32'hBF20_0000);
        check("f16 fmsub", `FPR[16], 32'h40EC_0000);
        check("f17 fnmsub",`FPR[17], 32'hC0EC_0000);
        check("f18 fnmadd",`FPR[18], 32'h3F20_0000);
        check("f19 fmin",  `FPR[19], FM4);
        check("f20 fmax",  `FPR[20], F1_5);
        check("f21 fsgnj", `FPR[21], 32'hBFC0_0000);
        check("f22 fsgnjn",`FPR[22], F1_5);
        check("f23 fsgnjx",`FPR[23], 32'h4080_0000);
        check("x10 feq",   `GPR[10], 1);
        check("x11 flt",   `GPR[11], 1);
        check("x12 fle",   `GPR[12], 0);
        check("x13 fcvt.w.s -4",       `GPR[13], 32'hFFFF_FFFC);
        check("x14 fcvt.w.s 2.5 RNE",  `GPR[14], 2);
        check("x15 fcvt.w.s 2.5 RUP",  `GPR[15], 3);
        check("x16 fcvt.w.s 3.375 RTZ",`GPR[16], 3);
        check("x17 fcvt.wu.s 9",       `GPR[17], 9);
        check("f24 fcvt.s.w -7",       `FPR[24], 32'hC0E0_0000);
        check("f25 fcvt.s.wu 10",      `FPR[25], 32'h4120_0000);
        check("x18 fmv.x.w",           `GPR[18], F1_5);
        check("f26 fmv.w.x",           `FPR[26], 32'h4049_0FDB);
        check("x19 fclass -4",         `GPR[19], 32'h0000_0002);
        check("x20 fclass +inf",       `GPR[20], 32'h0000_0080);
        check("DMEM[0x140] fsw",       `DMEM[32'h140 >> 2], 32'h4058_0000);
        check("x21 lw sau fsw",        `GPR[21], 32'h4058_0000);
        check("f27 fdiv 1/3",          `FPR[27], 32'h3EAA_AAAB);
        check("x22 fflags = NX",       `GPR[22], 32'h0000_0001);
        check("x23 frm cu",            `GPR[23], 0);
        check("x24 fcsr (frm=2, NX)",  `GPR[24], 32'h0000_0041);
        end_test();
    endtask

    // =====================================================================
    // T05 GEMM int8 4x4x16
    // =====================================================================
    localparam int A_AD = 32'h000, B_AD = 32'h040, C_AD = 32'h080, D_AD = 32'h0C0;

    task automatic gen_int8(input int K);
        for (int r = 0; r < 4; r++)
            for (int k = 0; k < 64; k++) begin
                A8[r][k] = (k < K) ? rnd() >> 24 : 8'h0;
                B8[r][k] = (k < K) ? rnd() >> 24 : 8'h0;
            end
        // vai gia tri bien
        A8[0][0] = 8'h80; B8[0][0] = 8'h80;    // -128 * -128
        A8[1][1] = 8'h7F; B8[1][1] = 8'h80;    //  127 * -128
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) C0[i][j] = rnd() >> 8;
        C0[3][3] = 32'h7FFF_FFF0;               // tran so nguyen (wrap 32 bit)
    endtask

    task automatic build_gemm16();
        li(10, A_AD); li(11, B_AD); li(12, C_AD); li(13, D_AD);
        put(e_addi(14, 0, 16));                  // stride 16 byte
        put(e_addi(15, 0, 4));
        putm(enc_cfg(4'b0010, 1'b1, 10'd0, 5'd15));   // msettilem x15 (dang thanh ghi)
        putm(m_setn(4));
        putm(m_setk(16));
        putm(m_ld(4'b0000, 2'b00, TR0, 10, 14));   // mlae8  tr0, (x10), x14
        putm(m_ld(4'b0001, 2'b00, TR1, 11, 14));   // mlbe8  tr1, (x11), x14
        putm(m_ld(4'b0010, 2'b10, ACC0, 12, 14));  // mlce32 acc0, (x12), x14
        putm(m_mmacc(ACC0, TR1, TR0));             // mmacc.w.b acc0, tr1, tr0
        putm(m_st(4'b0010, 2'b10, ACC0, 13, 14));  // msce32 acc0, (x13), x14
    endtask

    task automatic check_d_region(input string tag);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                check($sformatf("%s D[%0d][%0d] (DMEM)", tag, i, j), `DMEM[(D_AD >> 2) + i * 4 + j], Cexp[i][j]);
    endtask

    task automatic t05_gemm_int8();
        bit ok;
        logic [31:0] v;
        start_test("T05 GEMM int8 4x4x16 bang chuong trinh");
        prog_clear(); dmem_clear();
        gen_int8(16);
        put_bytes(0, A_AD, 16, 16);
        put_bytes(1, B_AD, 16, 16);
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) dinit[(C_AD >> 2) + i * 4 + j] = C0[i][j];
        gemm_int8_ref(16);
        build_gemm16();
        put(e_lw(20, 13, 4 * 5));                  // lw ngay sau msce32 -> D[1][1]
        put(e_addi(21, 0, 6));
        putm(enc_mmovw_x_m(5'd22, ACC0, 5'd21));   // mmovw.x.m x22, acc0, x21 -> [1][2]
        put(e_add(23, 22, 20));                    // phu thuoc truc tiep vao x22
        put(e_sw(23, 0, 32'h200));
        run_program(ok);
        check_d_region("T05");
        check("x20 lw sau msce32", `GPR[20], Cexp[1][1]);
        check("x22 mmovw.x.m acc0[1][2]", `GPR[22], Cexp[1][2]);
        check("x23 add phu thuoc mmovw", `GPR[23], Cexp[1][2] + Cexp[1][1]);
        check("DMEM[0x200]", `DMEM[32'h200 >> 2], Cexp[1][2] + Cexp[1][1]);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                host_read(ACC0, i, j, v);
                check($sformatf("acc0[%0d][%0d] (cong host)", i, j), v, Cexp[i][j]);
            end
        check("debug mtilem", dbg_m, 4);
        check("debug mtilen", dbg_n, 4);
        check("debug mtilek", dbg_k, 16);
        check("so xung matrix_done", done_cnt, n_mx);
        check("matrix_busy = 0", mx_busy, 0);
        end_test();
    endtask

    // =====================================================================
    // T06 GEMM FP32 4x4x4 + mfadd.s.mm + FP scalar
    // =====================================================================
    task automatic t06_gemm_fp();
        bit ok;
        int af [0:3][0:3], bf [0:3][0:3], cs [0:3][0:3];
        logic [31:0] v;
        start_test("T06 GEMM FP32 4x4x4 (mfmacc.s) + mfadd.s.mm + lenh F");
        prog_clear(); dmem_clear();
        for (int i = 0; i < 4; i++)
            for (int k = 0; k < 4; k++) begin
                af[i][k] = i * 4 + k - 7;          // -7..8 (dong -1 va 0 cho tong am khac 0)
                bf[i][k] = i + k + 1;              //  1..7
                dinit[(A_AD >> 2) + i * 4 + k] = fp_from_int(af[i][k]);
                dinit[(B_AD >> 2) + i * 4 + k] = fp_from_int(bf[i][k]);
            end
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                cs[i][j] = 0;
                for (int k = 0; k < 4; k++) cs[i][j] += af[i][k] * bf[j][k];
            end
        li(10, A_AD); li(11, B_AD); li(13, D_AD);
        put(e_addi(14, 0, 16));
        putm(m_setm(4)); putm(m_setn(4)); putm(m_setk(4));
        putm(m_ld(4'b0000, 2'b10, TR2, 10, 14));   // mlae32 tr2
        putm(m_ld(4'b0001, 2'b10, TR3, 11, 14));   // mlbe32 tr3
        putm(m_zero(ACC1));                         // mzero acc1
        putm(m_mfmacc(ACC1, TR3, TR2));             // mfmacc.s acc1, tr3, tr2
        putm(enc_ew(4'b0000, 2'b10, 3'd7, ACC1, ACC1, ACC2));   // mfadd.s.mm acc2, acc1, acc1
        putm(m_st(4'b0010, 2'b10, ACC1, 13, 14));  // msce32 acc1 -> D
        li(15, 32'h180);
        putm(m_st(4'b0010, 2'b10, ACC2, 15, 14));  // msce32 acc2 -> 0x180
        put(e_flw(1, 13, 0));                      // f1 = C[0][0]
        put(e_flw(2, 13, 4 * 15));                 // f2 = C[3][3]
        put(e_fop(7'h00, 3, 1, 2, 3'b000));        // f3 = f1 + f2
        put(e_fsw(3, 0, 32'h200));
        put(e_fop(7'h60, 16, 3, 0, 3'b001));       // x16 = (int) f3
        run_program(ok);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                check($sformatf("C[%0d][%0d] mfmacc (DMEM)", i, j), `DMEM[(D_AD >> 2) + i * 4 + j], fp_from_int(cs[i][j]));
                check($sformatf("2C[%0d][%0d] mfadd (DMEM)", i, j), `DMEM[(32'h180 >> 2) + i * 4 + j], fp_from_int(2 * cs[i][j]));
            end
        host_read(ACC1, 2, 3, v);
        check("acc1[2][3] (cong host)", v, fp_from_int(cs[2][3]));
        check("f3 = C00 + C33 (fadd)", `FPR[3], fp_from_int(cs[0][0] + cs[3][3]));
        check("DMEM[0x200] fsw", `DMEM[32'h200 >> 2], fp_from_int(cs[0][0] + cs[3][3]));
        check("x16 fcvt.w.s", `GPR[16], cs[0][0] + cs[3][3]);
        check("debug mtilek", dbg_k, 4);
        check("so xung matrix_done", done_cnt, n_mx);
        end_test();
    endtask

    // =====================================================================
    // T07 GEMM K = 64 tach khoi trong vong lap + EW + mdupw / mmovw.m.x
    // =====================================================================
    task automatic t07_tiled();
        bit ok;
        int loop_top;
        logic [31:0] v;
        start_test("T07 GEMM int8 K=64 (4 khoi K=16 trong vong lap) + madd/mdupw/mmovw.m.x");
        prog_clear(); dmem_clear();
        gen_int8(64);
        // A, B: 4 hang x 64 byte, stride 64
        put_bytes(0, 32'h000, 64, 64);
        put_bytes(1, 32'h100, 64, 64);
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) C0[i][j] = 0;
        gemm_int8_ref(64);
        li(10, 32'h000); li(11, 32'h100); li(13, 32'h200);
        put(e_addi(14, 0, 64));                    // stride A/B
        put(e_addi(16, 0, 16));                    // stride C
        put(e_addi(9, 0, 4));                      // so khoi
        putm(m_setm(4)); putm(m_setn(4)); putm(m_setk(16));
        putm(m_zero(ACC0));
        loop_top = here();
        put(e_add(0, 0, 0));                       // nop thong thuong
        put(m_ld(4'b0000, 2'b00, TR0, 10, 14));
        put(m_ld(4'b0001, 2'b00, TR1, 11, 14));
        put(m_mmacc(ACC0, TR1, TR0));
        put(e_addi(10, 10, 16));
        put(e_addi(11, 11, 16));
        put(e_addi(9, 9, -1));
        put(b_t((loop_top - here()) * 4, 0, 9, 3'b001));   // bne x9, x0, loop
        n_mx += 4 * 3;
        putm(m_st(4'b0010, 2'b10, ACC0, 13, 16));    // msce32 acc0 -> 0x200
        putm(enc_ew(4'b0000, 2'b01, 3'd7, ACC0, ACC0, ACC1)); // madd.w.mm acc1 = acc0 + acc0
        li(17, 32'h300);
        putm(m_st(4'b0010, 2'b10, ACC1, 17, 16));    // msce32 acc1 -> 0x300
        li(18, 32'hDEAD_BEEF);
        putm(enc_mdupw_m_x(ACC2, 5'd18));            // mdupw.m.x acc2, x18
        put(e_addi(19, 0, 9));
        put(e_addi(20, 0, 77));
        putm(enc_mmovw_m_x(ACC2, 5'd20, 5'd19));     // acc2[2][1] = 77
        run_program(ok);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                check($sformatf("C[%0d][%0d] K=64 (DMEM)", i, j), `DMEM[(32'h200 >> 2) + i * 4 + j], Cexp[i][j]);
                check($sformatf("2C[%0d][%0d] madd (DMEM)", i, j), `DMEM[(32'h300 >> 2) + i * 4 + j], 2 * Cexp[i][j]);
            end
        host_read(ACC2, 2, 1, v); check("acc2[2][1] mmovw.m.x", v, 77);
        host_read(ACC2, 3, 3, v); check("acc2[3][3] mdupw.m.x", v, 32'hDEAD_BEEF);
        host_read(ACC2, 0, 0, v); check("acc2[0][0] mdupw.m.x", v, 32'hDEAD_BEEF);
        check("x9 vong lap ket thuc", `GPR[9], 0);
        check("x10 con tro A", `GPR[10], 64);
        check("so xung matrix_done", done_cnt, n_mx);
        end_test();
    endtask

    // =====================================================================
    // T08 Cong host cua top
    // =====================================================================
    task automatic t08_host();
        bit ok;
        int wait_top;
        logic [31:0] v;
        start_test("T08 Cong host: ghi tr0/tr1, chay, doc acc3");
        prog_clear(); dmem_clear();
        gen_int8(16);
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) C0[i][j] = 0;
        gemm_int8_ref(16);
        // cho co DMEM[0x3F0] != 0 (host bao da ghi xong thanh ghi ma tran)
        wait_top = here();
        put(e_lw(1, 0, 32'h3F0));
        put(b_t((wait_top - here()) * 4, 0, 1, 3'b000));  // beq x1, x0, wait
        put(e_addi(14, 0, 16));
        li(13, D_AD);
        putm(m_setm(4)); putm(m_setn(4)); putm(m_setk(16));
        putm(m_zero(ACC3));
        putm(m_mmacc(ACC3, TR1, TR0));
        putm(m_st(4'b0010, 2'b10, ACC3, 13, 14));
        reset_core(4);
        load_all();
        done_cnt = 0;
        @(negedge clk); rst = 1'b1;
        repeat (50) @(negedge clk);
        check("CPU dang cho co (PC trong vong cho)", dut.pc_address <= 4 * (wait_top + 3), 1);
        // host ghi tr0 = A, tr1 = B (4 hang x 4 word)
        for (int r = 0; r < 4; r++)
            for (int w = 0; w < 4; w++) begin
                host_write(TR0, r, w, {A8[r][4*w+3], A8[r][4*w+2], A8[r][4*w+1], A8[r][4*w]});
                host_write(TR1, r, w, {B8[r][4*w+3], B8[r][4*w+2], B8[r][4*w+1], B8[r][4*w]});
            end
        host_read(TR0, 3, 2, v);
        check("doc lai tr0[3][2] qua host", v, {A8[3][11], A8[3][10], A8[3][9], A8[3][8]});
        // host ghi ngoai pham vi: bi bo qua, doc tra 0
        host_write(3'd7, 5, 0, 32'h1111_1111);
        host_read(3'd7, 5, 0, v);
        check("host doc ngoai pham vi = 0", v, 0);
        `DMEM[32'h3F0 >> 2] = 32'h1;               // bao chuong trinh chay tiep
        run_to_halt(ok);
        check("chuong trinh dung", ok, 1);
        check_d_region("T08");
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                host_read(ACC3, i, j, v);
                check($sformatf("acc3[%0d][%0d] (cong host)", i, j), v, Cexp[i][j]);
            end
        check("so xung matrix_done", done_cnt, n_mx);
        end_test();
    endtask

    // =====================================================================
    // T09 Reset giua luc core ma tran dang chay
    // =====================================================================
    task automatic t09_reset();
        bit ok;
        int guard;
        start_test("T09 Reset trong luc core ma tran dang ban");
        prog_clear(); dmem_clear();
        gen_int8(16);
        put_bytes(0, A_AD, 16, 16);
        put_bytes(1, B_AD, 16, 16);
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) dinit[(C_AD >> 2) + i * 4 + j] = C0[i][j];
        gemm_int8_ref(16);
        build_gemm16();
        reset_core(4);
        load_all();
        @(negedge clk); rst = 1'b1;
        // cho toi khi mmacc dang chay
        guard = 0;
        while (!(mx_busy && dut.u_core.instruction_execute[27:26] == 2'b10 &&
                 dut.u_core.instruction_execute[6:0] == 7'b0101011) && guard < 5000) begin
            @(negedge clk); guard++;
        end
        check("da bat duoc mmacc dang chay", guard < 5000, 1);
        repeat (2) @(negedge clk);
        rst = 1'b0;
        repeat (3) @(negedge clk);
        check("trong reset: matrix_busy = 0", mx_busy, 0);
        check("trong reset: mtilem = 0", dbg_m, 0);
        check("trong reset: x10 = 0", `GPR[10], 0);
        check("trong reset: PC = 0", dut.pc_address, 0);
        // xoa vung ket qua de chac chan lan chay 2 ghi lai
        for (int i = 0; i < 16; i++) `DMEM[(D_AD >> 2) + i] = 32'h0;
        done_cnt = 0;
        @(negedge clk); rst = 1'b1;
        run_to_halt(ok);
        check("chay lai: chuong trinh dung", ok, 1);
        check_d_region("T09");
        check("chay lai: so xung matrix_done", done_cnt, n_mx);
        end_test();
    endtask

    // =====================================================================
    // T10 Tile vuot gioi han + 2 lenh ma tran giong het lien tiep
    // =====================================================================
    task automatic t10_edge();
        bit ok;
        start_test("T10 Tile vuot gioi han (M=5) + 2 mmacc giong het lien tiep");
        prog_clear(); dmem_clear();
        gen_int8(16);
        put_bytes(0, A_AD, 16, 16);
        put_bytes(1, B_AD, 16, 16);
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) C0[i][j] = 0;
        li(10, A_AD); li(11, B_AD); li(13, D_AD); li(15, 32'h180);
        put(e_addi(14, 0, 16));
        putm(m_setm(4)); putm(m_setn(4)); putm(m_setk(16));
        putm(m_ld(4'b0000, 2'b00, TR0, 10, 14));
        putm(m_ld(4'b0001, 2'b00, TR1, 11, 14));
        putm(m_zero(ACC0));
        putm(m_mmacc(ACC0, TR1, TR0));
        putm(m_mmacc(ACC0, TR1, TR0));              // giong het -> acc0 = 2 * A.B^T
        putm(m_st(4'b0010, 2'b10, ACC0, 13, 14));
        putm(m_setm(5));                            // vuot gioi han
        putm(m_mmacc(ACC0, TR1, TR0));              // illegal -> khong ghi
        putm(m_st(4'b0010, 2'b10, ACC0, 15, 14));  // illegal -> khong ghi bo nho
        putm(m_setm(4));
        put(e_addi(20, 0, 123));                    // CPU van chay tiep
        run_program(ok);
        gemm_int8_ref(16);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                check($sformatf("2x mmacc C[%0d][%0d]", i, j), `DMEM[(D_AD >> 2) + i * 4 + j], 2 * Cexp[i][j]);
                check($sformatf("msce32 illegal khong ghi [%0d][%0d]", i, j), `DMEM[(32'h180 >> 2) + i * 4 + j], 0);
            end
        check("x20 lenh sau lenh illegal", `GPR[20], 123);
        check("debug mtilem cuoi", dbg_m, 4);
        end_test();
    endtask

    // =====================================================================
    initial begin
        logf = $fopen("top_test.log", "w");
        logln("==========================================================================");
        logln(" tb_top : rv32if_matrix_microprocessor (CPU RV32IF + matrix, noi truc tiep)");
        logln("==========================================================================");
        t01_alu();
        t02_ldst();
        t03_branch();
        t04_fp();
        t05_gemm_int8();
        t06_gemm_fp();
        t07_tiled();
        t08_host();
        t09_reset();
        t10_edge();
        logln("");
        logln("==========================================================================");
        logln($sformatf("So lenh PASS  : %0d   (so diem kiem tra)", n_pass));
        logln($sformatf("So lenh FAIL  : %0d", n_fail));
        foreach (failed_tests[i]) logln($sformatf("  kich ban FAIL: %s", failed_tests[i]));
        logln($sformatf("KET QUA       : %s", (n_fail == 0) ? "PASS" : "FAIL"));
        logln("==========================================================================");
        $fclose(logf);
        $finish;
    end

    initial begin
        #100_000_000;
        logln("[FATAL] watchdog");
        logln("KET QUA       : FAIL");
        $fclose(logf);
        $finish;
    end
endmodule
