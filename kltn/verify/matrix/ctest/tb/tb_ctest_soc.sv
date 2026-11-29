`timescale 1ns / 1ps
// =============================================================================
// tb_ctest_soc: chay 1 chuong trinh C (Verify/matrix/ctest/build/<lenh>/image.hex) tren SoC
// rv32if_xif_soc (kltn/rtl/core_matrix_xif, nhanh SoC): CPU RV32IF (core_if_xif, XIF = 1) +
// CV-X-IF + core ma tran (matrix_xif_coproc), thanh ghi AXI4-Lite, IMEM 16 KB + DMEM 64 KB.
// BRAM IP cua Vivado duoc thay bang kltn/tb/soc_xif/bram_tdp_model.v (cong B noi vao SoC nhu
// trong block design; cong A cua PS khong dung: file anh nap thang vao mang nho).
//
// Trinh tu giong Soc.run() cua kltn/fpga/soc_xif/sw/soc_host.py:
//   CTRL = 0, IRQ_EN = 3 (done | timeout), MAX_CYCLES, CTRL = 1, cho irq,
//   doc STATUS / CYCLES / EXIT_CODE / MDONE_CNT / PC, roi doc ct_out trong DMEM.
//
//   +image=<file>      1 word 32 bit hex / dong tu dia chi 0 (run_ctests.py sinh tu prog.elf);
//                      IMEM nhan cac word duoi 16 KB, DMEM toan bo (nhu soc_host.py)
//   +dump_lo=<hex>     dia chi byte cua mang ct_out (tu nm)
//   +dump_words=<n>    so word cua ct_out
//   +max_cycles=<n>    watchdog MAX_CYCLES cua SoC (mac dinh 3000000)
//   +define+BRAM_NO_CHANGE  cong BRAM giu DOUT khi ghi (mac dinh WRITE_FIRST, nhu BMG)
//
// In ra:
//   CT_RESULT tohost=<EXIT_CODE> exit_seen=<0|1> halted=<0|1> timeout=<0|1> cycles=<CYCLES>
//             matrix_done=<MDONE_CNT> pc=<PC>
//   CT_DUMP <chi so word> <gia tri hex>        (ct_out[0 .. dump_words-1])
// =============================================================================
module tb_ctest_soc;
    localparam int IMEM_AW = 14, DMEM_AW = 16;
    localparam logic [11:0] CTRL = 12'h000, STATUS = 12'h004, CYCLES = 12'h008, PC = 12'h00C,
                            MDONE = 12'h01C, IRQ_EN = 12'h02C, IRQ_STATUS = 12'h030,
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

    // ---------------- Chay ----------------
    localparam int IMEM_WORDS = 1 << (IMEM_AW - 2), DMEM_WORDS = 1 << (DMEM_AW - 2);
    logic [31:0] img [0:DMEM_WORDS-1];
    string       imgfile;
    logic [31:0] dump_lo, st, cyc, exitc, mdone, pc, irqst;
    int          dump_words, max_cycles, waited;

    initial begin
        if (!$value$plusargs("image=%s", imgfile)) begin
            $display("CT_ERROR thieu +image=<file>");
            $finish;
        end
        if (!$value$plusargs("dump_lo=%h", dump_lo)) dump_lo = 32'h0;
        if (!$value$plusargs("dump_words=%d", dump_words)) dump_words = 0;
        if (!$value$plusargs("max_cycles=%d", max_cycles)) max_cycles = 3000000;
        for (int i = 0; i < DMEM_WORDS; i++) img[i] = 32'h0;
        $readmemh(imgfile, img);
        // sau khi bram_tdp_model xoa ve 0 o thoi diem 0
        #1;
        for (int i = 0; i < IMEM_WORDS; i++) u_imem.mem[i] = img[i];
        for (int i = 0; i < DMEM_WORDS; i++) u_dmem.mem[i] = img[i];

        repeat (5) @(posedge clk);
        aresetn <= 1'b1;
        repeat (2) @(posedge clk);
        axi_write(CTRL, 0);
        axi_write(IRQ_EN, 3);
        axi_write(MAXC, max_cycles);
        axi_write(CTRL, 1);

        // watchdog cua SoC bao timeout sau max_cycles; them bien de khong treo neu SoC hong
        waited = 0;
        while (!irq && waited < max_cycles + 10000) begin
            @(posedge clk);
            waited++;
        end
        axi_read(IRQ_STATUS, irqst);
        axi_read(STATUS, st);
        axi_read(CYCLES, cyc);
        axi_read(EXIT_CODE, exitc);
        axi_read(MDONE, mdone);
        axi_read(PC, pc);
        $display("CT_RESULT tohost=%0d exit_seen=%0d halted=%0d timeout=%0d cycles=%0d matrix_done=%0d pc=%08h",
                 exitc, st[5], st[1], (st[4] || !irq) ? 1 : 0, cyc, mdone, pc);
        for (int i = 0; i < dump_words; i++)
            $display("CT_DUMP %0d %08h", i, u_dmem.mem[((dump_lo & 32'hFFFF) >> 2) + i]);
        axi_write(CTRL, 0);
        $finish;
    end
endmodule
