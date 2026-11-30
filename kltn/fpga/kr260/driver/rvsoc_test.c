/* =============================================================================
 * rvsoc_test: thu driver FPGA_Driver (UIO) tren board voi bitstream rv32if_xif_soc.
 *
 *   sudo ./rvsoc_test                                  # chi kiem ID / CONFIG, cach truy cap (UIO / /dev/mem)
 *   sudo ./rvsoc_test --image image.hex                # nap, chay, cho ket thuc (ngat UIO neu co)
 *   sudo ./rvsoc_test --imem imem.hex --dmem dmem.hex  # anh IMEM / DMEM rieng (scenario 2 cua Verify/fpga)
 *   sudo ./rvsoc_test --image image.hex --runs 10      # chay 10 lan: CYCLES phai giong nhau, moi lan 1 ngat
 *   sudo ./rvsoc_test --image image.hex --dump 0x100:16 --mreg
 *        --devmem         bo qua UIO (map /dev/mem, hoi vong IRQ_STATUS nhu soc_host.py)
 *        --max-cycles N   watchdog (mac dinh 20000000), --timeout-ms T (mac dinh 5000)
 * Anh .hex: 1 word 32 bit / dong tu dia chi 0 (board/s0..s3/<test>/image.hex cua Verify/fpga).
 * Ma thoat: 0 = moi lan chay ket thuc dung (halted, EXIT_CODE = 1), 1 = khong, 2 = loi.
 * ============================================================================= */
#include "FPGA_Driver.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static U32 img_i[RVSOC_IMEM_SIZE / 4], img_d[RVSOC_DMEM_SIZE / 4];

static void usage(const char *p)
{
    fprintf(stderr, "dung: %s [--devmem] [--image F | --imem F --dmem F] [--max-cycles N] [--timeout-ms T]\n"
                    "       [--runs K] [--dump LO:N] [--mreg]\n", p);
}

int main(int argc, char **argv)
{
    const char *image = NULL, *fi = NULL, *fd = NULL;
    int devmem = 0, runs = 1, timeout_ms = 5000, mreg = 0;
    U32 max_cycles = 20000000, dump_lo = 0, dump_n = 0;
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        const char *v = i + 1 < argc ? argv[i + 1] : NULL;
        if (!strcmp(a, "--devmem")) devmem = 1;
        else if (!strcmp(a, "--mreg")) mreg = 1;
        else if (v && !strcmp(a, "--image")) { image = v; i++; }
        else if (v && !strcmp(a, "--imem")) { fi = v; i++; }
        else if (v && !strcmp(a, "--dmem")) { fd = v; i++; }
        else if (v && !strcmp(a, "--max-cycles")) { max_cycles = (U32)strtoul(v, NULL, 0); i++; }
        else if (v && !strcmp(a, "--timeout-ms")) { timeout_ms = atoi(v); i++; }
        else if (v && !strcmp(a, "--runs")) { runs = atoi(v); i++; }
        else if (v && !strcmp(a, "--dump")) {
            char *c;
            dump_lo = (U32)strtoul(v, &c, 0);
            dump_n = *c == ':' ? (U32)strtoul(c + 1, NULL, 0) : 1;
            i++;
        } else { usage(argv[0]); return 2; }
    }

    rvsoc_t s;
    if (rvsoc_open(&s, devmem) != 0)
        return 2;
    printf("rv32if_xif_soc: ID 0x%08x, CONFIG 0x%08x\n", rvsoc_rd(&s, RVSOC_ID), rvsoc_rd(&s, RVSOC_CONFIG));
    printf("truy cap      : %s\n", s.uio ? "UIO (" RVSOC_UIO_REGS ", " RVSOC_UIO_IMEM ", " RVSOC_UIO_DMEM ")" : "/dev/mem");
    printf("cho ket thuc  : %s\n", s.fd_irq >= 0 ? "ngat UIO (pl_ps_irq0 -> GIC SPI 89 -> /dev/uio)" : "hoi vong IRQ_STATUS");
    if (s.fd_irq >= 0)
        printf("UIO ngat      : /dev/%s\n", s.uio_regs);

    if (!image && !fi && !fd) {
        rvsoc_close(&s);
        return 0;
    }
    long ni = 0, nd = 0;
    if (image) {
        nd = rvsoc_read_hex(image, img_d, RVSOC_DMEM_SIZE / 4);
        if (nd < 0) return 2;
        if (rvsoc_load_image(&s, img_d, (size_t)nd) != 0) return 2;
    } else {
        if (fi && (ni = rvsoc_read_hex(fi, img_i, RVSOC_IMEM_SIZE / 4)) < 0) return 2;
        if (fd && (nd = rvsoc_read_hex(fd, img_d, RVSOC_DMEM_SIZE / 4)) < 0) return 2;
        if (rvsoc_load(&s, img_i, (size_t)ni, img_d, (size_t)nd) != 0) return 2;
    }
    printf("nap           : %s%s%s (doc lai dung)\n", image ? image : fi ? fi : "", image ? "" : " + ", image ? "" : (fd ? fd : ""));

    int bad = 0;
    U32 cyc0 = 0, irq_prev = 0;
    printf("%-4s %-6s %10s %10s %6s %10s %8s %6s %9s %s\n", "lan", "KQ", "CYCLES", "PC", "MDONE", "EXIT", "STATUS",
           "IRQST", "cho (ms)", "ket thuc nhan bang");
    for (int k = 1; k <= runs; k++) {
        rvsoc_result_t r;
        int rc = rvsoc_run(&s, max_cycles, timeout_ms, &r);
        const char *how = r.by_irq ? "ngat UIO" : (r.timed_out ? "HET THOI GIAN" : "hoi vong");
        printf("%-4d %-6s %10u 0x%08x %6u 0x%08x     0x%02x 0x%04x %9.3f %s", k, rc == 0 ? "PASS" : "FAIL",
               r.cycles, r.pc, r.mdone, r.exit_code, r.status, r.irq_status, r.wait_ms, how);
        if (r.by_irq) {
            printf(" (tong ngat %u%s)", r.irq_count, k > 1 && r.irq_count != irq_prev + 1 ? ", KHONG TANG 1" : "");
            if (k > 1 && r.irq_count != irq_prev + 1)
                bad = 1;
            irq_prev = r.irq_count;
        }
        if (k == 1)
            cyc0 = r.cycles;
        else if (r.cycles != cyc0) {
            printf("  CYCLES khac lan 1 (%u)", cyc0);
            bad = 1;
        }
        printf("\n");
        if (rc != 0)
            bad = 1;
    }
    if (mreg) {
        static const char *nm[8] = {"tr0", "tr1", "tr2", "tr3", "acc0", "acc1", "acc2", "acc3"};
        for (unsigned id = 0; id < 8; id++)
            for (unsigned row = 0; row < 4; row++) {
                printf("%-4s[%u]:", nm[id], row);
                for (unsigned b = 0; b < 4; b++)
                    printf(" %08x", rvsoc_mreg_read(&s, id, row, b));
                printf("\n");
            }
    }
    if (dump_n) {
        U32 *buf = malloc(dump_n * sizeof(U32));
        rvsoc_dmem_read(&s, dump_lo, buf, dump_n);
        for (U32 i = 0; i < dump_n; i++)
            printf("DMEM[0x%04x] = 0x%08x\n", dump_lo + 4 * i, buf[i]);
        free(buf);
    }
    rvsoc_stop(&s);
    rvsoc_close(&s);
    printf("KET QUA: %s\n", bad ? "FAIL" : "PASS");
    return bad ? 1 : 0;
}
