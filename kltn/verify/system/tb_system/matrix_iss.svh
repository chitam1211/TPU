// =============================================================================
// matrix_iss.svh
// -----------------------------------------------------------------------------
// Mini ISS (Instruction Set Simulator) bang SystemVerilog cho testbench he thong.
// Duoc `include ben trong module tb_system. Mo hinh:
//   - 32 GPR (x0 = 0), bo nho du lieu 256 word (1 KB, dia chi wrap theo [9:2])
//   - 8 thanh ghi ma tran (tr0-3, acc0-3) x 4 hang x 4 word, CSR mtilem/n/k
//   - Lenh scalar RV32I dung trong chuong trinh: lui, addi, slli, xori, ori, andi,
//     add, sub, xor, or, and, sw, lw
//   - Toan bo 58 lenh ma tran ma RTL ho tro
// Ngu nghia ma tran giong reference cua cac testbench tung lenh (tb_matrix_pkg).
// Voi vung dac ta de "agnostic" (ngoai tile, byte le cua word load), ISS chon
// hanh vi giu nguyen / nap ca word -> chuong trinh he thong chi dung shape hop le.
// =============================================================================

logic [31:0] iss_x   [0:31];
logic [31:0] iss_mem [0:255];
logic [31:0] iss_rf  [0:7][0:3][0:3];
logic [31:0] iss_m, iss_n, iss_k;   // CSR giu nguyen gia tri ghi vao (proposal: khong clamp)

task automatic iss_reset();
    for (int i = 0; i < 32; i++) iss_x[i] = 32'h0;
    for (int i = 0; i < 256; i++) iss_mem[i] = 32'h0;
    for (int r = 0; r < 8; r++)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) iss_rf[r][i][j] = 32'h0;
    iss_m = 0; iss_n = 0; iss_k = 0;
endtask

// --------------------------------------------------------------------------
// Thuc thi 1 lenh ma tran. wb_* = ghi nguoc GPR (chi mmovw.x.m)
// --------------------------------------------------------------------------
task automatic iss_matrix(input logic [31:0] insn, output bit wb_we,
                          output logic [4:0] wb_rd, output logic [31:0] wb_data);
    logic [3:0] f4;  logic [1:0] uop, ss, ds;  logic [2:0] ctrl, ms1, ms2, md, f3;
    logic [31:0] rs1v, rs2v, v, a, acc;
    logic [31:0] tmp [0:3][0:3];
    logic [36:0] r;
    int rows, cols, esz, rbytes, beats, base, stride, tgt, addr, s, k, si, sj;
    bit a_uns, b_uns;

    f4 = insn[31:28]; uop = insn[27:26]; ctrl = insn[25:23]; ms2 = insn[22:20];
    ss = insn[19:18]; ms1 = insn[17:15]; f3 = insn[14:12]; ds = insn[11:10]; md = insn[9:7];
    rs1v = iss_x[insn[19:15]];
    rs2v = iss_x[insn[24:20]];
    wb_we = 0; wb_rd = 0; wb_data = 0;

    if (f3 == 3'b000 && uop == 2'b00) begin
        // ---------------- CONFIG ----------------
        v = insn[25] ? rs1v : {22'b0, insn[24:15]};
        case (f4)
            4'b0001: iss_k = v;
            4'b0010: iss_m = v;
            4'b0011: iss_n = v;
            default: ;                                   // mrelease: khong doi trang thai
        endcase
    end else if (f3 == 3'b000 && uop == 2'b01) begin
        // ---------------- LOAD / STORE ----------------
        rows = (f4 == 4'b0001) ? iss_n : iss_m;           // B: N hang, A/C: M hang
        cols = (f4 == 4'b0010) ? iss_n : iss_k;           // C: N cot, A/B: K cot
        esz  = (ds == 2'b00) ? 1 : 4;
        rbytes = (cols * esz > 16) ? 16 : cols * esz;
        beats  = (rbytes + 3) / 4;
        tgt  = (f4 == 4'b0010) ? (4 + md[1:0]) : md[1:0];
        base = rs1v; stride = rs2v;
        // Tile vuot gioi han -> illegal (proposal 5.3): khong truyen du lieu
        if (((f4 == 4'b0001) ? iss_n : iss_m) > 4 ||
            ((f4 == 4'b0010) ? iss_n : iss_k) > 16 / esz) rows = 0;
        for (int rr = 0; rr < rows; rr++) begin
            if (!insn[25]) begin
                for (int w = 0; w < beats; w++)            // load: nap ca word (giong RTL)
                    iss_rf[tgt][rr][w] = iss_mem[((base + rr * stride + 4 * w) >> 2) & 255];
            end else begin
                for (int b = 0; b < rbytes; b++) begin       // store: chi ghi byte trong tile
                    addr = base + rr * stride + b;
                    iss_mem[(addr >> 2) & 255][8 * (addr % 4) +: 8] = iss_rf[tgt][rr][b / 4][8 * (b % 4) +: 8];
                end
            end
        end
    end else if (f3 == 3'b000 && uop == 2'b10) begin
        // ---------------- MATMUL ----------------
        if (iss_m > 4 || iss_n > 4) begin
            // tile vuot gioi han -> illegal (proposal 5.2): khong ghi C
        end else if (f4 == 4'b0001 && iss_k > 16) begin
            // K > 16: illegal -> no-op
        end else if (f4 == 4'b0001) begin                  // integer int8 -> int32
            a_uns = (ctrl == 3'b000) || (ctrl == 3'b001);
            b_uns = (ctrl == 3'b000) || (ctrl == 3'b010);
            for (int i = 0; i < iss_m; i++)
                for (int j = 0; j < iss_n; j++) begin
                    acc = iss_rf[4 + md[1:0]][i][j];
                    for (k = 0; k < iss_k; k++)
                        acc = acc + ext8(iss_rf[ms1[1:0]][i][k / 4], k % 4, a_uns) *
                                    ext8(iss_rf[ms2[1:0]][j][k / 4], k % 4, b_uns);
                    iss_rf[4 + md[1:0]][i][j] = acc;
                end
        end else if (iss_k <= 4) begin                     // mfmacc.s (K > 4: illegal -> no-op)
            for (int i = 0; i < iss_m; i++)
                for (int j = 0; j < iss_n; j++) begin
                    acc = iss_rf[4 + md[1:0]][i][j];
                    for (int t = 0; t < 4; t++) begin      // thu tu cong cua mang DiP
                        k = (j + t) % 4;
                        if (k < iss_k) begin
                            r = ref_fma32(iss_rf[ms1[1:0]][i][k], iss_rf[ms2[1:0]][j][k], acc);
                            acc = r[31:0];
                        end
                    end
                    iss_rf[4 + md[1:0]][i][j] = acc;
                end
        end
    end else if (f3 == 3'b000 && uop == 2'b11) begin
        // ---------------- MISC ----------------
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) tmp[i][j] = iss_rf[ms1][i][j];
        case (f4)
            4'b0000: for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) iss_rf[md][i][j] = 0;   // mzero
            4'b0001: for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) iss_rf[md][i][j] = tmp[i][j]; // mmov.mm
            4'b0010: begin                                                                    // mmovw.x.m
                wb_we = (insn[11:7] != 0); wb_rd = insn[11:7];
                wb_data = iss_rf[ms2][rs1v[3:0] / 4][rs1v[3:0] % 4];
            end
            4'b0011: begin
                if (insn[25]) iss_rf[md][rs1v[3:0] / 4][rs1v[3:0] % 4] = rs2v;                // mmovw.m.x
                else for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) iss_rf[md][i][j] = rs2v; // mdupw.m.x
            end
            4'b0101, 4'b0110, 4'b0111, 4'b1000: begin                                          // slide
                s = ctrl % 4;
                for (int i = 0; i < 4; i++)
                    for (int j = 0; j < 4; j++) begin
                        si = i; sj = j;
                        if (f4 == 4'b0101) si = i + s;
                        if (f4 == 4'b0110) si = i - s;
                        if (f4 == 4'b0111) sj = j + s;
                        if (f4 == 4'b1000) sj = j - s;
                        iss_rf[md][i][j] = (si >= 0 && si < 4 && sj >= 0 && sj < 4) ? tmp[si][sj] : 32'h0;
                    end
            end
            default: ;
        endcase
    end else if (f3 == 3'b001) begin
        // ---------------- ELEMENT-WISE ----------------
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                a = (ctrl == 3'b111) ? iss_rf[ms1][i][j] : iss_rf[ms1][ctrl % 4][j]; // imm3: log2(ROWNUM) bit
                if (uop == 2'b01) tmp[i][j] = ref_ew_int(f4, a, iss_rf[ms2][i][j]);
                else begin
                    case (f4)
                        4'd0: r = ref_fadd(iss_rf[ms2][i][j], a);
                        4'd1: r = ref_fsub(iss_rf[ms2][i][j], a);
                        4'd2: r = ref_fmul(iss_rf[ms2][i][j], a);
                        4'd3: r = ref_fminmax(iss_rf[ms2][i][j], a, 1'b1);
                        default: r = ref_fminmax(iss_rf[ms2][i][j], a, 1'b0);
                    endcase
                    tmp[i][j] = r[31:0];
                end
            end
        if (iss_m <= 4 && iss_n <= 4)                      // vuot gioi han: illegal (proposal 5.5)
            for (int i = 0; i < iss_m; i++)
                for (int j = 0; j < iss_n; j++) iss_rf[md][i][j] = tmp[i][j];
    end
endtask

// --------------------------------------------------------------------------
// Thuc thi 1 lenh scalar RV32I. wb_* = ghi GPR (rd != 0)
// --------------------------------------------------------------------------
task automatic iss_scalar(input logic [31:0] insn, output bit wb_we,
                          output logic [4:0] wb_rd, output logic [31:0] wb_data);
    logic [31:0] a, b, imm_i, imm_s, res;
    logic [4:0] rd;
    a = iss_x[insn[19:15]]; b = iss_x[insn[24:20]]; rd = insn[11:7];
    imm_i = {{20{insn[31]}}, insn[31:20]};
    imm_s = {{20{insn[31]}}, insn[31:25], insn[11:7]};
    wb_we = 0; wb_rd = rd; wb_data = 0; res = 0;
    case (insn[6:0])
        7'b0110111: begin res = {insn[31:12], 12'b0}; wb_we = 1; end                  // lui
        7'b0010011: begin                                                             // OP-IMM
            wb_we = 1;
            case (insn[14:12])
                3'b000: res = a + imm_i;                                              // addi
                3'b001: res = a << insn[24:20];                                       // slli
                3'b100: res = a ^ imm_i;                                              // xori
                3'b110: res = a | imm_i;                                              // ori
                3'b111: res = a & imm_i;                                              // andi
                default: wb_we = 0;
            endcase
        end
        7'b0110011: begin                                                             // OP
            wb_we = 1;
            case ({insn[30], insn[14:12]})
                4'b0000: res = a + b;   4'b1000: res = a - b;
                4'b0100: res = a ^ b;   4'b0110: res = a | b;   4'b0111: res = a & b;
                default: wb_we = 0;
            endcase
        end
        7'b0100011: iss_mem[((a + imm_s) >> 2) & 255] = b;                            // sw
        7'b0000011: begin res = iss_mem[((a + imm_i) >> 2) & 255]; wb_we = 1; end     // lw
        default: ;
    endcase
    if (rd == 0) wb_we = 0;
    if (wb_we) begin iss_x[rd] = res; wb_data = res; end
endtask
