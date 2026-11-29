// Testbench of the real SoC block design in Vivado (xsim): fpga/soc_xif/tcl/sim_soc_xif.tcl builds
// system_sim = the block design of build_soc_xif.tcl with the Zynq PS replaced by an external AXI4
// slave port S_AXI (the PS master M_AXI_HPM0_FPD), clock clk (pl_clk0) and reset resetn (pl_resetn0).
// Everything behind it is the Xilinx IP and RTL of the board design: SmartConnect, 2 AXI BRAM
// Controllers, 2 true dual-port Block Memory Generators, proc_sys_reset, rv32if_xif_soc.
//
// This testbench is the PS: it loads every case through the AXI BRAM Controllers (INCR bursts of
// 256 beats), checks the load by reading it back, runs it as fpga/soc_xif/sw/soc_host.py does
// (CTRL = 0, IRQ_EN, MAX_CYCLES, CTRL = 1, poll IRQ_STATUS or wait for the irq pin, W1C) and writes
// the same snapshot as tb_soc_image.sv (registers, matrix registers, DMEM read through AXI), which
// tb/soc_xif/bd_cases.py compares with the iverilog reference.
//   +cases=<list>   case list of bd_cases.py prepare (absolute path; case folders relative to it)
//   +tag=<t>        snapshot file name snap_<t>.txt (default behav)
//   +sparse         load / read back only up to the last non-zero word (netlist simulation: the BRAMs
//                   start at 0 and every word written before is cleared again)
//   +sim_cap=<n>    stop after n clock cycles in total (default 200000000)
// Log: CHECK FAIL lines, CASE lines, BD_TB_DONE ... fail=<n>.
`timescale 1ns / 1ps
module tb_soc_xif_bd;
    localparam logic [31:0] REGS = 32'hA000_0000, IMEM = 32'hA001_0000, DMEM = 32'hA002_0000,
                            UNMAPPED = 32'hA003_0000;
    localparam int IMEM_WORDS = 4096, DMEM_WORDS = 16384, BURST = 256, HS_CAP = 100000;
    localparam logic [11:0] CTRL = 12'h000, STATUS = 12'h004, CYCLES = 12'h008, MSEL = 12'h020,
                            MDATA = 12'h024, ID = 12'h028, IRQ_EN = 12'h02C, IRQ_STATUS = 12'h030,
                            MAXC = 12'h038, CONFIG = 12'h03C;
    localparam logic [31:0] ID_VALUE = 32'h4B4C544E, CONFIG_VALUE = 32'h0110_0E02;

    logic clk = 0, resetn = 0;
    always #5 clk = ~clk;                    // pl_clk0 100 MHz

    // AXI4 master (32-bit address and data, no ID, as M_AXI_HPM0_FPD seen by the SmartConnect)
    logic [31:0] awaddr = 0, araddr = 0, wdata = 0;
    logic [7:0]  awlen = 0, arlen = 0;
    logic [2:0]  awsize = 3'd2, arsize = 3'd2, awprot = 0, arprot = 0;
    logic [1:0]  awburst = 2'b01, arburst = 2'b01;
    logic [3:0]  awcache = 4'b0011, arcache = 4'b0011, wstrb = 0;
    logic        awlock = 0, arlock = 0;
    logic        awvalid = 0, wvalid = 0, wlast = 0, bready = 0, arvalid = 0, rready = 0;
    wire         awready, wready, bvalid, arready, rvalid, rlast, irq;
    wire  [1:0]  bresp, rresp;
    wire  [31:0] rdata;

    system_sim_wrapper dut (
        .clk(clk), .resetn(resetn), .irq(irq),
        .S_AXI_awaddr(awaddr), .S_AXI_awlen(awlen), .S_AXI_awsize(awsize), .S_AXI_awburst(awburst),
        .S_AXI_awlock(awlock), .S_AXI_awcache(awcache), .S_AXI_awprot(awprot), .S_AXI_awqos(4'b0),
        .S_AXI_awvalid(awvalid), .S_AXI_awready(awready),
        .S_AXI_wdata(wdata), .S_AXI_wstrb(wstrb), .S_AXI_wlast(wlast), .S_AXI_wvalid(wvalid),
        .S_AXI_wready(wready),
        .S_AXI_bresp(bresp), .S_AXI_bvalid(bvalid), .S_AXI_bready(bready),
        .S_AXI_araddr(araddr), .S_AXI_arlen(arlen), .S_AXI_arsize(arsize), .S_AXI_arburst(arburst),
        .S_AXI_arlock(arlock), .S_AXI_arcache(arcache), .S_AXI_arprot(arprot), .S_AXI_arqos(4'b0),
        .S_AXI_arvalid(arvalid), .S_AXI_arready(arready),
        .S_AXI_rdata(rdata), .S_AXI_rresp(rresp), .S_AXI_rlast(rlast), .S_AXI_rvalid(rvalid),
        .S_AXI_rready(rready)
    );

    // ------------------------------------------------------------------ bookkeeping
    longint cycle = 0;
    longint sim_cap = 200_000_000;
    int     checks = 0, fails = 0, ncases = 0;
    string  tag = "behav", cur_case = "init";
    always @(posedge clk) begin
        cycle <= cycle + 1;
        if (cycle == sim_cap) begin
            $display("CHECK FAIL [%s] simulation cap of %0d cycles reached", cur_case, sim_cap);
            $display("BD_TB_DONE tag=%s cases=%0d checks=%0d fail=%0d (cap)", tag, ncases, checks, fails + 1);
            $finish;
        end
    end

    task automatic chk(input bit ok, input string what);
        checks++;
        if (!ok) begin
            fails++;
            $display("CHECK FAIL [%s] %s (cycle %0d)", cur_case, what, cycle);
        end
    endtask

    task automatic hang(input string what);
        $display("CHECK FAIL [%s] AXI hang: %s, no handshake in %0d cycles (cycle %0d)", cur_case, what, HS_CAP, cycle);
        $display("BD_TB_DONE tag=%s cases=%0d checks=%0d fail=%0d (hang)", tag, ncases, checks, fails + 1);
        $finish;
    endtask

    // Wait for the next clock edge at which cond held (sampled just before the edge).
    `define WAIT_HS(cond, what) begin int w_ = 0; do begin @(posedge clk); if (++w_ > HS_CAP) hang(what); end while (!(cond)); end

    // ------------------------------------------------------------------ AXI4 bursts
    logic [31:0] wbuf [0:BURST-1];
    logic [31:0] rbuf [0:BURST-1];

    // n beats from wbuf, INCR, 4 bytes per beat. AW and W are driven together (a slave may wait
    // for both before it accepts either).
    task automatic wr_burst(input logic [31:0] a, input int n, input logic [3:0] strb, output logic [1:0] resp);
        @(posedge clk);
        awaddr <= a; awlen <= n - 1; awvalid <= 1;
        fork
            begin `WAIT_HS(awready, $sformatf("AW 0x%08x", a)) awvalid <= 0; end
            begin
                for (int i = 0; i < n; i++) begin
                    wdata <= wbuf[i]; wstrb <= strb; wlast <= (i == n - 1); wvalid <= 1;
                    `WAIT_HS(wready, $sformatf("W 0x%08x beat %0d", a, i))
                end
                wvalid <= 0; wlast <= 0;
            end
        join
        bready <= 1;
        `WAIT_HS(bvalid, $sformatf("B 0x%08x", a))
        resp = bresp;
        bready <= 0;
    endtask

    task automatic rd_burst(input logic [31:0] a, input int n, output logic [1:0] resp);
        logic [1:0] r = 2'b00;
        @(posedge clk);
        araddr <= a; arlen <= n - 1; arvalid <= 1;
        `WAIT_HS(arready, $sformatf("AR 0x%08x", a))
        arvalid <= 0; rready <= 1;
        for (int i = 0; i < n; i++) begin
            `WAIT_HS(rvalid, $sformatf("R 0x%08x beat %0d", a, i))
            rbuf[i] = rdata;
            if (rresp != 2'b00) r = rresp;
            if (rlast != (i == n - 1)) chk(0, $sformatf("RLAST %0b at beat %0d of %0d (0x%08x)", rlast, i, n, a));
        end
        rready <= 0;
        resp = r;
    endtask

    task automatic wr32(input logic [31:0] a, input logic [31:0] d, input logic [3:0] strb = 4'hF);
        logic [1:0] resp;
        wbuf[0] = d;
        wr_burst(a, 1, strb, resp);
        chk(resp == 2'b00, $sformatf("BRESP %0d writing 0x%08x", resp, a));
    endtask

    task automatic rd32(input logic [31:0] a, output logic [31:0] d);
        logic [1:0] resp;
        rd_burst(a, 1, resp);
        d = rbuf[0];
        chk(resp == 2'b00, $sformatf("RRESP %0d reading 0x%08x", resp, a));
    endtask

    task automatic reg_w(input logic [11:0] off, input logic [31:0] d); wr32(REGS + off, d); endtask
    task automatic reg_r(input logic [11:0] off, output logic [31:0] d); rd32(REGS + off, d); endtask

    // ------------------------------------------------------------------ memories
    logic [31:0] imem_img [0:IMEM_WORDS-1];
    logic [31:0] dmem_img [0:DMEM_WORDS-1];
    logic [31:0] dmem_got [0:DMEM_WORDS-1];
    bit          sparse = 0;
    int          imem_used = 0, dmem_used = 0;   // words written so far (+sparse: what must be cleared)

    function automatic int extent(input int last_nonzero, input int used, input int words);
        int e = last_nonzero + 1 > used ? last_nonzero + 1 : used;
        e = (e + BURST - 1) / BURST * BURST;
        return e > words ? words : e;
    endfunction

    // Write words [0, n) of an image through a BRAM controller and read them back.
    task automatic load_mem(input logic [31:0] base, input bit is_imem, input int n);
        logic [1:0] resp;
        int bad = 0;
        for (int i = 0; i < n; i += BURST) begin
            for (int k = 0; k < BURST; k++) wbuf[k] = is_imem ? imem_img[i + k] : dmem_img[i + k];
            wr_burst(base + 4 * i, BURST, 4'hF, resp);
            chk(resp == 2'b00, $sformatf("BRESP %0d, burst write 0x%08x", resp, base + 4 * i));
        end
        for (int i = 0; i < n; i += BURST) begin
            rd_burst(base + 4 * i, BURST, resp);
            chk(resp == 2'b00, $sformatf("RRESP %0d, burst read 0x%08x", resp, base + 4 * i));
            for (int k = 0; k < BURST; k++)
                if (rbuf[k] !== (is_imem ? imem_img[i + k] : dmem_img[i + k])) begin
                    if (bad < 4) chk(0, $sformatf("read-back 0x%08x: 0x%08x, wrote 0x%08x", base + 4 * (i + k),
                                                 rbuf[k], is_imem ? imem_img[i + k] : dmem_img[i + k]));
                    bad++;
                end
        end
        chk(bad == 0, $sformatf("%0d read-back mismatches at 0x%08x", bad, base));
    endtask

    // ------------------------------------------------------------------ start-up checks
    task automatic smoke();
        logic [31:0] v;
        logic [1:0]  resp;
        cur_case = "smoke";
        reg_r(ID, v);      chk(v == ID_VALUE, $sformatf("ID 0x%08x", v));
        reg_r(CONFIG, v);  chk(v == CONFIG_VALUE, $sformatf("CONFIG 0x%08x, expected 0x%08x", v, CONFIG_VALUE));
        reg_r(CTRL, v);    chk(v == 0, $sformatf("CTRL after reset 0x%08x", v));
        reg_r(STATUS, v);  chk(v == 0, $sformatf("STATUS after reset 0x%08x", v));
        reg_r(12'h040, v); chk(v == 0, $sformatf("register offset 0x40 reads 0x%08x, expected 0", v));
        chk(irq == 0, "irq low after reset");
        // byte write enables through the controllers (BRAM byte writes)
        for (int j = 0; j < 2; j++) begin
            logic [31:0] base;
            base = j == 0 ? IMEM : DMEM;
            wr32(base + 400, 32'h1122_3344);
            wr32(base + 400, 32'hAABB_CCDD, 4'b0100);
            wr32(base + 400, 32'hEEFF_0099, 4'b0001);
            rd32(base + 400, v);
            chk(v == 32'h11BB_3399, $sformatf("byte strobes at 0x%08x: 0x%08x, expected 0x11bb3399", base + 400, v));
            wr32(base + 400, 0);
        end
        // last word of each memory (address decode of the full range)
        wr32(IMEM + 4 * (IMEM_WORDS - 1), 32'hCAFE_0001); wr32(DMEM + 4 * (DMEM_WORDS - 1), 32'hCAFE_0002);
        rd32(IMEM + 4 * (IMEM_WORDS - 1), v); chk(v == 32'hCAFE_0001, $sformatf("last IMEM word 0x%08x", v));
        rd32(DMEM + 4 * (DMEM_WORDS - 1), v); chk(v == 32'hCAFE_0002, $sformatf("last DMEM word 0x%08x", v));
        wr32(IMEM + 4 * (IMEM_WORDS - 1), 0); wr32(DMEM + 4 * (DMEM_WORDS - 1), 0);
        // unmapped address: SmartConnect answers DECERR, and the bus still works afterwards
        rd_burst(UNMAPPED, 1, resp); chk(resp != 2'b00, $sformatf("read of unmapped 0x%08x answered OKAY", UNMAPPED));
        wbuf[0] = 0; wr_burst(UNMAPPED, 1, 4'hF, resp);
        chk(resp != 2'b00, $sformatf("write to unmapped 0x%08x answered OKAY", UNMAPPED));
        reg_r(ID, v); chk(v == ID_VALUE, "ID after the decode errors");
    endtask

    // ------------------------------------------------------------------ one case
    task automatic run_case(input string dir, input int max_cycles, input string kind, input int use_irq);
        logic [31:0] v, st;
        logic [1:0]  resp;
        int fd, polls = 0, n_i, n_d, last_i = -1, last_d = -1;
        string f_img;
        longint t0, cap;
        logic [1:0] want = kind == "timeout" ? 2'b10 : 2'b01;

        for (int i = 0; i < IMEM_WORDS; i++) imem_img[i] = 0;
        for (int i = 0; i < DMEM_WORDS; i++) dmem_img[i] = 0;
        f_img = {dir, "/imem.hex"};           // xsim: $readmemh needs a string variable, not a concatenation
        $readmemh(f_img, imem_img);
        f_img = {dir, "/dmem.hex"};
        $readmemh(f_img, dmem_img);
        for (int i = 0; i < IMEM_WORDS; i++) if (imem_img[i] != 0) last_i = i;
        for (int i = 0; i < DMEM_WORDS; i++) if (dmem_img[i] != 0) last_d = i;
        chk(last_i >= 0, $sformatf("IMEM image is empty: $readmemh of %s/imem.hex failed?", dir));
        n_i = sparse ? extent(last_i, imem_used, IMEM_WORDS) : IMEM_WORDS;
        n_d = sparse ? extent(last_d, dmem_used, DMEM_WORDS) : DMEM_WORDS;
        imem_used = last_i + 1; dmem_used = last_d + 1;

        // Soc.load(): core held in reset, both memories written and read back
        reg_w(CTRL, 0);
        load_mem(IMEM, 1, n_i);
        load_mem(DMEM, 0, n_d);

        // Soc.run(); MREG_SEL back to its reset value, as in the reference (one simulation per case)
        reg_w(CTRL, 0);
        reg_w(MSEL, 0);
        reg_w(IRQ_EN, use_irq ? want : 2'b00);
        chk(irq == 0, "irq low before RUN");
        reg_w(MAXC, max_cycles);
        reg_w(CTRL, 1);
        t0  = cycle;
        cap = 4 * longint'(max_cycles > 0 ? max_cycles : 1_000_000) + 200_000;
        if (use_irq) begin
            while (!irq && cycle - t0 < cap) @(posedge clk);
            chk(irq == 1, $sformatf("irq pin did not rise within %0d cycles", cap));
            reg_r(IRQ_STATUS, st);
            chk(irq == 1, "irq still high before W1C");
        end else begin
            int k = 0;
            do begin
                reg_r(IRQ_STATUS, st);
                polls++;
                if (st == 0) begin            // the PS may read DMEM while the core runs
                    rd32(DMEM + 4 * k, v);
                    k = (k + 97) % DMEM_WORDS;
                end
            end while (st == 0 && cycle - t0 < cap);
        end
        f_img = {dir, "/snap_", tag, ".txt"};
        fd = $fopen(f_img, "w");
        if (st == 0) begin
            chk(0, $sformatf("no done / timeout within %0d cycles", cap));
            $fdisplay(fd, "END nodone");
            $fclose(fd);
            reg_w(CTRL, 0);
        end else
            snapshot(fd, st, want, use_irq, kind, polls, n_i, n_d);
    endtask

    // After done / timeout: W1C, then the snapshot of tb_soc_image.sv (DMEM read through AXI).
    task automatic snapshot(input int fd, input logic [1:0] st, input logic [1:0] want, input int use_irq,
                            input string kind, input int polls, input int n_i, input int n_d);
        logic [31:0] v;
        logic [1:0]  resp;
        chk(st == want, $sformatf("IRQ_STATUS %0d, expected %0d", st, want));
        $fdisplay(fd, "IRQ %0d", st);
        reg_w(IRQ_STATUS, st);                // W1C
        if (use_irq) begin
            @(posedge clk);
            chk(irq == 0, "irq low after W1C");
            begin
                bit seen = 0;
                repeat (1000) begin @(posedge clk); seen |= irq; end
                chk(!seen, "irq stays low for 1000 cycles after W1C (no new event)");
            end
        end
        reg_r(IRQ_STATUS, v); chk(v == 0, $sformatf("IRQ_STATUS after W1C %0d", v));

        for (int a = 0; a < 64; a += 4) begin reg_r(a, v); $fdisplay(fd, "REG pre %0d %0d", a, v); end
        for (int id = 0; id < 8; id++)
            for (int r = 0; r < 4; r++)
                for (int b = 0; b < 4; b++) begin
                    reg_w(MSEL, (b << 16) | (r << 8) | id);
                    reg_r(MDATA, v);
                    $fdisplay(fd, "MREG %0d %0d %0d %0d", id, r, b, v);
                end
        for (int i = 0; i < DMEM_WORDS; i++) dmem_got[i] = 0;
        for (int i = 0; i < DMEM_WORDS; i += BURST) begin  // all of DMEM: stack, TOHOST, results
            rd_burst(DMEM + 4 * i, BURST, resp);
            chk(resp == 2'b00, $sformatf("RRESP %0d, DMEM read 0x%08x", resp, DMEM + 4 * i));
            for (int k = 0; k < BURST; k++) dmem_got[i + k] = rbuf[k];
        end
        for (int i = 0; i < DMEM_WORDS; i++) begin
            if ($isunknown(dmem_got[i])) chk(0, $sformatf("DMEM 0x%05x reads X/Z", 4 * i));
            if (dmem_got[i] != 0) $fdisplay(fd, "DMEM %0d %0d", i, dmem_got[i]);
            if (dmem_got[i] != 0 && i + 1 > dmem_used) dmem_used = i + 1;   // stores by the program
        end
        reg_w(CTRL, 0);
        for (int a = 0; a < 64; a += 4) begin reg_r(a, v); $fdisplay(fd, "REG post %0d %0d", a, v); end
        $fdisplay(fd, "END ok");
        $fclose(fd);
        reg_w(IRQ_EN, 0);
        reg_r(CYCLES, v);
        $display("CASE %-14s %-7s irq %0d  CYCLES %0d  IRQ_STATUS %0d  polls %0d  loaded %0d+%0d words  (sim cycle %0d)",
                 cur_case, kind, use_irq, v, st, polls, n_i, n_d, cycle);
    endtask

    // ------------------------------------------------------------------ main
    string list_f, dir, name, rel, kind, line_s, case_dir;
    reg [8*1024-1:0] line_r;                  // $fgets / $sscanf on packed registers (iverilog and xsim)
    reg [8*256-1:0]  name_r, rel_r, kind_r;
    int    lf, max_cycles, use_irq, nf;

    initial begin
        if (!$value$plusargs("cases=%s", list_f)) $fatal(1, "need +cases=<case list>");
        if ($value$plusargs("tag=%s", tag)) begin end
        if ($value$plusargs("sim_cap=%d", sim_cap)) begin end
        sparse = $test$plusargs("sparse");
        dir = ".";
        for (int i = 0; i < list_f.len(); i++)        // folder of the list: up to the last / or \
            if (list_f[i] == "/" || list_f[i] == "\\") dir = list_f.substr(0, i - 1);
        lf = $fopen(list_f, "r");
        if (lf == 0) $fatal(1, "cannot open %s", list_f);
        $display("tb_soc_xif_bd: cases %s, tag %s, %s", list_f, tag, sparse ? "sparse load" : "full load");

        repeat (20) @(posedge clk);
        resetn <= 1;                          // pl_resetn0; proc_sys_reset releases aresetn later
        repeat (50) @(posedge clk);
        smoke();

`ifdef __ICARUS__
        while ($fgets(line_r, lf)) begin      // iverilog: $fgets / $sscanf need packed registers
            nf = $sscanf(line_r, "%s %s %d %s %d", name_r, rel_r, max_cycles, kind_r, use_irq);
            name = name_r; rel = rel_r; kind = kind_r;
`else
        while ($fgets(line_s, lf)) begin      // xsim: strings (a packed -> string cast keeps NUL bytes)
            nf = $sscanf(line_s, "%s %s %d %s %d", name, rel, max_cycles, kind, use_irq);
`endif
            if (nf == 5) begin
                int f1, f2;
                cur_case = name;
                ncases++;
                f1 = $fopen({dir, "/", rel, "/imem.hex"}, "r");
                f2 = $fopen({dir, "/", rel, "/dmem.hex"}, "r");
                if (f1 == 0 || f2 == 0)
                    chk(0, $sformatf("cannot open %s/%s/imem.hex or dmem.hex: case skipped", dir, rel));
                else begin
                    $fclose(f1); $fclose(f2);
                    case_dir = {dir, "/", rel};   // xsim: pass a string variable, not a concatenation
                    run_case(case_dir, max_cycles, kind, use_irq);
                end
            end
        end
        $fclose(lf);
        $display("BD_TB_DONE tag=%s cases=%0d checks=%0d fail=%0d", tag, ncases, checks, fails);
        $finish;
    end
endmodule
