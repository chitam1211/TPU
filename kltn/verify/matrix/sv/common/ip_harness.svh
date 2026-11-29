// =============================================================================
// ip_harness.svh
// -----------------------------------------------------------------------------
// Moi truong kiem tra dung chung cho testbench tung lenh o muc IP matrix_core_v2.
// File nay duoc `include BEN TRONG module testbench, cung cap:
//   - Clock 100 MHz, reset, DUT matrix_core_v2 (giao tiep dispatch giong CPU)
//   - Mo hinh bo nho du lieu (giao thuc request/valid giong data_mem_top)
//   - Mo hinh tham chieu (shadow) cua matrix regfile + bo nho -> gia tri mong doi
//   - Task: ghi/doc thanh ghi, cau hinh tile, phat lenh, so sanh, ghi log
//   - Bao cao cuoi: so lenh PASS / FAIL, chi tiet du lieu bi FAIL
//
// Quy uoc dem: moi "case" phat DUNG 1 lenh can kiem tra -> 1 lenh PASS hoac FAIL.
// Lenh phu tro (msettile* de cau hinh) duoc ghi la [setup], khong tinh vao tong.
// =============================================================================

import tb_matrix_pkg::*;

localparam int DMEM_WORDS  = 1024;   // 4 KB bo nho du lieu cho load/store
localparam int TIMEOUT_CYC = 3000;   // so chu ky toi da cho 1 lenh

// ---------------------------------------------------------------------------
// Clock / reset
// ---------------------------------------------------------------------------
logic clk = 1'b0;
logic resetn = 1'b0;
always #5 clk = ~clk;

// ---------------------------------------------------------------------------
// Tin hieu noi DUT
// ---------------------------------------------------------------------------
logic        matrix_valid = 1'b0;
logic [31:0] matrix_insn  = 32'h0;
logic [31:0] matrix_rs1   = 32'h0;
logic [31:0] matrix_rs2   = 32'h0;
logic        matrix_supported, matrix_busy, matrix_done;
logic        matrix_wb_we;
logic [4:0]  matrix_wb_rd;
logic [31:0] matrix_wb_data;
logic        mem_request, mem_we;
logic [31:0] mem_addr, mem_wdata;
logic [3:0]  mem_wstrb;
logic [31:0] mem_rdata  = 32'h0;
logic        mem_rvalid = 1'b0;
logic        host_we = 1'b0;
logic [2:0]  host_id = 3'd0, host_row = 3'd0, host_beat = 3'd0;
logic [31:0] host_wdata = 32'h0;
logic [2:0]  host_rid = 3'd0, host_rrow = 3'd0, host_rbeat = 3'd0;
logic [31:0] host_rdata;
logic [31:0] dbg_mtilem, dbg_mtilen, dbg_mtilek;

matrix_core_v2 dut (
    .clk(clk), .resetn(resetn),
    .matrix_valid(matrix_valid), .matrix_insn(matrix_insn),
    .matrix_rs1(matrix_rs1), .matrix_rs2(matrix_rs2),
    .matrix_supported(matrix_supported), .matrix_busy(matrix_busy),
    .matrix_done(matrix_done), .matrix_wb_we(matrix_wb_we),
    .matrix_wb_rd(matrix_wb_rd), .matrix_wb_data(matrix_wb_data),
    .matrix_mem_request(mem_request), .matrix_mem_we(mem_we),
    .matrix_mem_addr(mem_addr), .matrix_mem_wdata(mem_wdata),
    .matrix_mem_wstrb(mem_wstrb), .matrix_mem_rdata(mem_rdata),
    .matrix_mem_rvalid(mem_rvalid),
    .host_reg_we(host_we), .host_reg_id(host_id), .host_reg_row_idx(host_row),
    .host_reg_beat_idx(host_beat), .host_reg_wdata(host_wdata),
    .host_read_id(host_rid), .host_read_row(host_rrow), .host_read_beat(host_rbeat),
    .host_reg_rdata(host_rdata),
    .debug_mtilem(dbg_mtilem), .debug_mtilen(dbg_mtilen), .debug_mtilek(dbg_mtilek)
);

// ---------------------------------------------------------------------------
// Mo hinh bo nho du lieu: request -> 1 chu ky sau valid (giong data_mem_top)
// Dia chi byte, word-aligned; wstrb chon byte khi ghi.
// ---------------------------------------------------------------------------
logic [31:0] dmem    [0:DMEM_WORDS-1];   // bo nho "that" ma DUT truy cap
logic [31:0] exp_mem [0:DMEM_WORDS-1];   // bo nho mong doi (reference)

always @(posedge clk) begin
    mem_rvalid <= resetn && mem_request;
    if (resetn && mem_request) begin
        if (mem_we) begin
            if (mem_wstrb[0]) dmem[mem_addr[11:2]][7:0]   <= mem_wdata[7:0];
            if (mem_wstrb[1]) dmem[mem_addr[11:2]][15:8]  <= mem_wdata[15:8];
            if (mem_wstrb[2]) dmem[mem_addr[11:2]][23:16] <= mem_wdata[23:16];
            if (mem_wstrb[3]) dmem[mem_addr[11:2]][31:24] <= mem_wdata[31:24];
        end else begin
            mem_rdata <= dmem[mem_addr[11:2]];
        end
    end
end

// ---------------------------------------------------------------------------
// Shadow regfile: exp_rf = gia tri mong doi, care = mat na bit can so sanh
// (bit = 0 -> "agnostic": dac ta cho phep gia tri bat ky, khong so sanh)
// pre_rf = anh chup truoc khi phat lenh (de in toan hang khi FAIL)
// ---------------------------------------------------------------------------
logic [31:0] exp_rf  [0:7][0:3][0:3];
logic [31:0] care_rf [0:7][0:3][0:3];
logic [31:0] pre_rf  [0:7][0:3][0:3];
logic [31:0] exp_mtilem = 0, exp_mtilen = 0, exp_mtilek = 0;
// Chi de ghi trace (doi chieu voi RVME): mat na care cua case + bo nho truoc lenh
logic [31:0] trace_care [0:7][0:3][0:3];
logic [31:0] pre_mem    [0:DMEM_WORDS-1];

// ---------------------------------------------------------------------------
// Ket qua lan phat lenh gan nhat
// ---------------------------------------------------------------------------
bit          ex_supported, ex_done;
bit          ex_wb_we;
logic [4:0]  ex_wb_rd;
logic [31:0] ex_wb_data;
int          ex_cycles;

// ---------------------------------------------------------------------------
// Thong ke + log
// ---------------------------------------------------------------------------
int    logf = 0, tracef = 0;
string tb_instr  = "";
string case_id   = "";
string case_desc = "";
int    case_err  = 0;      // so loi trong case hien tai
int    n_pass = 0, n_fail = 0;
int    n_chk = 0, n_chk_fail = 0;
int    n_setup_err = 0;
string fail_list = "";

// Che do in chi tiet toan hang khi FAIL (TB tu dat truoc khi phat lenh)
localparam int DBG_NONE = 0, DBG_EW_MM = 1, DBG_EW_MV = 2, DBG_MAC = 3, DBG_COPY = 4, DBG_SLIDE = 5;
int         dbg_mode = DBG_NONE;
logic [2:0] dbg_ms1 = 0, dbg_ms2 = 0, dbg_md = 0;
int         dbg_row = 0;          // hang vector (dang .mv.i) / hang nguon
int         dbg_k = 0;            // K cua phep nhan ma tran / (DBG_SLIDE) 1 = dich hang, 0 = dich cot

// Ten thanh ghi de in
function automatic string rname(input logic [2:0] id);
    string s;
    case (id)
        3'd0: s = "tr0";  3'd1: s = "tr1";  3'd2: s = "tr2";  3'd3: s = "tr3";
        3'd4: s = "acc0"; 3'd5: s = "acc1"; 3'd6: s = "acc2"; default: s = "acc3";
    endcase
    return s;
endfunction

// Ghi 1 dong ra ca man hinh va file log
task automatic logln(input string s);
    $display("%s", s);
    if (logf != 0) $fdisplay(logf, "%s", s);
endtask

// ---------------------------------------------------------------------------
// Bat dau / ket thuc testbench
// ---------------------------------------------------------------------------
task automatic tb_begin(input string instr_name, input string log_name);
    tb_instr = instr_name;
    logf   = $fopen(log_name, "w");
    tracef = $fopen("dut_trace.txt", "w");
    logln("==========================================================================");
    logln($sformatf(" TESTBENCH : lenh %s  (DUT = matrix_core_v2)", instr_name));
    logln(" Golden    : reference model trong tb_matrix_pkg.sv (dut_trace.txt de so voi rvme)");
    logln("==========================================================================");
    if (tracef != 0) $fdisplay(tracef, "# DUT trace for %s : moi case = lenh + trang thai thanh ghi sau lenh", instr_name);
endtask

task automatic tb_finish();
    logln("");
    logln("==========================================================================");
    logln($sformatf(" TONG KET : %s", tb_instr));
    logln("--------------------------------------------------------------------------");
    logln($sformatf("   So lenh da chay (instruction under test) : %0d", n_pass + n_fail));
    logln($sformatf("   So lenh PASS                             : %0d", n_pass));
    logln($sformatf("   So lenh FAIL                             : %0d", n_fail));
    logln($sformatf("   So phep so sanh du lieu (pass/tong)      : %0d/%0d", n_chk - n_chk_fail, n_chk));
    if (n_setup_err != 0)
        logln($sformatf("   Loi o lenh setup                         : %0d", n_setup_err));
    if (n_fail != 0)
        logln($sformatf("   Cac case FAIL                            : %s", fail_list));
    logln($sformatf("   KET QUA                                  : %s",
                    (n_fail == 0 && n_setup_err == 0) ? "PASS" : "FAIL"));
    logln("==========================================================================");
    if (logf != 0)   $fclose(logf);
    if (tracef != 0) $fclose(tracef);
    $finish;
endtask

// ---------------------------------------------------------------------------
// Reset DUT + xoa mo hinh tham chieu
// ---------------------------------------------------------------------------
task automatic reset_dut();
    matrix_valid = 1'b0;
    host_we      = 1'b0;
    resetn       = 1'b0;
    for (int i = 0; i < DMEM_WORDS; i++) begin dmem[i] = 32'h0; exp_mem[i] = 32'h0; end
    for (int r = 0; r < 8; r++)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                exp_rf[r][i][j] = 32'h0; care_rf[r][i][j] = 32'hFFFF_FFFF;
            end
    exp_mtilem = 0; exp_mtilen = 0; exp_mtilek = 0;
    repeat (4) @(posedge clk);
    #1 resetn = 1'b1;
    @(posedge clk); #1;
endtask

// ---------------------------------------------------------------------------
// Ghi / doc thanh ghi ma tran qua cong host (khong ton lenh)
// ---------------------------------------------------------------------------
task automatic rf_set(input logic [2:0] id, input int row, input int beat, input logic [31:0] v);
    host_we = 1'b1; host_id = id; host_row = row[2:0]; host_beat = beat[2:0]; host_wdata = v;
    @(posedge clk); #1;
    host_we = 1'b0;
    exp_rf[id][row][beat] = v;
endtask

task automatic rf_get(input logic [2:0] id, input int row, input int beat, output logic [31:0] v);
    host_rid = id; host_rrow = row[2:0]; host_rbeat = beat[2:0];
    #1 v = host_rdata;
endtask

// Nap ca thanh ghi bang du lieu gia ngau nhien tu seed (de phat hien ghi nham)
task automatic rf_fill_rand(input logic [2:0] id, inout logic [31:0] seed);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) begin
            seed = lcg_next(seed);
            rf_set(id, i, j, seed);
        end
endtask

// Nap ca thanh ghi bang 1 hang so
task automatic rf_fill(input logic [2:0] id, input logic [31:0] v);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) rf_set(id, i, j, v);
endtask

// Ghi bo nho du lieu (ca DUT va reference)
task automatic mem_set(input int byte_addr, input logic [31:0] v);
    dmem[byte_addr >> 2] = v;
    exp_mem[byte_addr >> 2] = v;
endtask

// Nap vung bo nho [byte_lo, byte_hi) bang du lieu gia ngau nhien
task automatic mem_fill_rand(input int byte_lo, input int byte_hi, inout logic [31:0] seed);
    for (int a = byte_lo; a < byte_hi; a += 4) begin
        seed = lcg_next(seed);
        mem_set(a, seed);
    end
endtask

// Nap vung bo nho [byte_lo, byte_hi) bang 1 hang so (vd 0xA5A5A5A5 de phat hien ghi tran)
task automatic mem_fill(input int byte_lo, input int byte_hi, input logic [31:0] v);
    for (int a = byte_lo; a < byte_hi; a += 4) mem_set(a, v);
endtask

// ---------------------------------------------------------------------------
// Phat 1 lenh ma tran giong CPU: giu valid cho toi khi matrix_done
// (CPU stall = valid && supported && !done). Neu matrix_supported = 0,
// CPU khong stall -> lenh bi bo qua (ex_supported = 0).
// ---------------------------------------------------------------------------
task automatic mx_issue(input logic [31:0] insn, input logic [31:0] rs1, input logic [31:0] rs2);
    int cyc;
    ex_supported = 0; ex_done = 0; ex_wb_we = 0; ex_wb_rd = 0; ex_wb_data = 0; ex_cycles = 0;
    matrix_insn = insn; matrix_rs1 = rs1; matrix_rs2 = rs2; matrix_valid = 1'b1;
    #1;
    ex_supported = matrix_supported;
    if (!ex_supported) begin
        // CPU khong stall: lenh chi o tang EX 1 chu ky roi di tiep
        @(posedge clk); #1;
        matrix_valid = 1'b0;
        repeat (3) @(posedge clk);
        #1;
    end else begin
    cyc = 0;
    while (cyc < TIMEOUT_CYC && !ex_done) begin
        @(posedge clk); #1;
        cyc++;
        if (matrix_wb_we) begin ex_wb_we = 1; ex_wb_rd = matrix_wb_rd; ex_wb_data = matrix_wb_data; end
        if (matrix_done) ex_done = 1;
    end
    ex_cycles = cyc;
    matrix_valid = 1'b0;
    @(posedge clk); #1;
    end
endtask

// Lenh setup (cau hinh tile...). Loi o day duoc dem rieng.
task automatic setup_issue(input string what, input logic [31:0] insn,
                           input logic [31:0] rs1, input logic [31:0] rs2);
    mx_issue(insn, rs1, rs2);
    if (!ex_supported || !ex_done) begin
        n_setup_err++;
        case_err++;
        logln($sformatf("    [setup] %-28s insn=0x%08h -> LOI (supported=%0d done=%0d)",
                        what, insn, ex_supported, ex_done));
    end
endtask

// Cau hinh mtilem/mtilen/mtilek bang lenh msettile*i (setup, khong tinh diem)
// CSR giu nguyen gia tri; tung lenh su dung tile kiem tra gioi han rieng.
task automatic set_tile(input int m, input int n, input int k);
    if (m < 0 || m > 1023 || n < 0 || n > 1023 || k < 0 || k > 1023)
        $fatal(1, "set_tile: immediate must fit unsigned 10 bits");
    setup_issue($sformatf("msettilemi %0d", m), enc_cfg(4'b0010, 1'b0, m[9:0], 5'd0), 0, 0);
    setup_issue($sformatf("msettileni %0d", n), enc_cfg(4'b0011, 1'b0, n[9:0], 5'd0), 0, 0);
    setup_issue($sformatf("msettileki %0d", k), enc_cfg(4'b0001, 1'b0, k[9:0], 5'd0), 0, 0);
    exp_mtilem = m;
    exp_mtilen = n;
    exp_mtilek = k;
endtask

// ---------------------------------------------------------------------------
// Case: bat dau / ket thuc
// ---------------------------------------------------------------------------
task automatic case_begin(input string id, input string desc);
    case_id = id; case_desc = desc; case_err = 0; dbg_mode = DBG_NONE;
    logln("");
    logln($sformatf("[CASE %s] %s", id, desc));
    // anh chup trang thai truoc lenh
    for (int r = 0; r < 8; r++)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                pre_rf[r][i][j] = exp_rf[r][i][j];
                trace_care[r][i][j] = 32'hFFFF_FFFF;
            end
endtask

// Phat lenh CAN KIEM TRA cua case + ghi trace
task automatic run_insn(input string asm_txt, input logic [31:0] insn,
                        input logic [31:0] rs1, input logic [31:0] rs2);
    for (int r = 0; r < 8; r++)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) pre_rf[r][i][j] = exp_rf[r][i][j];
    for (int w = 0; w < DMEM_WORDS; w++) pre_mem[w] = dmem[w];   // de trace in cac word bi lenh ghi
    logln($sformatf("    lenh: %-34s insn=0x%08h rs1=0x%08h rs2=0x%08h", asm_txt, insn, rs1, rs2));
    mx_issue(insn, rs1, rs2);
    logln($sformatf("    DUT : supported=%0d done=%0d cycles=%0d wb_we=%0d", ex_supported, ex_done,
                    ex_cycles, ex_wb_we));
    if (tracef != 0)
        $fdisplay(tracef, "CASE %s insn=%08h rs1=%08h rs2=%08h supported=%0d wb_we=%0d wb_rd=%0d wb_data=%08h",
                  case_id, insn, rs1, rs2, ex_supported, ex_wb_we, ex_wb_rd, ex_wb_data);
endtask

// Ket thuc case: cap nhat dem PASS/FAIL + ghi trang thai sau lenh vao trace
task automatic case_end();
    logic [31:0] v;
    if (tracef != 0) begin
        for (int r = 0; r < 8; r++)
            for (int i = 0; i < 4; i++) begin
                $fwrite(tracef, "  %-4s[%0d] =", rname(r[2:0]), i);
                for (int j = 0; j < 4; j++) begin rf_get(r[2:0], i, j, v); $fwrite(tracef, " %08h", v); end
                $fwrite(tracef, "\n");
            end
        $fdisplay(tracef, "  mtilem=%0d mtilen=%0d mtilek=%0d", dbg_mtilem, dbg_mtilen, dbg_mtilek);
        // mat na so sanh cua case (chi in thanh ghi co phan tu agnostic): bit 0 = khong so sanh
        for (int r = 0; r < 8; r++) begin
            bit partial;
            partial = 0;
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++) if (trace_care[r][i][j] != 32'hFFFF_FFFF) partial = 1;
            if (partial)
                for (int i = 0; i < 4; i++) begin
                    $fwrite(tracef, "  care %-4s[%0d] =", rname(r[2:0]), i);
                    for (int j = 0; j < 4; j++) $fwrite(tracef, " %08h", trace_care[r][i][j]);
                    $fwrite(tracef, "\n");
                end
        end
        // cac word bo nho bi lenh thay doi
        for (int w = 0; w < DMEM_WORDS; w++)
            if (dmem[w] !== pre_mem[w]) $fdisplay(tracef, "  mem[0x%03h] = %08h", w * 4, dmem[w]);
    end
    if (case_err == 0) begin
        n_pass++;
        logln($sformatf("  => CASE %s : PASS", case_id));
    end else begin
        n_fail++;
        fail_list = {fail_list, (fail_list == "") ? "" : ", ", case_id};
        logln($sformatf("  => CASE %s : FAIL (%0d loi)", case_id, case_err));
    end
endtask

// ---------------------------------------------------------------------------
// Kiem tra
// ---------------------------------------------------------------------------
task automatic err(input string msg);
    case_err++;
    logln({"    [FAIL] ", msg});
endtask

// Kiem tra lenh co duoc chap nhan va hoan thanh hay khong
task automatic expect_accept(input bit exp_supported);
    n_chk++;
    if (exp_supported && (!ex_supported || !ex_done)) begin
        n_chk_fail++;
        err($sformatf("lenh phai duoc chap nhan va hoan thanh: supported=%0d done=%0d (timeout=%0d chu ky)",
                      ex_supported, ex_done, TIMEOUT_CYC));
    end else if (!exp_supported && ex_supported) begin
        n_chk_fail++;
        err("encoding khong hop le nhung DUT van chap nhan (matrix_supported=1)");
    end
endtask

// So sanh 1 gia tri bat ky (CSR, fflags, GPR ...)
task automatic check_val(input string what, input logic [31:0] exp_v, input logic [31:0] act_v);
    n_chk++;
    if (exp_v !== act_v) begin
        n_chk_fail++;
        err($sformatf("%s: expected=0x%08h actual=0x%08h", what, exp_v, act_v));
    end
endtask

// Kiem tra ghi nguoc GPR (mmovw.x.m...)
task automatic check_wb(input bit exp_we, input logic [4:0] exp_rd, input logic [31:0] exp_data);
    n_chk++;
    if (exp_we !== ex_wb_we || (exp_we && (exp_rd !== ex_wb_rd || exp_data !== ex_wb_data))) begin
        n_chk_fail++;
        err($sformatf("GPR writeback: expected we=%0d x%0d=0x%08h | actual we=%0d x%0d=0x%08h",
                      exp_we, exp_rd, exp_data, ex_wb_we, ex_wb_rd, ex_wb_data));
    end
endtask

// Mo ta toan hang cua phan tu [row][beat] (dung khi FAIL)
function automatic string fail_detail(input logic [2:0] reg_id, input int row, input int beat);
    string s;
    s = "";
    case (dbg_mode)
        DBG_EW_MM: s = $sformatf(" | ms2=%s[%0d][%0d]=0x%08h ms1=%s[%0d][%0d]=0x%08h",
                                 rname(dbg_ms2), row, beat, pre_rf[dbg_ms2][row][beat],
                                 rname(dbg_ms1), row, beat, pre_rf[dbg_ms1][row][beat]);
        DBG_EW_MV: s = $sformatf(" | ms2=%s[%0d][%0d]=0x%08h ms1=%s[%0d][%0d]=0x%08h (vector row %0d)",
                                 rname(dbg_ms2), row, beat, pre_rf[dbg_ms2][row][beat],
                                 rname(dbg_ms1), dbg_row, beat, pre_rf[dbg_ms1][dbg_row][beat], dbg_row);
        DBG_MAC: begin
            s = $sformatf(" | C_init=0x%08h A=%s row%0d:", pre_rf[dbg_md][row][beat], rname(dbg_ms1), row);
            for (int j = 0; j < 4; j++) s = {s, $sformatf(" %08h", pre_rf[dbg_ms1][row][j])};
            s = {s, $sformatf(" B=%s row%0d:", rname(dbg_ms2), beat)};
            for (int j = 0; j < 4; j++) s = {s, $sformatf(" %08h", pre_rf[dbg_ms2][beat][j])};
            s = {s, $sformatf(" K=%0d", dbg_k)};
        end
        DBG_COPY: s = $sformatf(" | src=%s (gia tri truoc lenh tai [%0d][%0d]=0x%08h)",
                                rname(dbg_ms1), row, beat, pre_rf[dbg_ms1][row][beat]);
        DBG_SLIDE: begin
            int si, sj;
            si = row  + ((dbg_k != 0) ? dbg_row : 0);
            sj = beat + ((dbg_k != 0) ? 0 : dbg_row);
            if (si >= 0 && si < 4 && sj >= 0 && sj < 4)
                s = $sformatf(" | src=%s[%0d][%0d]=0x%08h", rname(dbg_ms1), si, sj, pre_rf[dbg_ms1][si][sj]);
            else
                s = " | vi tri nguon nam ngoai thanh ghi -> phai bang 0";
        end
        default: s = $sformatf(" | gia tri truoc lenh=0x%08h", pre_rf[reg_id][row][beat]);
    endcase
    return s;
endfunction

// So sanh TOAN BO 8 thanh ghi ma tran voi mo hinh tham chieu
// (vua kiem tra thanh ghi dich, vua phat hien ghi nham sang thanh ghi khac)
task automatic check_all_regs();
    logic [31:0] act;
    int bad;
    string det, msk;
    bad = 0;
    for (int r = 0; r < 8; r++)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                rf_get(r[2:0], i, j, act);
                n_chk++;
                if (((act ^ exp_rf[r][i][j]) & care_rf[r][i][j]) != 0) begin
                    n_chk_fail++;
                    bad++;
                    // mo ta toan hang (thanh ghi dich) hoac gia tri cu (thanh ghi khac bi ghi nham)
                    if (r[2:0] == dbg_md || dbg_mode == DBG_NONE) det = fail_detail(r[2:0], i, j);
                    else det = $sformatf(" | gia tri truoc lenh=0x%08h (khong phai thanh ghi dich)", pre_rf[r][i][j]);
                    if (care_rf[r][i][j] != 32'hFFFF_FFFF) msk = $sformatf(" (mask=0x%08h)", care_rf[r][i][j]);
                    else msk = "";
                    err($sformatf("%s[%0d][%0d]: expected=0x%08h actual=0x%08h%s%s",
                                  rname(r[2:0]), i, j, exp_rf[r][i][j], act, msk, det));
                end
                // dong bo reference theo DUT de loi khong lan sang cac case sau
                exp_rf[r][i][j] = act;
                trace_care[r][i][j] = care_rf[r][i][j];
            end
    if (bad == 0) logln("    regs: 8 thanh ghi x 16 word khop voi reference");
    // khoi phuc mat na so sanh mac dinh cho case sau
    for (int r = 0; r < 8; r++)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) care_rf[r][i][j] = 32'hFFFF_FFFF;
endtask

// So sanh vung bo nho [byte_lo, byte_hi)
task automatic check_mem(input int byte_lo, input int byte_hi);
    int bad;
    bad = 0;
    for (int a = byte_lo; a < byte_hi; a += 4) begin
        n_chk++;
        if (dmem[a >> 2] !== exp_mem[a >> 2]) begin
            n_chk_fail++;
            bad++;
            err($sformatf("mem[0x%03h]: expected=0x%08h actual=0x%08h", a, exp_mem[a >> 2], dmem[a >> 2]));
        end
        exp_mem[a >> 2] = dmem[a >> 2];   // dong bo reference theo DUT (tranh loi lan truyen)
    end
    if (bad == 0) logln($sformatf("    mem : vung 0x%03h..0x%03h khop voi reference", byte_lo, byte_hi - 1));
    if (tracef != 0) begin
        $fwrite(tracef, "  mem[0x%03h..0x%03h] =", byte_lo, byte_hi - 1);
        for (int a = byte_lo; a < byte_hi; a += 4) $fwrite(tracef, " %08h", dmem[a >> 2]);
        $fwrite(tracef, "\n");
    end
endtask

// So sanh TOAN BO bo nho (phat hien ghi tran ra ngoai vung tile), khong ghi trace
task automatic check_mem_all();
    int bad;
    bad = 0;
    for (int w = 0; w < DMEM_WORDS; w++) begin
        n_chk++;
        if (dmem[w] !== exp_mem[w]) begin
            n_chk_fail++;
            bad++;
            err($sformatf("mem[0x%03h]: expected=0x%08h actual=0x%08h", w * 4, exp_mem[w], dmem[w]));
            exp_mem[w] = dmem[w];
        end
    end
    if (bad == 0) logln($sformatf("    mem : toan bo %0d word bo nho khop voi reference", DMEM_WORDS));
endtask

// Kiem tra CSR tile khong doi / dung gia tri mong doi
task automatic check_tile_csr();
    check_val("mtilem", exp_mtilem, dbg_mtilem);
    check_val("mtilen", exp_mtilen, dbg_mtilen);
    check_val("mtilek", exp_mtilek, dbg_mtilek);
endtask

// Watchdog toan cuc
initial begin
    #50_000_000;
    logln("[FATAL] Watchdog: testbench chay qua lau");
    tb_finish();
end
