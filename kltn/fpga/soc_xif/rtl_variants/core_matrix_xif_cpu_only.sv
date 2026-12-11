// core_matrix_xif (variant "cpu_only"): the RV32IF core alone, without the matrix coprocessor.
//
// Used only to build a baseline SoC for the timing comparison with the matrix SoC: the same
// rv32if_xif_soc (AXI4-Lite registers, IMEM / DMEM BRAM, watchdog, irq) around the same
// rtl/core_if_xif/Core.v, but with XIF = 0 (no CV-X-IF coprocessor, custom-0 / 0x2B is rejected as
// a NOP) and no matrix_xif_adapter / matrix_core_v2. Same module name and ports as
// rtl/core_matrix_xif/core_matrix_xif.sv, so rv32if_xif_soc.v is used unchanged.
// The matrix outputs are tied off: the SoC reads them as 0 and never sees matrix_done.
// Selected by the 7th tclarg of fpga/soc_xif/tcl/build_soc_xif.tcl (variant = cpu_only).
module core_matrix_xif (
    input  wire        clk,
    input  wire        rst,
    input  wire        data_mem_valid,
    input  wire        instruc_mem_valid,
    input  wire [31:0] instruction,
    input  wire [31:0] load_data_in,

    output wire        load_signal,
    output wire        instruction_mem_we_re,
    output wire        instruction_mem_request,
    output wire        data_mem_we_re,
    output wire        data_mem_request,
    output wire [3:0]  mask_singal,
    output wire [3:0]  instruc_mask_singal,
    output wire [31:0] store_data_out,
    output wire [31:0] alu_out_address,
    output wire [31:0] pc_address,

    input  wire        matrix_host_reg_we,
    input  wire [2:0]  matrix_host_reg_id,
    input  wire [2:0]  matrix_host_reg_row_idx,
    input  wire [2:0]  matrix_host_reg_beat_idx,
    input  wire [31:0] matrix_host_reg_wdata,
    input  wire [2:0]  matrix_host_read_id,
    input  wire [2:0]  matrix_host_read_row,
    input  wire [2:0]  matrix_host_read_beat,
    output wire [31:0] matrix_host_reg_rdata,
    output wire [31:0] matrix_debug_mtilem,
    output wire [31:0] matrix_debug_mtilen,
    output wire [31:0] matrix_debug_mtilek,
    output wire        matrix_busy,
    output wire        matrix_done,

    output wire        halt_hint,
    output wire        xif_idle
);
    core #(.XIF(0)) u_core (
        .clk(clk),
        .rst(rst),
        .data_mem_valid(data_mem_valid),
        .instruc_mem_valid(instruc_mem_valid),
        .instruction(instruction),
        .load_data_in(load_data_in),
        .load_signal(load_signal),
        .instruction_mem_we_re(instruction_mem_we_re),
        .instruction_mem_request(instruction_mem_request),
        .data_mem_we_re(data_mem_we_re),
        .data_mem_request(data_mem_request),
        .mask_singal(mask_singal),
        .instruc_mask_singal(instruc_mask_singal),
        .store_data_out(store_data_out),
        .alu_out_address(alu_out_address),
        .pc_address(pc_address),

        .xif_issue_valid(),
        .xif_issue_ready(1'b0),
        .xif_issue_instr(),
        .xif_issue_id(),
        .xif_issue_accept(1'b0),
        .xif_register_rs1(),
        .xif_register_rs2(),
        .xif_register_rs_valid(),
        .xif_commit_valid(),
        .xif_commit_kill(),
        .xif_mem_valid(1'b0),
        .xif_mem_ready(),
        .xif_mem_addr(32'b0),
        .xif_mem_we(1'b0),
        .xif_mem_be(4'b0),
        .xif_mem_wdata(32'b0),
        .xif_mem_result_valid(),
        .xif_mem_result_rdata(),
        .xif_result_valid(1'b0),
        .xif_result_ready(),
        .xif_result_data(32'b0),
        .xif_result_we(1'b0),

        .halt_hint(halt_hint)
    );

    assign matrix_host_reg_rdata = 32'b0;
    assign matrix_debug_mtilem   = 32'b0;
    assign matrix_debug_mtilen   = 32'b0;
    assign matrix_debug_mtilek   = 32'b0;
    assign matrix_busy           = 1'b0;
    assign matrix_done           = 1'b0;
    assign xif_idle              = 1'b1;
endmodule
