// iverilog stand-in for the Vivado block design wrapper system_sim_wrapper (fpga/soc_xif/tcl/
// sim_soc_xif.tcl), used only to check tb_soc_xif_bd.sv without Vivado (tb/soc_xif/run_bd_stub.sh):
// a simple AXI4 slave (one transaction at a time, INCR bursts, DECERR outside the map) in place of
// SmartConnect + AXI BRAM Controllers, bram_tdp_model in place of the Block Memory Generators,
// and the real rv32if_xif_soc. Not a model of the IP timing.
`timescale 1ns / 1ps
module system_sim_wrapper (
    input  wire        clk, resetn,
    output wire        irq,
    input  wire [31:0] S_AXI_awaddr, input wire [7:0] S_AXI_awlen, input wire [2:0] S_AXI_awsize,
    input  wire [1:0]  S_AXI_awburst, input wire S_AXI_awlock, input wire [3:0] S_AXI_awcache,
    input  wire [2:0]  S_AXI_awprot, input wire [3:0] S_AXI_awqos,
    input  wire        S_AXI_awvalid, output reg S_AXI_awready,
    input  wire [31:0] S_AXI_wdata, input wire [3:0] S_AXI_wstrb, input wire S_AXI_wlast,
    input  wire        S_AXI_wvalid, output reg S_AXI_wready,
    output reg  [1:0]  S_AXI_bresp, output reg S_AXI_bvalid, input wire S_AXI_bready,
    input  wire [31:0] S_AXI_araddr, input wire [7:0] S_AXI_arlen, input wire [2:0] S_AXI_arsize,
    input  wire [1:0]  S_AXI_arburst, input wire S_AXI_arlock, input wire [3:0] S_AXI_arcache,
    input  wire [2:0]  S_AXI_arprot, input wire [3:0] S_AXI_arqos,
    input  wire        S_AXI_arvalid, output reg S_AXI_arready,
    output reg  [31:0] S_AXI_rdata, output reg [1:0] S_AXI_rresp, output reg S_AXI_rlast,
    output reg         S_AXI_rvalid, input wire S_AXI_rready
);
    localparam IMEM_AW = 14, DMEM_AW = 16;
    reg [4:0] rst_sr = 0;                        // proc_sys_reset: aresetn some cycles after resetn
    always @(posedge clk) rst_sr <= resetn ? {rst_sr[3:0], 1'b1} : 5'b0;
    wire aresetn = rst_sr[4];

    // rv32if_xif_soc AXI4-Lite port, driven by the bridge below
    reg  [11:0] l_awaddr = 0, l_araddr = 0;
    reg  [31:0] l_wdata = 0;
    reg  [3:0]  l_wstrb = 0;
    reg         l_awvalid = 0, l_wvalid = 0, l_bready = 0, l_arvalid = 0, l_rready = 0;
    wire        l_awready, l_wready, l_bvalid, l_arready, l_rvalid;
    wire [1:0]  l_bresp, l_rresp;
    wire [31:0] l_rdata;
    wire        imem_clk, imem_rst, imem_en, dmem_clk, dmem_rst, dmem_en;
    wire [3:0]  imem_we, dmem_we;
    wire [31:0] imem_addr, imem_din, imem_dout, dmem_addr, dmem_din, dmem_dout;
    rv32if_xif_soc #(.IMEM_AW(IMEM_AW), .DMEM_AW(DMEM_AW)) rvm (
        .s_axi_aclk(clk), .s_axi_aresetn(aresetn),
        .s_axi_awaddr(l_awaddr), .s_axi_awprot(3'b0), .s_axi_awvalid(l_awvalid), .s_axi_awready(l_awready),
        .s_axi_wdata(l_wdata), .s_axi_wstrb(l_wstrb), .s_axi_wvalid(l_wvalid), .s_axi_wready(l_wready),
        .s_axi_bresp(l_bresp), .s_axi_bvalid(l_bvalid), .s_axi_bready(l_bready),
        .s_axi_araddr(l_araddr), .s_axi_arprot(3'b0), .s_axi_arvalid(l_arvalid), .s_axi_arready(l_arready),
        .s_axi_rdata(l_rdata), .s_axi_rresp(l_rresp), .s_axi_rvalid(l_rvalid), .s_axi_rready(l_rready),
        .irq(irq),
        .imem_clk(imem_clk), .imem_rst(imem_rst), .imem_en(imem_en), .imem_we(imem_we),
        .imem_addr(imem_addr), .imem_din(imem_din), .imem_dout(imem_dout),
        .dmem_clk(dmem_clk), .dmem_rst(dmem_rst), .dmem_en(dmem_en), .dmem_we(dmem_we),
        .dmem_addr(dmem_addr), .dmem_din(dmem_din), .dmem_dout(dmem_dout));

    reg         ia_en = 0, da_en = 0;
    reg  [3:0]  a_we = 0;
    reg  [31:0] a_addr = 0, a_din = 0;
    wire [31:0] ia_dout, da_dout;
    bram_tdp_model #(.AW(IMEM_AW)) u_imem (
        .clka(clk), .ena(ia_en), .wea(a_we), .addra(a_addr), .dina(a_din), .douta(ia_dout),
        .clkb(imem_clk), .enb(imem_en), .web(imem_we), .addrb(imem_addr), .dinb(imem_din), .doutb(imem_dout));
    bram_tdp_model #(.AW(DMEM_AW)) u_dmem (
        .clka(clk), .ena(da_en), .wea(a_we), .addra(a_addr), .dina(a_din), .douta(da_dout),
        .clkb(dmem_clk), .enb(dmem_en), .web(dmem_we), .addrb(dmem_addr), .dinb(dmem_din), .doutb(dmem_dout));

    function [1:0] target(input [31:0] a);       // 0 regs, 1 imem, 2 dmem, 3 none
        if (a[31:12] == 20'hA0000) target = 0;
        else if (a[31:14] == 18'h28004) target = 1;        // 0xA001_0000, 16 KB
        else if (a[31:16] == 16'hA002) target = 2;         // 0xA002_0000, 64 KB
        else target = 3;
    endfunction

    initial begin
        S_AXI_awready = 0; S_AXI_wready = 0; S_AXI_bvalid = 0; S_AXI_bresp = 0;
        S_AXI_arready = 0; S_AXI_rvalid = 0; S_AXI_rlast = 0; S_AXI_rresp = 0; S_AXI_rdata = 0;
    end

    // One transaction at a time, written as a process (testbench-style model).
    reg [31:0] a;
    reg [8:0]  n;
    reg [1:0]  t;
    integer    k;
    initial begin
        @(posedge aresetn);
        forever begin
            @(posedge clk);
            if (S_AXI_awvalid) begin
                a = S_AXI_awaddr; n = S_AXI_awlen + 1; t = target(a);
                S_AXI_awready <= 1; @(posedge clk); S_AXI_awready <= 0;
                S_AXI_bresp <= t == 3 ? 2'b11 : 2'b00;
                for (k = 0; k < n; k = k + 1) begin
                    S_AXI_wready <= 1;
                    do @(posedge clk); while (!S_AXI_wvalid);
                    S_AXI_wready <= 0;
                    if (t == 1 || t == 2) begin
                        a_addr <= a; a_din <= S_AXI_wdata; a_we <= S_AXI_wstrb;
                        ia_en <= t == 1; da_en <= t == 2;
                        @(posedge clk);
                        ia_en <= 0; da_en <= 0; a_we <= 0;
                    end else if (t == 0) begin
                        l_awaddr <= a[11:0]; l_wdata <= S_AXI_wdata; l_wstrb <= S_AXI_wstrb;
                        l_awvalid <= 1; l_wvalid <= 1;
                        do @(posedge clk); while (!(l_awready && l_wready));
                        l_awvalid <= 0; l_wvalid <= 0; l_bready <= 1;
                        do @(posedge clk); while (!l_bvalid);
                        l_bready <= 0;
                    end
                    a = a + 4;
                end
                S_AXI_bvalid <= 1;
                do @(posedge clk); while (!S_AXI_bready);
                S_AXI_bvalid <= 0;
            end else if (S_AXI_arvalid) begin
                a = S_AXI_araddr; n = S_AXI_arlen + 1; t = target(a);
                S_AXI_arready <= 1; @(posedge clk); S_AXI_arready <= 0;
                for (k = 0; k < n; k = k + 1) begin
                    if (t == 1 || t == 2) begin
                        a_addr <= a; ia_en <= t == 1; da_en <= t == 2;
                        @(posedge clk);
                        ia_en <= 0; da_en <= 0;
                        @(posedge clk);
                        S_AXI_rdata <= t == 1 ? ia_dout : da_dout;
                    end else if (t == 0) begin
                        l_araddr <= a[11:0]; l_arvalid <= 1;
                        do @(posedge clk); while (!l_arready);
                        l_arvalid <= 0; l_rready <= 1;
                        do @(posedge clk); while (!l_rvalid);
                        S_AXI_rdata <= l_rdata;
                        l_rready <= 0;
                    end else S_AXI_rdata <= 0;
                    S_AXI_rresp <= t == 3 ? 2'b11 : 2'b00;
                    S_AXI_rlast <= k == n - 1; S_AXI_rvalid <= 1;
                    do @(posedge clk); while (!S_AXI_rready);
                    S_AXI_rvalid <= 0; S_AXI_rlast <= 0;
                    a = a + 4;
                end
            end
        end
    end
endmodule
