module matrix_regfile
    import matrix_cfg_pkg::*;
#(
    parameter int MATRIX_DIM = ROWNUM,
    parameter int BEATS_PER_ROW = TR_BEATS,       // Tile row beats: TRLEN / 32
    parameter int ACC_BEATS_PER_ROW = ACC_BEATS,  // Acc row beats: ARLEN / 32
    // Giá trị cấu hình mẫu cho xmisa: Hỗ trợ INT8 (mmi8i32) và FP16 (mmf16f16)
    parameter logic [31:0] ISA_FEATURE = 32'h0000_0002,
    localparam int RF_ROW_W  = idx_w(MATRIX_DIM),
    localparam int RF_BEAT_W = idx_w(max2(BEATS_PER_ROW, ACC_BEATS_PER_ROW)),
    localparam int ROW_BEATS = max2(BEATS_PER_ROW, ACC_BEATS_PER_ROW)
)(
    input  logic clk,
    input  logic resetn,

    // =========================================================================
    // 1. Giao tiếp dữ liệu ma trận (host/load-store + compute units truy cập)
    // =========================================================================
    input  logic                  reg_we,
    input  logic [REG_ID_W-1:0]   reg_id,       // 0-3: Tile (tr0-tr3), 4-7: Acc (acc0-acc3)
    input  logic [RF_ROW_W-1:0]   reg_row_idx,
    input  logic [RF_BEAT_W-1:0]  reg_beat_idx,
    input  logic [31:0]           reg_wdata,

    input  logic [REG_ID_W-1:0]   host_read_id,
    input  logic [RF_ROW_W-1:0]   host_read_row,
    input  logic [RF_BEAT_W-1:0]  host_read_beat,
    output logic [31:0]           reg_rdata,

    // MAC/EW/MISC read ports
    input  logic [REG_ID_W-1:0]   mac_read_id_A,
    input  logic [RF_ROW_W-1:0]   mac_read_row_A,
    input  logic [RF_BEAT_W-1:0]  mac_read_beat_A,
    output logic [31:0]           reg_mac_rdata_A,

    input  logic [REG_ID_W-1:0]   mac_read_id_B,
    input  logic [RF_ROW_W-1:0]   mac_read_row_B,
    input  logic [RF_BEAT_W-1:0]  mac_read_beat_B,
    output logic [31:0]           reg_mac_rdata_B,

    input  logic [REG_ID_W-1:0]   mac_read_id_C,
    input  logic [RF_ROW_W-1:0]   mac_read_row_C,
    input  logic [RF_BEAT_W-1:0]  mac_read_beat_C,
    output logic [31:0]           reg_mac_rdata_C,

    // Systolic MAC boundary read ports: one word per register row, each row
    // with its own beat. Packed order is {row(MATRIX_DIM-1), ..., row1, row0}.
    input  logic [REG_ID_W-1:0]             mac_vec_read_id_A,
    input  logic [MATRIX_DIM*RF_BEAT_W-1:0] mac_vec_read_beats_A,
    output logic [MATRIX_DIM*32-1:0]        reg_mac_vec_rdata_A,

    input  logic [REG_ID_W-1:0]             mac_vec_read_id_B,
    input  logic [MATRIX_DIM*RF_BEAT_W-1:0] mac_vec_read_beats_B,
    output logic [MATRIX_DIM*32-1:0]        reg_mac_vec_rdata_B,

    // Row ports (FP32 MAC): one whole register row per cycle, beat b in bits [b*32 +: 32].
    // A tile row holds BEATS_PER_ROW words, an accumulator row ACC_BEATS_PER_ROW; the words
    // past the row read as 0 and are not written. The row write keeps every beat whose
    // row_wr_mask bit is 0; the word port (reg_we) wins on a word written by both.
    input  logic [REG_ID_W-1:0]      row_read_id_A,
    input  logic [RF_ROW_W-1:0]      row_read_row_A,
    output logic [ROW_BEATS*32-1:0]  reg_row_rdata_A,
    input  logic [REG_ID_W-1:0]      row_read_id_B,
    input  logic [RF_ROW_W-1:0]      row_read_row_B,
    output logic [ROW_BEATS*32-1:0]  reg_row_rdata_B,
    input  logic [REG_ID_W-1:0]      row_read_id_C,
    input  logic [RF_ROW_W-1:0]      row_read_row_C,
    output logic [ROW_BEATS*32-1:0]  reg_row_rdata_C,

    input  logic                     row_we,
    input  logic [REG_ID_W-1:0]      row_wr_id,
    input  logic [RF_ROW_W-1:0]      row_wr_row,
    input  logic [ROW_BEATS-1:0]     row_wr_mask,
    input  logic [ROW_BEATS*32-1:0]  row_wr_data,

    // =========================================================================
    // 2. Giao tiếp điều khiển CSR (CPU matrix issue truy cập)
    // =========================================================================
    input  logic        csr_we,
    input  logic [11:0] csr_addr,     // Địa chỉ 12-bit chuẩn của RISC-V CSR
    input  logic [31:0] csr_wdata,
    output logic [31:0] csr_rdata,

    // =========================================================================
    // 3. Tín hiệu cấu hình xuất ra cho các module khác (load/store, MAC, EW, MISC)
    // =========================================================================
    output logic [31:0] out_mtilem,
    output logic [31:0] out_mtilen,
    output logic [31:0] out_mtilek,
    output logic        out_xmsat,    // Cờ bão hòa
    output logic [2:0]  out_xmfrm,    // Chế độ làm tròn số thực
    output logic        out_xmsaten   // Bật/tắt chế độ bão hòa
);

    // =========================================================================
    // LÕI LƯU TRỮ MA TRẬN (Architectural Matrix Registers)
    // =========================================================================
    // Split bank:
    //   tr_regs  -> tr0-tr3, row width = BEATS_PER_ROW * 32 = TRLEN
    //   acc_regs -> acc0-acc3, row width = ACC_BEATS_PER_ROW * 32 = ARLEN
    // reg_id[2] selects bank: 0 = tile, 1 = accumulator.
    // reg_id[1:0] selects index inside the bank.
    //
    // Physical storage is one 32-bit word per beat. Keeping beat as a real
    // array dimension avoids dynamic part-select races in simulation and maps
    // directly to the logical access pattern: register -> row -> beat.
    logic [31:0] tr_regs  [0:NUM_TILE_REGS-1][0:MATRIX_DIM-1][0:BEATS_PER_ROW-1];
    logic [31:0] acc_regs [0:NUM_ACC_REGS-1][0:MATRIX_DIM-1][0:ACC_BEATS_PER_ROW-1];

    logic                       wr_is_acc;
    logic [REG_ID_W-2:0]        wr_idx;
    logic                       wr_tr_valid;
    logic                       wr_acc_valid;
    logic [NUM_TILE_REGS-1:0]   tr_wen_oh;
    logic [NUM_ACC_REGS-1:0]    acc_wen_oh;

    assign wr_is_acc = reg_id[REG_ID_W-1];
    assign wr_idx    = reg_id[REG_ID_W-2:0];

    assign wr_tr_valid  = reg_we && !wr_is_acc &&
                          (reg_row_idx < MATRIX_DIM) &&
                          (reg_beat_idx < BEATS_PER_ROW);

    assign wr_acc_valid = reg_we && wr_is_acc &&
                          (reg_row_idx < MATRIX_DIM) &&
                          (reg_beat_idx < ACC_BEATS_PER_ROW);

    assign tr_wen_oh  = wr_tr_valid  ? (NUM_TILE_REGS'(1) << wr_idx) : '0;
    assign acc_wen_oh = wr_acc_valid ? (NUM_ACC_REGS'(1)  << wr_idx) : '0;

    always_ff @(posedge clk) begin
        if (!resetn) begin
            for (int i = 0; i < NUM_TILE_REGS; i++) begin
                for (int r = 0; r < MATRIX_DIM; r++) begin
                    for (int b = 0; b < BEATS_PER_ROW; b++) begin
                        tr_regs[i][r][b] <= 32'b0;
                    end
                end
            end
            for (int i = 0; i < NUM_ACC_REGS; i++) begin
                for (int r = 0; r < MATRIX_DIM; r++) begin
                    for (int b = 0; b < ACC_BEATS_PER_ROW; b++) begin
                        acc_regs[i][r][b] <= 32'b0;
                    end
                end
            end
        end else begin
            // Row port first: the word port below overrides it on the same word.
            if (row_we && (row_wr_row < MATRIX_DIM)) begin
                for (int i = 0; i < NUM_TILE_REGS; i++) begin
                    if (!row_wr_id[REG_ID_W-1] && (row_wr_id[REG_ID_W-2:0] == i)) begin
                        for (int b = 0; b < BEATS_PER_ROW; b++) begin
                            if (row_wr_mask[b]) tr_regs[i][row_wr_row][b] <= row_wr_data[b*32 +: 32];
                        end
                    end
                end
                for (int i = 0; i < NUM_ACC_REGS; i++) begin
                    if (row_wr_id[REG_ID_W-1] && (row_wr_id[REG_ID_W-2:0] == i)) begin
                        for (int b = 0; b < ACC_BEATS_PER_ROW; b++) begin
                            if (row_wr_mask[b]) acc_regs[i][row_wr_row][b] <= row_wr_data[b*32 +: 32];
                        end
                    end
                end
            end
            for (int i = 0; i < NUM_TILE_REGS; i++) begin
                if (tr_wen_oh[i]) begin
                    tr_regs[i][reg_row_idx][reg_beat_idx] <= reg_wdata;
                end
            end
            for (int i = 0; i < NUM_ACC_REGS; i++) begin
                if (acc_wen_oh[i]) begin
                    acc_regs[i][reg_row_idx][reg_beat_idx] <= reg_wdata;
                end
            end
        end
    end

    function automatic logic [31:0] read_word(
        input logic [REG_ID_W-1:0]  id,
        input logic [RF_ROW_W-1:0]  row,
        input logic [RF_BEAT_W-1:0] beat
    );
        begin
            read_word = 32'b0;

            if (!id[REG_ID_W-1]) begin
                if ((row < MATRIX_DIM) && (beat < BEATS_PER_ROW)) begin
                    read_word = tr_regs[id[REG_ID_W-2:0]][row][beat];
                end
            end else begin
                if ((row < MATRIX_DIM) && (beat < ACC_BEATS_PER_ROW)) begin
                    read_word = acc_regs[id[REG_ID_W-2:0]][row][beat];
                end
            end
        end
    endfunction

    // Row reads as continuous assigns with direct array selects. (Reading the accumulator
    // bank through read_word() from these processes made Icarus 12 loop at one time step.)
    generate
        for (genvar b = 0; b < ROW_BEATS; b++) begin: ROW_RD
            if (b < BEATS_PER_ROW && b < ACC_BEATS_PER_ROW) begin: BOTH
                assign reg_row_rdata_A[b*32 +: 32] = (row_read_row_A >= MATRIX_DIM) ? 32'b0 :
                    row_read_id_A[REG_ID_W-1] ? acc_regs[row_read_id_A[REG_ID_W-2:0]][row_read_row_A][b]
                                              : tr_regs[row_read_id_A[REG_ID_W-2:0]][row_read_row_A][b];
                assign reg_row_rdata_B[b*32 +: 32] = (row_read_row_B >= MATRIX_DIM) ? 32'b0 :
                    row_read_id_B[REG_ID_W-1] ? acc_regs[row_read_id_B[REG_ID_W-2:0]][row_read_row_B][b]
                                              : tr_regs[row_read_id_B[REG_ID_W-2:0]][row_read_row_B][b];
                assign reg_row_rdata_C[b*32 +: 32] = (row_read_row_C >= MATRIX_DIM) ? 32'b0 :
                    row_read_id_C[REG_ID_W-1] ? acc_regs[row_read_id_C[REG_ID_W-2:0]][row_read_row_C][b]
                                              : tr_regs[row_read_id_C[REG_ID_W-2:0]][row_read_row_C][b];
            end else if (b < BEATS_PER_ROW) begin: TR_ONLY
                assign reg_row_rdata_A[b*32 +: 32] = (row_read_row_A >= MATRIX_DIM || row_read_id_A[REG_ID_W-1]) ? 32'b0 :
                    tr_regs[row_read_id_A[REG_ID_W-2:0]][row_read_row_A][b];
                assign reg_row_rdata_B[b*32 +: 32] = (row_read_row_B >= MATRIX_DIM || row_read_id_B[REG_ID_W-1]) ? 32'b0 :
                    tr_regs[row_read_id_B[REG_ID_W-2:0]][row_read_row_B][b];
                assign reg_row_rdata_C[b*32 +: 32] = (row_read_row_C >= MATRIX_DIM || row_read_id_C[REG_ID_W-1]) ? 32'b0 :
                    tr_regs[row_read_id_C[REG_ID_W-2:0]][row_read_row_C][b];
            end else begin: ACC_ONLY
                assign reg_row_rdata_A[b*32 +: 32] = (row_read_row_A >= MATRIX_DIM || !row_read_id_A[REG_ID_W-1]) ? 32'b0 :
                    acc_regs[row_read_id_A[REG_ID_W-2:0]][row_read_row_A][b];
                assign reg_row_rdata_B[b*32 +: 32] = (row_read_row_B >= MATRIX_DIM || !row_read_id_B[REG_ID_W-1]) ? 32'b0 :
                    acc_regs[row_read_id_B[REG_ID_W-2:0]][row_read_row_B][b];
                assign reg_row_rdata_C[b*32 +: 32] = (row_read_row_C >= MATRIX_DIM || !row_read_id_C[REG_ID_W-1]) ? 32'b0 :
                    acc_regs[row_read_id_C[REG_ID_W-2:0]][row_read_row_C][b];
            end
        end
    endgenerate

    always_comb begin
        reg_rdata       = read_word(host_read_id, host_read_row, host_read_beat);
        reg_mac_rdata_A = read_word(mac_read_id_A, mac_read_row_A, mac_read_beat_A);
        reg_mac_rdata_B = read_word(mac_read_id_B, mac_read_row_B, mac_read_beat_B);
        reg_mac_rdata_C = read_word(mac_read_id_C, mac_read_row_C, mac_read_beat_C);

        for (int r = 0; r < MATRIX_DIM; r++) begin
            reg_mac_vec_rdata_A[r*32 +: 32] =
                read_word(mac_vec_read_id_A, RF_ROW_W'(r),
                          mac_vec_read_beats_A[r*RF_BEAT_W +: RF_BEAT_W]);
            reg_mac_vec_rdata_B[r*32 +: 32] =
                read_word(mac_vec_read_id_B, RF_ROW_W'(r),
                          mac_vec_read_beats_B[r*RF_BEAT_W +: RF_BEAT_W]);
        end
    end


    // =========================================================================
    // LÕI LƯU TRỮ CSR (Control and Status Registers)
    // =========================================================================
    logic [31:0] csr_mtilem;
    logic [31:0] csr_mtilen;
    logic [31:0] csr_mtilek;

    // Các cờ và chế độ hoạt động (Tách ra từ xmcsr)
    logic [4:0]  csr_xmfflags;
    logic [2:0]  csr_xmfrm;
    logic        csr_xmsat;
    logic        csr_xmsaten;

    assign out_mtilem  = csr_mtilem;
    assign out_mtilen  = csr_mtilen;
    assign out_mtilek  = csr_mtilek;
    assign out_xmsat   = csr_xmsat;
    assign out_xmfrm   = csr_xmfrm;
    assign out_xmsaten = csr_xmsaten;

    always_ff @(posedge clk) begin
        if (!resetn) begin
            csr_mtilem   <= 32'b0;
            csr_mtilen   <= 32'b0;
            csr_mtilek   <= 32'b0;
            csr_xmfflags <= 5'b0;
            csr_xmfrm    <= 3'b0;
            csr_xmsat    <= 1'b0;
            csr_xmsaten  <= 1'b0;
        end else if (csr_we) begin
            case (csr_addr)
                12'h802: begin // Ghi toàn bộ xmcsr
                    csr_xmsaten  <= csr_wdata[11];
                    csr_xmfrm    <= csr_wdata[10:8];
                    csr_xmfflags <= csr_wdata[7:3];
                    csr_xmsat    <= csr_wdata[2];
                end
                12'h803: csr_mtilem   <= csr_wdata;
                12'h804: csr_mtilen   <= csr_wdata;
                12'h805: csr_mtilek   <= csr_wdata;
                12'h807: csr_xmsat    <= csr_wdata[0];
                12'h808: csr_xmfflags <= csr_wdata[4:0];
                12'h809: csr_xmfrm    <= csr_wdata[2:0];
                12'h80A: csr_xmsaten  <= csr_wdata[0];
                default: ;
            endcase
        end
    end

    always_comb begin
        case (csr_addr)
            12'h802: csr_rdata = {20'b0, csr_xmsaten, csr_xmfrm, csr_xmfflags, csr_xmsat, 2'b0};
            12'h803: csr_rdata = csr_mtilem;
            12'h804: csr_rdata = csr_mtilen;
            12'h805: csr_rdata = csr_mtilek;
            12'h807: csr_rdata = {31'b0, csr_xmsat};
            12'h808: csr_rdata = {27'b0, csr_xmfflags};
            12'h809: csr_rdata = {29'b0, csr_xmfrm};
            12'h80A: csr_rdata = {31'b0, csr_xmsaten};

            // Các thanh ghi Read-Only (Hardware Info)
            12'hCC0: csr_rdata = ISA_FEATURE;                       // xmisa
            12'hCC1: csr_rdata = MATRIX_DIM * BEATS_PER_ROW * 4;     // xtlenb
            12'hCC2: csr_rdata = BEATS_PER_ROW * 4;                  // xtrlenb
            12'hCC3: csr_rdata = MATRIX_DIM * ACC_BEATS_PER_ROW * 4; // xalenb
            default: csr_rdata = 32'b0;
        endcase
    end

endmodule
