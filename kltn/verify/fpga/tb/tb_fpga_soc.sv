`timescale 1ns / 1ps
// =============================================================================
// tb_fpga_soc: chay 1 "job" cua Verify/fpga tren SoC rv32if_xif_soc, dong vai PS giong
// board/fpga_run.py (cung trinh tu thanh ghi AXI4-Lite, cung lenh host, cung cac o doc ket qua).
// DUT: kltn/rtl/core_matrix_xif/rv32if_xif_soc (RV32IF + CV-X-IF + core ma tran), BRAM =
// kltn/tb/soc_xif/bram_tdp_model.v (cong B noi vao SoC nhu block design; PS ghi/doc DMEM qua
// mang nho = cong A cua AXI BRAM Controller).
//
//   +job=<file>   file job (sinh boi tools/build_fpga.py), moi dong 1 lenh:
//       image <hex>          1 word / dong tu dia chi 0, nap vao IMEM (16 KB dau) va DMEM (nhu soc_host.py)
//       imem <hex>           chi IMEM        dmem_file <hex>   chi DMEM (cac word con lai = 0)
//       max_cycles <n>       watchdog MAX_CYCLES
//       run                  CTRL = 0, IRQ_EN = 3, MAX_CYCLES, CTRL = 1
//       wait_done            cho irq (done hoac timeout), doc IRQ_STATUS, ghi 1 de xoa (W1C)
//       w <off> <val>        ghi thanh ghi AXI (hex)
//       r <off> <tag>        doc thanh ghi AXI -> "RO host <tag> <val>"
//       dmem <addr> <val>    PS ghi 1 word DMEM (hex)
//       waitpc <lo> <hi>     doc PC qua AXI toi khi lo <= PC <= hi
//       waitcyc <n>          doc CYCLES qua AXI toi khi CYCLES >= n
//       read_regs            -> "RO reg <ten> <val>" (STATUS, CYCLES, PC, MTILEM/N/K, MDONE, EXIT, IRQST)
//       read_mreg            -> "RO mreg <reg> <hang> <beat> <val>" (8 x 4 x 4, qua MREG_SEL / MREG_DATA)
//       read_dmem <addr> <n> -> "RO dmem <addr> <val>"
//       stop                 CTRL = 0
//   +trace        in "CT_INSN run=<k> pc=<pc> insn=<w> acc=<0|1> t=<chu ky vao EX> ex=<so chu ky o EX>
//                 core=<matrix_valid -> matrix_done>" cho moi lenh ma tran (opcode 0x2B) qua CV-X-IF.
//                 t, ex, core tinh bang chu ky clock tu luc core ra khoi reset (cung goc voi CYCLES).
//                 ex   = so chu ky lenh giu tang EX (CPU dung cho ket qua) = chi phi cua lenh voi CPU
//                 core = so chu ky tu matrix_valid toi matrix_done trong core ma tran (cung dinh nghia
//                        "cycles=" cua testbench SV Verify/matrix/sv/<lenh>/); 0 neu coprocessor tu choi lenh.
//   +define+BRAM_NO_CHANGE  cong BRAM giu DOUT khi ghi (mac dinh WRITE_FIRST, nhu BMG)
// =============================================================================
module tb_fpga_soc;
    localparam int IMEM_AW = 14, DMEM_AW = 16;
    localparam int IMEM_WORDS = 1 << (IMEM_AW - 2), DMEM_WORDS = 1 << (DMEM_AW - 2);
    localparam logic [11:0] CTRL = 12'h000, STATUS = 12'h004, CYCLES = 12'h008, PC = 12'h00C,
                            MTILEM = 12'h010, MTILEN = 12'h014, MTILEK = 12'h018, MDONE = 12'h01C,
                            MSEL = 12'h020, MDATA = 12'h024, IRQ_EN = 12'h02C, IRQ_STATUS = 12'h030,
                            EXIT_CODE = 12'h034, MAXC = 12'h038;
`ifdef BRAM_NO_CHANGE
    localparam int WF = 0;
`else
    localparam int WF = 1;
`endif

    logic clk = 1'b0, aresetn = 1'b0;
    always #5 clk = ~clk;

    // ---------------- DUT ----------------
    logic [11:0] awaddr = '0, araddr = '0;
    logic        awvalid = 0, wvalid = 0, bready = 0, arvalid = 0, rready = 0;
    logic [31:0] wdata = '0;
    logic [3:0]  wstrb = '0;
    wire         awready, wready, bvalid, arready, rvalid, irq;
    wire  [1:0]  bresp, rresp;
    wire  [31:0] rdata;
    wire         imem_clk, imem_rst, imem_en, dmem_clk, dmem_rst, dmem_en;
    wire  [3:0]  imem_we, dmem_we;
    wire  [31:0] imem_addr, imem_din, imem_dout, dmem_addr, dmem_din, dmem_dout;

    rv32if_xif_soc #(.IMEM_AW(IMEM_AW), .DMEM_AW(DMEM_AW)) dut (
        .s_axi_aclk(clk), .s_axi_aresetn(aresetn),
        .s_axi_awaddr(awaddr), .s_axi_awprot(3'b0), .s_axi_awvalid(awvalid), .s_axi_awready(awready),
        .s_axi_wdata(wdata), .s_axi_wstrb(wstrb), .s_axi_wvalid(wvalid), .s_axi_wready(wready),
        .s_axi_bresp(bresp), .s_axi_bvalid(bvalid), .s_axi_bready(bready),
        .s_axi_araddr(araddr), .s_axi_arprot(3'b0), .s_axi_arvalid(arvalid), .s_axi_arready(arready),
        .s_axi_rdata(rdata), .s_axi_rresp(rresp), .s_axi_rvalid(rvalid), .s_axi_rready(rready),
        .irq(irq),
        .imem_clk(imem_clk), .imem_rst(imem_rst), .imem_en(imem_en), .imem_we(imem_we),
        .imem_addr(imem_addr), .imem_din(imem_din), .imem_dout(imem_dout),
        .dmem_clk(dmem_clk), .dmem_rst(dmem_rst), .dmem_en(dmem_en), .dmem_we(dmem_we),
        .dmem_addr(dmem_addr), .dmem_din(dmem_din), .dmem_dout(dmem_dout)
    );

    wire [31:0] unused_a, unused_b;
    bram_tdp_model #(.AW(IMEM_AW), .WRITE_FIRST(WF)) u_imem (
        .clka(clk), .ena(1'b0), .wea(4'b0), .addra(32'b0), .dina(32'b0), .douta(unused_a),
        .clkb(imem_clk), .enb(imem_en), .web(imem_we), .addrb(imem_addr), .dinb(imem_din), .doutb(imem_dout));
    bram_tdp_model #(.AW(DMEM_AW), .WRITE_FIRST(WF)) u_dmem (
        .clka(clk), .ena(1'b0), .wea(4'b0), .addra(32'b0), .dina(32'b0), .douta(unused_b),
        .clkb(dmem_clk), .enb(dmem_en), .web(dmem_we), .addrb(dmem_addr), .dinb(dmem_din), .doutb(dmem_dout));

    // ---------------- Trace chu ky tung lenh ma tran ----------------
    bit          trace_on = 0;
    int          run_no = 0;
    int unsigned cyc = 0;                     // chu ky tu luc core ra khoi reset (nhu CYCLES)
    bit          in_ex = 0, have_valid = 0, have_done = 0, acc_q = 0;
    int unsigned t_enter, t_valid, t_done;
    logic [31:0] pc_q, insn_q;

    always @(posedge clk) begin
        if (!dut.core_rst_n) begin
            cyc <= 0;
            in_ex <= 0;
        end else begin
            cyc <= cyc + 1;
            // lenh 0x2B o tang EX, lan dau (chua issue)
            if (!in_ex && dut.u_cm.u_core.xif_issue_valid) begin
                in_ex <= 1; t_enter = cyc; have_valid = 0; have_done = 0; acc_q = 0;
                pc_q = dut.u_cm.u_core.pre_pc_addr_execute;
                insn_q = dut.u_cm.u_core.instruction_execute;
            end
            if (dut.u_cm.u_core.xif_issue_valid && dut.u_cm.u_core.x_issue_ready)
                acc_q = dut.u_cm.u_core.x_issue_accept;
            if (dut.u_cm.u_coproc.m_valid && !have_valid) begin have_valid = 1; t_valid = cyc; end
            if (dut.u_cm.u_coproc.matrix_done && have_valid && !have_done) begin have_done = 1; t_done = cyc; end
            // lenh roi EX: chu ky khong con execute_wait
            if ((in_ex || dut.u_cm.u_core.xif_issue_valid) && dut.u_cm.u_core.xif_execute &&
                !dut.u_cm.u_core.execute_wait) begin
                if (!in_ex) begin
                    t_enter = cyc;
                    pc_q = dut.u_cm.u_core.pre_pc_addr_execute;
                    insn_q = dut.u_cm.u_core.instruction_execute;
                end
                in_ex <= 0;
                if (trace_on)
                    $display("CT_INSN run=%0d pc=%08h insn=%08h acc=%0d t=%0d ex=%0d core=%0d", run_no, pc_q, insn_q,
                             acc_q, t_enter, cyc - t_enter + 1, (have_valid && have_done) ? t_done - t_valid : 0);
            end
        end
    end

    // ---------------- AXI4-Lite (vai PS) ----------------
    task automatic axi_write(input logic [11:0] a, input logic [31:0] d);
        @(posedge clk);
        awaddr <= a; awvalid <= 1; wdata <= d; wstrb <= 4'hF; wvalid <= 1;
        do @(posedge clk); while (!(awready && wready));
        awvalid <= 0; wvalid <= 0; bready <= 1;
        do @(posedge clk); while (!bvalid);
        bready <= 0;
    endtask
    task automatic axi_read(input logic [11:0] a, output logic [31:0] d);
        @(posedge clk);
        araddr <= a; arvalid <= 1;
        do @(posedge clk); while (!arready);
        arvalid <= 0; rready <= 1;
        do @(posedge clk); while (!rvalid);
        d = rdata;
        @(posedge clk);
        rready <= 0;
    endtask

    // ---------------- Job ----------------
    logic [31:0] img [0:DMEM_WORDS-1];
    int          fd, max_cycles, guard, n;
    string       jobfile, cmd, s1;
    reg [8*512-1:0] line;                 // $fgets cua Icarus can bien reg
    logic [31:0] a1, a2, v;
    bit          ok;

    task automatic load_file(input string f, input bit to_i, input bit to_d);
        for (int i = 0; i < DMEM_WORDS; i++) img[i] = 32'h0;
        $readmemh(f, img);
        if (to_i) for (int i = 0; i < IMEM_WORDS; i++) u_imem.mem[i] = img[i];
        if (to_d) for (int i = 0; i < DMEM_WORDS; i++) u_dmem.mem[i] = img[i];
    endtask

    task automatic read_reg(input logic [11:0] off, input string name);
        logic [31:0] d;
        axi_read(off, d);
        $display("RO reg %s %08h", name, d);
    endtask
    task automatic read_regs();
        read_reg(STATUS, "STATUS"); read_reg(CYCLES, "CYCLES"); read_reg(PC, "PC");
        read_reg(MTILEM, "MTILEM"); read_reg(MTILEN, "MTILEN"); read_reg(MTILEK, "MTILEK");
        read_reg(MDONE, "MDONE"); read_reg(EXIT_CODE, "EXIT"); read_reg(IRQ_STATUS, "IRQST");
        read_reg(CTRL, "CTRL");
    endtask

    initial begin
        if ($test$plusargs("trace")) trace_on = 1;
        if (!$value$plusargs("job=%s", jobfile)) begin
            $display("CT_ERROR thieu +job=<file>");
            $finish;
        end
        max_cycles = 3000000;
        #1;                                    // sau khi bram_tdp_model xoa ve 0 o thoi diem 0
        repeat (5) @(posedge clk);
        aresetn <= 1'b1;
        repeat (2) @(posedge clk);
        fd = $fopen(jobfile, "r");
        if (fd == 0) begin
            $display("CT_ERROR khong mo duoc %s", jobfile);
            $finish;
        end
        while ($fgets(line, fd)) begin
            cmd = "";
            n = $sscanf(line, "%s", cmd);
            if (n < 1 || cmd.len() == 0 || cmd.substr(0, 0) == "#") begin
                // dong trong / chu thich
            end else if (cmd == "image" || cmd == "imem" || cmd == "dmem_file") begin
                void'($sscanf(line, "%s %s", cmd, s1));
                load_file(s1, cmd != "dmem_file", cmd != "imem");
            end else if (cmd == "max_cycles") begin
                void'($sscanf(line, "%s %d", cmd, max_cycles));
            end else if (cmd == "run") begin
                axi_write(CTRL, 0);
                axi_write(IRQ_EN, 3);
                axi_write(MAXC, max_cycles);
                run_no++;
                axi_write(CTRL, 1);
            end else if (cmd == "wait_done") begin
                guard = 0;
                while (!irq && guard < max_cycles + 10000) begin @(posedge clk); guard++; end
                axi_read(IRQ_STATUS, v);
                $display("RO host irq_status %08h", irq ? v : 32'h0);
                axi_write(IRQ_STATUS, v);
            end else if (cmd == "w") begin
                void'($sscanf(line, "%s %h %h", cmd, a1, a2));
                axi_write(a1[11:0], a2);
            end else if (cmd == "r") begin
                void'($sscanf(line, "%s %h %s", cmd, a1, s1));
                axi_read(a1[11:0], v);
                $display("RO host %s %08h", s1, v);
            end else if (cmd == "dmem") begin
                void'($sscanf(line, "%s %h %h", cmd, a1, a2));
                u_dmem.mem[(a1 & 32'hFFFF) >> 2] = a2;
            end else if (cmd == "waitpc") begin
                void'($sscanf(line, "%s %h %h", cmd, a1, a2));
                ok = 0;
                for (guard = 0; guard < 100000 && !ok; guard++) begin
                    axi_read(PC, v);
                    ok = (v >= a1 && v <= a2);
                end
                $display("RO host waitpc_ok %08h", ok);
            end else if (cmd == "waitcyc") begin
                void'($sscanf(line, "%s %d", cmd, a1));
                ok = 0;
                for (guard = 0; guard < 1000000 && !ok; guard++) begin
                    axi_read(CYCLES, v);
                    ok = (v >= a1);
                end
            end else if (cmd == "read_regs") begin
                read_regs();
            end else if (cmd == "read_mreg") begin
                for (int r = 0; r < 8; r++)
                    for (int i = 0; i < 4; i++)
                        for (int j = 0; j < 4; j++) begin
                            axi_write(MSEL, (j << 16) | (i << 8) | r);
                            axi_read(MDATA, v);
                            $display("RO mreg %0d %0d %0d %08h", r, i, j, v);
                        end
            end else if (cmd == "read_dmem") begin
                void'($sscanf(line, "%s %h %d", cmd, a1, a2));
                for (int i = 0; i < a2; i++)
                    $display("RO dmem %08h %08h", a1 + 4 * i, u_dmem.mem[((a1 & 32'hFFFF) >> 2) + i]);
            end else if (cmd == "stop") begin
                axi_write(CTRL, 0);
            end else begin
                $display("CT_ERROR lenh job khong biet: %s", cmd);
            end
        end
        $fclose(fd);
        $display("CT_JOB_END");
        $finish;
    end
endmodule
