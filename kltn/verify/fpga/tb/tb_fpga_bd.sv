`timescale 1ns / 1ps
// =============================================================================
// tb_fpga_bd: chay cac job cua Verify/fpga tren DUNG block design cua board (system_wrapper do
// kltn/fpga/soc_xif/tcl/build_soc_xif.tcl tao, che do "bd"), mo phong bang Vivado xsim:
//
//   PS = Zynq UltraScale+ VIP (system_i/ps) --M_AXI_HPM0_FPD 32 bit--> SmartConnect --+--> rvm (rv32if_xif_soc)
//                                                                                     +--> AXI BRAM Controller -> BMG (IMEM)
//                                                                                     +--> AXI BRAM Controller -> BMG (DMEM)
//   pl_clk0 (99.999 MHz, cua VIP), pl_resetn0 -> proc_sys_reset, rvm/irq -> pl_ps_irq0[0] cua PS.
//
// Khac tb_fpga_soc.sv (Icarus, SoC + mo hinh BRAM, PS doc / ghi BRAM bang backdoor): o day MOI thao tac
// cua PS di qua AXI nhu tren board - nap chuong trinh (burst 128 byte + doc lai), doc ket qua DMEM, ghi
// byte / halfword (WSTRB), thanh ghi qua SmartConnect; cho ket thuc bang chan pl_ps_irq0 cua PS.
//
//   +jobs=<file>   moi dong: <ten> <file job>; job = cung dinh dang voi tb_fpga_soc.sv (tools/build_fpga.py
//                  step_line): image / imem / dmem_file / max_cycles / run / wait_done / w / r / dmem /
//                  waitpc / waitcyc / read_regs / read_mreg / read_dmem / stop / fill / verify / wmem / rmem /
//                  irq / poll_irqst / clock (bo qua: chi board)
// Ra: "BD_JOB <ten>", cac dong "RO ..." nhu tb_fpga_soc.sv, "CT_JOB_END"; cuoi cung "BD_ALL_END".
// Cac job chay noi tiep trong 1 lan mo phong, khong reset giua cac job (nhu fpga_run.py tren board).
// =============================================================================
`define PS dut.system_i.ps.inst

module tb_fpga_bd;
    localparam logic [31:0] REG = 32'hA000_0000, IMEM_PS = 32'hA001_0000, DMEM_PS = 32'hA002_0000;
    localparam int IMEM_WORDS = 4096, DMEM_WORDS = 16384;
    localparam logic [11:0] CTRL = 12'h000, STATUS = 12'h004, CYCLES = 12'h008, PC = 12'h00C,
                            MTILEM = 12'h010, MTILEN = 12'h014, MTILEK = 12'h018, MDONE = 12'h01C,
                            MSEL = 12'h020, MDATA = 12'h024, IRQ_EN = 12'h02C, IRQ_STATUS = 12'h030,
                            EXIT_CODE = 12'h034, MAXC = 12'h038;

    system_wrapper dut ();

    wire clk = dut.system_i.ps_pl_clk0;
    wire irq_ps = `PS.PLPSIRQ0[0];              // chan irq nhin tu PS (pl_ps_irq0[0])

    // ---------------- truy cap AXI qua PS VIP ----------------
    logic [1023:0] wbuf, rbuf;
    logic [7:0]    resp;
    int            n_err = 0;

    task automatic chk_resp(input string what, input logic [31:0] a);
        if (resp !== 0) begin
            $display("CT_ERROR AXI %s 0x%08h: response 0x%0h", what, a, resp);
            n_err++;
        end
    endtask

    task automatic reg_wr(input logic [11:0] off, input logic [31:0] d);
        wbuf = '0; wbuf[31:0] = d;
        `PS.write_data(REG + off, 4, wbuf, resp);
        chk_resp("ghi", REG + off);
    endtask

    task automatic reg_rd(input logic [11:0] off, output logic [31:0] d);
        `PS.read_data(REG + off, 4, rbuf, resp);
        chk_resp("doc", REG + off);
        d = rbuf[31:0];
    endtask

    function automatic logic [31:0] base_of(input string sp);
        return (sp == "i") ? IMEM_PS : DMEM_PS;
    endfunction

    // ghi / doc n word lien tiep tu dia chi PS a (word aligned), chia theo khoi 128 byte (khong vuot 4 KB)
    logic [31:0] wordbuf [0:DMEM_WORDS-1];
    task automatic mem_wr_words(input logic [31:0] a, input int n);
        int i, k, chunk;
        for (i = 0; i < n; i += chunk) begin
            chunk = (128 - ((a + 4 * i) & 127)) / 4;
            if (chunk > n - i) chunk = n - i;
            wbuf = '0;
            for (k = 0; k < chunk; k++) wbuf[32 * k +: 32] = wordbuf[i + k];
            `PS.write_data(a + 4 * i, 4 * chunk, wbuf, resp);
            chk_resp("ghi bo nho", a + 4 * i);
        end
    endtask
    task automatic mem_rd_words(input logic [31:0] a, input int n);
        int i, k, chunk;
        for (i = 0; i < n; i += chunk) begin
            chunk = (128 - ((a + 4 * i) & 127)) / 4;
            if (chunk > n - i) chunk = n - i;
            `PS.read_data(a + 4 * i, 4 * chunk, rbuf, resp);
            chk_resp("doc bo nho", a + 4 * i);
            for (k = 0; k < chunk; k++) wordbuf[i + k] = rbuf[32 * k +: 32];
        end
    endtask

    // ---------------- nap chuong trinh (nhu soc_host.py load: ghi het, doc lai) ----------------
    logic [31:0] img [0:DMEM_WORDS-1];
    task automatic load_region(input logic [31:0] a, input int n);
        int bad;
        for (int i = 0; i < n; i++) wordbuf[i] = img[i];
        mem_wr_words(a, n);
        mem_rd_words(a, n);
        bad = 0;
        for (int i = 0; i < n; i++) if (wordbuf[i] !== img[i]) bad++;
        if (bad) begin
            $display("CT_ERROR nap 0x%08h: doc lai sai %0d word (duong AXI BRAM?)", a, bad);
            n_err++;
        end
    endtask
    task automatic load_file(input string f, input bit to_i, input bit to_d);
        for (int i = 0; i < DMEM_WORDS; i++) img[i] = 32'h0;
        $readmemh(f, img);
        reg_wr(CTRL, 0);
        if (to_i) load_region(IMEM_PS, IMEM_WORDS);
        if (to_d) load_region(DMEM_PS, DMEM_WORDS);
    endtask

    // ---------------- scenario soc_infra ----------------
    task automatic mem_pattern(input string sp, input string pat, input logic [31:0] seed, input bit verify,
                               input string tag);
        logic [31:0] x, w, base, first;
        int nw, nerr;
        nw = (sp == "i") ? IMEM_WORDS : DMEM_WORDS;
        base = base_of(sp);
        x = seed;
        if (verify) mem_rd_words(base, nw);
        nerr = 0; first = 0;
        for (int i = 0; i < nw; i++) begin
            if (pat == "addr")      w = base + 4 * i;
            else if (pat == "inv")  w = ~(base + 4 * i);
            else if (pat == "chk")  w = (i & 1) ? 32'hAAAA_AAAA : 32'h5555_5555;
            else if (pat == "chkn") w = (i & 1) ? 32'h5555_5555 : 32'hAAAA_AAAA;
            else begin x = x * 32'd1664525 + 32'd1013904223; w = x; end
            if (!verify) wordbuf[i] = w;
            else if (wordbuf[i] !== w) begin
                if (nerr == 0) first = 4 * i;
                nerr++;
            end
        end
        if (!verify) mem_wr_words(base, nw);
        else begin
            $display("RO host %s %08h", tag, nerr);
            if (nerr) $display("RO host %s_at %08h", tag, first);
        end
    endtask

    // ghi 1 / 2 / 4 byte: 1 beat 32 bit, WSTRB = cac lan byte cua dia chi (board: lenh strb / strh / str that)
    task automatic mem_write_sub(input string sp, input logic [31:0] off, input logic [31:0] val, input int nb);
        logic [31:0] a;
        logic [127:0] strb;
        a = base_of(sp) + (off & ~32'h3);
        wbuf = '0;
        wbuf[31:0] = (nb == 4) ? val : (val << (8 * (off & 3)));
        strb = '0;
        strb[3:0] = (nb == 4) ? 4'hF : (nb == 2 ? (4'h3 << (off & 3)) : (4'h1 << (off & 3)));
        `PS.write_burst_strb(a, 8'd0, 3'd2, 2'b01, 2'b00, 4'h0, 3'h0, wbuf, 1'b1, strb, 4, resp);
        chk_resp("ghi byte", a);
    endtask

    // ---------------- job ----------------
    int          fd, fl, max_cycles, guard, n, k1, nj;
    string       listfile, jobfile, jobname, cmd, s1, s2, s3, line, lline;
    logic [31:0] a1, a2, v;
    bit          ok;

    task automatic read_reg(input logic [11:0] off, input string name);
        logic [31:0] d;
        reg_rd(off, d);
        $display("RO reg %s %08h", name, d);
    endtask

    task automatic run_job(input string f);
        fd = $fopen(f, "r");
        if (fd == 0) begin
            $display("CT_ERROR khong mo duoc %s", f);
            return;
        end
        max_cycles = 3000000;
        while (!$feof(fd)) begin
            line = "";
            void'($fgets(line, fd));
            cmd = "";
            n = $sscanf(line, "%s", cmd);
            if (n < 1 || cmd.len() == 0 || cmd.substr(0, 0) == "#") begin
            end else if (cmd == "image" || cmd == "imem" || cmd == "dmem_file") begin
                void'($sscanf(line, "%s %s", cmd, s1));
                load_file(s1, cmd != "dmem_file", cmd != "imem");
            end else if (cmd == "max_cycles") begin
                void'($sscanf(line, "%s %d", cmd, max_cycles));
            end else if (cmd == "run") begin
                reg_wr(CTRL, 0);
                reg_wr(IRQ_EN, 3);
                reg_wr(MAXC, max_cycles);
                reg_wr(CTRL, 1);
            end else if (cmd == "wait_done") begin
                guard = 0;
                while (!irq_ps && guard < max_cycles + 10000) begin @(posedge clk); guard++; end
                reg_rd(IRQ_STATUS, v);
                $display("RO host irq_status %08h", irq_ps ? v : 32'h0);
                reg_wr(IRQ_STATUS, v);
            end else if (cmd == "w") begin
                void'($sscanf(line, "%s %h %h", cmd, a1, a2));
                reg_wr(a1[11:0], a2);
            end else if (cmd == "r") begin
                void'($sscanf(line, "%s %h %s", cmd, a1, s1));
                reg_rd(a1[11:0], v);
                $display("RO host %s %08h", s1, v);
            end else if (cmd == "dmem") begin
                void'($sscanf(line, "%s %h %h", cmd, a1, a2));
                wordbuf[0] = a2;
                mem_wr_words(DMEM_PS + (a1 & 32'hFFFC), 1);
            end else if (cmd == "waitpc") begin
                void'($sscanf(line, "%s %h %h", cmd, a1, a2));
                ok = 0;
                for (guard = 0; guard < 100000 && !ok; guard++) begin
                    reg_rd(PC, v);
                    ok = (v >= a1 && v <= a2);
                end
                $display("RO host waitpc_ok %08h", ok);
            end else if (cmd == "waitcyc") begin
                void'($sscanf(line, "%s %d", cmd, a1));
                ok = 0;
                for (guard = 0; guard < 1000000 && !ok; guard++) begin
                    reg_rd(CYCLES, v);
                    ok = (v >= a1);
                end
            end else if (cmd == "read_regs") begin
                read_reg(STATUS, "STATUS"); read_reg(CYCLES, "CYCLES"); read_reg(PC, "PC");
                read_reg(MTILEM, "MTILEM"); read_reg(MTILEN, "MTILEN"); read_reg(MTILEK, "MTILEK");
                read_reg(MDONE, "MDONE"); read_reg(EXIT_CODE, "EXIT"); read_reg(IRQ_STATUS, "IRQST");
                read_reg(CTRL, "CTRL");
            end else if (cmd == "read_mreg") begin
                for (int r = 0; r < 8; r++)
                    for (int i = 0; i < 4; i++)
                        for (int j = 0; j < 4; j++) begin
                            reg_wr(MSEL, (j << 16) | (i << 8) | r);
                            reg_rd(MDATA, v);
                            $display("RO mreg %0d %0d %0d %08h", r, i, j, v);
                        end
            end else if (cmd == "read_dmem") begin
                void'($sscanf(line, "%s %h %d", cmd, a1, a2));
                mem_rd_words(DMEM_PS + (a1 & 32'hFFFC), a2);
                for (int i = 0; i < a2; i++) $display("RO dmem %08h %08h", a1 + 4 * i, wordbuf[i]);
            end else if (cmd == "stop") begin
                reg_wr(CTRL, 0);
            end else if (cmd == "fill") begin
                void'($sscanf(line, "%s %s %s %h", cmd, s1, s2, a1));
                mem_pattern(s1, s2, a1, 0, "");
            end else if (cmd == "verify") begin
                void'($sscanf(line, "%s %s %s %h %s", cmd, s1, s2, a1, s3));
                mem_pattern(s1, s2, a1, 1, s3);
            end else if (cmd == "wmem") begin
                void'($sscanf(line, "%s %s %h %h %d", cmd, s1, a1, a2, k1));
                mem_write_sub(s1, a1, a2, k1);
            end else if (cmd == "rmem") begin
                void'($sscanf(line, "%s %s %h %s", cmd, s1, a1, s2));
                mem_rd_words(base_of(s1) + (a1 & 32'hFFFC), 1);
                $display("RO host %s %08h", s2, wordbuf[0]);
            end else if (cmd == "irq") begin
                void'($sscanf(line, "%s %s", cmd, s1));
                repeat (2) @(posedge clk);              // irq tu flip-flop: 1 chu ky sau lenh ghi
                $display("RO host %s %08h", s1, {31'b0, irq_ps});
            end else if (cmd == "poll_irqst") begin
                void'($sscanf(line, "%s %s", cmd, s1));
                v = 0;
                for (guard = 0; guard < max_cycles + 10000 && v == 0; guard++) reg_rd(IRQ_STATUS, v);
                $display("RO host %s %08h", s1, v);
            end else if (cmd == "clock") begin
                // chi board
            end else begin
                $display("CT_ERROR lenh job khong biet: %s", cmd);
            end
        end
        $fclose(fd);
    endtask

    initial begin
        if (!$value$plusargs("jobs=%s", listfile)) begin
            $display("CT_ERROR thieu +jobs=<file>");
            $finish;
        end
        `PS.set_debug_level_info(1'b0);
        `PS.set_stop_on_error(1'b0);
        // reset PS (POR) + pl_resetn0, nhu khi board khoi dong
        `PS.por_srstb_reset(1'b0);
        `PS.fpga_soft_reset(32'h1);
        #200;
        `PS.por_srstb_reset(1'b1);
        `PS.fpga_soft_reset(32'h0);
        repeat (50) @(posedge clk);
        fl = $fopen(listfile, "r");
        if (fl == 0) begin
            $display("CT_ERROR khong mo duoc %s", listfile);
            $finish;
        end
        nj = 0;
        while (!$feof(fl)) begin
            lline = "";
            void'($fgets(lline, fl));
            jobname = ""; jobfile = "";
            if ($sscanf(lline, "%s %s", jobname, jobfile) == 2) begin
                $display("BD_JOB %s", jobname);
                run_job(jobfile);
                $display("CT_JOB_END");
                nj++;
            end
        end
        $fclose(fl);
        $display("BD_ALL_END %0d job, %0d loi AXI", nj, n_err);
        $finish;
    end
endmodule
