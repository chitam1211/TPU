/* =============================================================================
 * FPGA_Driver.h - driver user space (UIO) cho rv32if_xif_soc tren Kria KR260 / KV260
 *
 * SoC: kltn/rtl/core_matrix_xif/rv32if_xif_soc.v (RV32IF + CV-X-IF + core ma tran), block design
 * kltn/fpga/soc_xif/tcl/build_soc_xif.tcl. Ban do dia chi PS:
 *   0xA000_0000   4 KB  thanh ghi (16 thanh ghi 32 bit, bang RVSOC_* duoi day)
 *   0xA001_0000  16 KB  IMEM (AXI BRAM Controller -> cong A cua BRAM; core fetch o cong B)
 *   0xA002_0000  64 KB  DMEM (AXI BRAM Controller -> cong A; core load / store o cong B)
 *   irq -> pl_ps_irq0[0] = GIC SPI 89 (ID 121), muc cao
 *
 * Tim thiet bi nhu file mau: /sys/class/uio/uioN/name (node trong rv32if_xif_soc_uio.dtsi):
 *   "rvm_regs" (co ngat), "rvm_imem", "rvm_dmem"
 * Neu khong co UIO (overlay khong co node, hoac uio_pdrv_genirq chua nap) -> map /dev/mem, cho ket
 * thuc bang hoi vong IRQ_STATUS (nhu soc_host.py).
 * ============================================================================= */
#ifndef FPGA_DRIVER_H
#define FPGA_DRIVER_H

#include <stddef.h>
#include <stdint.h>

typedef uint8_t  U8;
typedef uint16_t U16;
typedef uint32_t U32;
typedef uint64_t U64;

/* ---- ban do dia chi ---- */
#define RVSOC_REG_PHYS     0xA0000000UL
#define RVSOC_REG_SIZE     0x1000UL
#define RVSOC_IMEM_PHYS    0xA0010000UL
#define RVSOC_IMEM_SIZE    (16 * 1024UL)
#define RVSOC_DMEM_PHYS    0xA0020000UL
#define RVSOC_DMEM_SIZE    (64 * 1024UL)
#define RVSOC_TOHOST       0x3FF0u          /* chuong trinh ghi EXIT_CODE o day (sw/matrix/start.S) */

/* ---- ten UIO (= ten node trong device tree overlay) ---- */
#define RVSOC_UIO_REGS     "rvm_regs"
#define RVSOC_UIO_IMEM     "rvm_imem"
#define RVSOC_UIO_DMEM     "rvm_dmem"

/* ---- thanh ghi (byte offset), mo ta day du o dau rv32if_xif_soc.v ---- */
#define RVSOC_CTRL         0x00   /* RW  [0] RUN: 0 -> 1 tha core khoi reset, xoa CYCLES / MDONE / IRQ_STATUS / EXIT */
#define RVSOC_STATUS       0x04   /* RO  [0] running [1] halted [2] matrix_busy [3] mdone_seen [4] timeout [5] exit */
#define RVSOC_CYCLES       0x08   /* RO  chu ky tu luc tha reset toi jal x0,0 */
#define RVSOC_PC           0x0C   /* RO  dia chi fetch */
#define RVSOC_MTILEM       0x10
#define RVSOC_MTILEN       0x14
#define RVSOC_MTILEK       0x18
#define RVSOC_MDONE        0x1C   /* RO  so lenh ma tran da xong */
#define RVSOC_MSEL         0x20   /* RW  [2:0] thanh ghi ma tran, [10:8] hang, [18:16] beat */
#define RVSOC_MDATA        0x24   /* RW  1 beat 32 bit cua thanh ghi MSEL (chi khi RUN = 1) */
#define RVSOC_ID           0x28   /* RO  0x4B4C544E "KLTN" */
#define RVSOC_IRQ_EN       0x2C   /* RW  [0] done [1] timeout */
#define RVSOC_IRQ_STATUS   0x30   /* W1C [0] done [1] timeout */
#define RVSOC_EXIT         0x34   /* RO  du lieu lan ghi cuoi vao TOHOST */
#define RVSOC_MAXC         0x38   /* RW  watchdog (chu ky), 0 = tat */
#define RVSOC_CONFIG       0x3C   /* RO  [7:0] version 2, [15:8] IMEM_AW, [23:16] DMEM_AW, [24] CV-X-IF */

#define RVSOC_ID_VALUE     0x4B4C544Eu
#define RVSOC_ST_RUNNING   (1u << 0)
#define RVSOC_ST_HALTED    (1u << 1)
#define RVSOC_ST_MBUSY     (1u << 2)
#define RVSOC_ST_MDONE     (1u << 3)
#define RVSOC_ST_TIMEOUT   (1u << 4)
#define RVSOC_ST_EXIT      (1u << 5)
#define RVSOC_IRQ_DONE     (1u << 0)
#define RVSOC_IRQ_TIMEOUT  (1u << 1)

/* ---- trang thai driver ---- */
typedef struct {
    volatile U32 *reg;            /* 4 KB thanh ghi */
    volatile U32 *imem;           /* 16 KB */
    volatile U32 *dmem;           /* 64 KB */
    int  fd_irq;                  /* /dev/uioN cua rvm_regs (doc = cho ngat), -1 neu khong co */
    int  uio;                     /* 1: map qua UIO, 0: qua /dev/mem */
    char uio_regs[256];           /* vd "uio4" */
} rvsoc_t;

typedef struct {
    U32 status, cycles, pc, mdone, exit_code, irq_status;
    U32 irq_count;                /* tong so ngat UIO da nhan (0 neu hoi vong) */
    int by_irq;                   /* 1: ket thuc nhan bang ngat UIO, 0: hoi vong IRQ_STATUS */
    int timed_out;                /* 1: het thoi gian cho (khong done / timeout trong timeout_ms) */
    double wait_ms;               /* thoi gian tu RUN = 1 toi luc nhan ket thuc */
} rvsoc_result_t;

/* mo / dong. force_devmem = 1: bo qua UIO. Tra ve 0 neu OK, < 0 neu loi (in ly do ra stderr). */
int  rvsoc_open(rvsoc_t *s, int force_devmem);
void rvsoc_close(rvsoc_t *s);

/* thanh ghi */
U32  rvsoc_rd(const rvsoc_t *s, U32 off);
void rvsoc_wr(const rvsoc_t *s, U32 off, U32 val);
int  rvsoc_check_id(const rvsoc_t *s);           /* ID + CONFIG dung bitstream? 0 = OK */
void rvsoc_stop(const rvsoc_t *s);               /* RUN = 0: core + core ma tran vao reset */

/* bo nho (word index tinh tu dau IMEM / DMEM) */
int  rvsoc_load(const rvsoc_t *s, const U32 *imem, size_t n_imem, const U32 *dmem, size_t n_dmem);
int  rvsoc_load_image(const rvsoc_t *s, const U32 *img, size_t n);   /* 1 anh -> IMEM + DMEM (nhu soc_host) */
long rvsoc_read_hex(const char *path, U32 *buf, size_t max_words);   /* 1 word / dong; -> so word, < 0 loi */
void rvsoc_dmem_read(const rvsoc_t *s, U32 byte_off, U32 *buf, size_t n);
void rvsoc_dmem_write(const rvsoc_t *s, U32 byte_off, const U32 *buf, size_t n);

/* chay: RUN 0 -> 1 voi watchdog max_cycles (0 = tat), cho done / timeout bang ngat UIO (neu co)
 * hoac hoi vong IRQ_STATUS, toi da timeout_ms; xoa IRQ_STATUS (W1C), doc thanh ghi ket qua.
 * Core van o RUN = 1 sau khi ve (doc duoc MREG); goi rvsoc_stop() khi xong. 0 = ket thuc dung
 * (halted, EXIT_CODE = 1), 1 = chay xong nhung khong dung, < 0 = loi. */
int  rvsoc_run(rvsoc_t *s, U32 max_cycles, int timeout_ms, rvsoc_result_t *res);

/* thanh ghi ma tran qua cong host (chi khi RUN = 1) */
U32  rvsoc_mreg_read(const rvsoc_t *s, unsigned id, unsigned row, unsigned beat);
void rvsoc_mreg_write(const rvsoc_t *s, unsigned id, unsigned row, unsigned beat, U32 val);

#endif /* FPGA_DRIVER_H */
