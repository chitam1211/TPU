/* =============================================================================
 * FPGA_Driver.c - driver user space (UIO) cho rv32if_xif_soc, xem FPGA_Driver.h
 *
 * UIO: overlay rv32if_xif_soc_uio.dtsi tao 3 node "generic-uio" (rvm_regs co ngat SPI 89, rvm_imem,
 * rvm_dmem). Kernel can uio_pdrv_genirq voi of_id=generic-uio (xem README.md). Cho ket thuc bang
 * ngat that: read() tren /dev/uioN cua rvm_regs (uio_pdrv_genirq tat ngat khi bao, ghi 1 de bat lai).
 * Khong co UIO -> /dev/mem + hoi vong IRQ_STATUS.
 * ============================================================================= */
#define _GNU_SOURCE
#include "FPGA_Driver.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

/* =========================
 * UIO helpers (giong file mau)
 * ========================= */
static int filter_uio(const struct dirent *dir)
{
    return dir->d_name[0] != '.';
}

static int read_sysfs(const char *path, char *buf, size_t n)
{
    FILE *fp = fopen(path, "r");
    if (fp == NULL)
        return 0;
    if (fgets(buf, (int)n, fp) == NULL) {
        fclose(fp);
        return 0;
    }
    fclose(fp);
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* /sys/class/uio/<uio>/name == name ? */
static int is_target_dev(const char *uio, const char *name)
{
    char path[512], got[64];
    snprintf(path, sizeof(path), "/sys/class/uio/%s/name", uio);
    return read_sysfs(path, got, sizeof(got)) && strcmp(got, name) == 0;
}

static size_t uio_map0_size(const char *uio)
{
    char path[512], val[64];
    snprintf(path, sizeof(path), "/sys/class/uio/%s/maps/map0/size", uio);
    if (!read_sysfs(path, val, sizeof(val)))
        return 0;
    return (size_t)strtoull(val, NULL, 0);
}

/* tim UIO theo ten, map vung 0; tra ve con tro hoac NULL. *fd_out: giu fd neu != NULL */
static volatile U32 *uio_map(const char *name, size_t want, int *fd_out, char *uio_out, size_t uio_n)
{
    struct dirent **list = NULL;
    volatile U32 *p = NULL;
    int n = scandir("/sys/class/uio", &list, filter_uio, alphasort);
    if (n < 0)
        return NULL;
    for (int i = 0; i < n; i++) {
        const char *uio = list[i]->d_name;
        if (p == NULL && is_target_dev(uio, name)) {
            size_t sz = uio_map0_size(uio);
            char dev[300];
            int fd;
            if (sz < want) {
                fprintf(stderr, "rvsoc: /dev/%s (%s) map0 = 0x%zx, can >= 0x%zx\n", uio, name, sz, want);
                continue;
            }
            snprintf(dev, sizeof(dev), "/dev/%s", uio);
            fd = open(dev, O_RDWR | O_SYNC);
            if (fd < 0) {
                fprintf(stderr, "rvsoc: open %s: %s\n", dev, strerror(errno));
                continue;
            }
            void *m = mmap(NULL, want, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);   /* map 0: offset 0 */
            if (m == MAP_FAILED) {
                fprintf(stderr, "rvsoc: mmap %s: %s\n", dev, strerror(errno));
                close(fd);
                continue;
            }
            p = (volatile U32 *)m;
            if (uio_out)
                snprintf(uio_out, uio_n, "%s", uio);
            if (fd_out)
                *fd_out = fd;
            else
                close(fd);
        }
    }
    for (int i = 0; i < n; i++)
        free(list[i]);
    free(list);
    return p;
}

static volatile U32 *devmem_map(unsigned long phys, size_t size)
{
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        fprintf(stderr, "rvsoc: open /dev/mem: %s (can sudo)\n", strerror(errno));
        return NULL;
    }
    void *m = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, (off_t)phys);
    close(fd);
    if (m == MAP_FAILED) {
        fprintf(stderr, "rvsoc: mmap /dev/mem 0x%lx: %s\n", phys, strerror(errno));
        return NULL;
    }
    return (volatile U32 *)m;
}

static double now_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

/* uio_pdrv_genirq: ghi 1 -> bat lai ngat (driver tat ngat moi khi bao) */
static void uio_irq_enable(int fd)
{
    U32 one = 1;
    if (fd >= 0 && write(fd, &one, sizeof(one)) != sizeof(one))
        fprintf(stderr, "rvsoc: bat ngat UIO: %s\n", strerror(errno));
}

/* =========================
 * Public API
 * ========================= */
int rvsoc_open(rvsoc_t *s, int force_devmem)
{
    memset(s, 0, sizeof(*s));
    s->fd_irq = -1;
    if (!force_devmem) {
        s->reg = uio_map(RVSOC_UIO_REGS, RVSOC_REG_SIZE, &s->fd_irq, s->uio_regs, sizeof(s->uio_regs));
        s->imem = uio_map(RVSOC_UIO_IMEM, RVSOC_IMEM_SIZE, NULL, NULL, 0);
        s->dmem = uio_map(RVSOC_UIO_DMEM, RVSOC_DMEM_SIZE, NULL, NULL, 0);
        if (s->reg && s->imem && s->dmem) {
            s->uio = 1;
        } else {
            if (s->reg || s->imem || s->dmem)
                fprintf(stderr, "rvsoc: chi tim thay mot phan UIO (%s %s %s): dung /dev/mem\n",
                        s->reg ? RVSOC_UIO_REGS : "-", s->imem ? RVSOC_UIO_IMEM : "-", s->dmem ? RVSOC_UIO_DMEM : "-");
            rvsoc_close(s);
            s->fd_irq = -1;
        }
    }
    if (!s->uio) {
        s->reg = devmem_map(RVSOC_REG_PHYS, RVSOC_REG_SIZE);
        s->imem = devmem_map(RVSOC_IMEM_PHYS, RVSOC_IMEM_SIZE);
        s->dmem = devmem_map(RVSOC_DMEM_PHYS, RVSOC_DMEM_SIZE);
        if (!s->reg || !s->imem || !s->dmem) {
            rvsoc_close(s);
            return -1;
        }
    }
    if (rvsoc_check_id(s) != 0) {
        rvsoc_close(s);
        return -2;
    }
    return 0;
}

void rvsoc_close(rvsoc_t *s)
{
    if (s->reg)
        munmap((void *)s->reg, RVSOC_REG_SIZE);
    if (s->imem)
        munmap((void *)s->imem, RVSOC_IMEM_SIZE);
    if (s->dmem)
        munmap((void *)s->dmem, RVSOC_DMEM_SIZE);
    if (s->fd_irq >= 0)
        close(s->fd_irq);
    s->reg = s->imem = s->dmem = NULL;
    s->fd_irq = -1;
    s->uio = 0;
}

U32 rvsoc_rd(const rvsoc_t *s, U32 off)
{
    return s->reg[off >> 2];
}

void rvsoc_wr(const rvsoc_t *s, U32 off, U32 val)
{
    s->reg[off >> 2] = val;
}

int rvsoc_check_id(const rvsoc_t *s)
{
    U32 id = rvsoc_rd(s, RVSOC_ID), cfg = rvsoc_rd(s, RVSOC_CONFIG);
    if (id != RVSOC_ID_VALUE) {
        fprintf(stderr, "rvsoc: ID = 0x%08x, can 0x%08x: chua nap bitstream rv32if_xif_soc?\n", id, RVSOC_ID_VALUE);
        return -1;
    }
    if ((cfg & 0xFF) != 2 || !((cfg >> 24) & 1) ||
        (1UL << ((cfg >> 8) & 0xFF)) != RVSOC_IMEM_SIZE || (1UL << ((cfg >> 16) & 0xFF)) != RVSOC_DMEM_SIZE) {
        fprintf(stderr, "rvsoc: CONFIG = 0x%08x: khac version 2 / CV-X-IF / IMEM 16 KB / DMEM 64 KB\n", cfg);
        return -1;
    }
    return 0;
}

void rvsoc_stop(const rvsoc_t *s)
{
    rvsoc_wr(s, RVSOC_CTRL, 0);
}

int rvsoc_load(const rvsoc_t *s, const U32 *imem, size_t n_imem, const U32 *dmem, size_t n_dmem)
{
    const size_t ni = RVSOC_IMEM_SIZE / 4, nd = RVSOC_DMEM_SIZE / 4;
    if (n_imem > ni || n_dmem > nd) {
        fprintf(stderr, "rvsoc: anh qua lon (IMEM %zu / %zu, DMEM %zu / %zu word)\n", n_imem, ni, n_dmem, nd);
        return -1;
    }
    rvsoc_stop(s);
    for (size_t i = 0; i < ni; i++)                    /* cac word con lai = 0: moi lan chay cung trang thai */
        s->imem[i] = i < n_imem ? imem[i] : 0;
    for (size_t i = 0; i < nd; i++)
        s->dmem[i] = i < n_dmem ? dmem[i] : 0;
    for (size_t i = 0; i < ni; i++)
        if (s->imem[i] != (i < n_imem ? imem[i] : 0)) {
            fprintf(stderr, "rvsoc: doc lai IMEM sai o 0x%zx: duong AXI BRAM hong?\n", 4 * i);
            return -1;
        }
    for (size_t i = 0; i < nd; i++)
        if (s->dmem[i] != (i < n_dmem ? dmem[i] : 0)) {
            fprintf(stderr, "rvsoc: doc lai DMEM sai o 0x%zx: duong AXI BRAM hong?\n", 4 * i);
            return -1;
        }
    return 0;
}

int rvsoc_load_image(const rvsoc_t *s, const U32 *img, size_t n)
{
    size_t ni = RVSOC_IMEM_SIZE / 4;
    return rvsoc_load(s, img, n < ni ? n : ni, img, n);
}

long rvsoc_read_hex(const char *path, U32 *buf, size_t max_words)
{
    char line[256];
    long n = 0;
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        fprintf(stderr, "rvsoc: open %s: %s\n", path, strerror(errno));
        return -1;
    }
    while (fgets(line, sizeof(line), fp)) {
        char *p = line, *end;
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '\0' || *p == '\n' || *p == '\r' || *p == '#' || *p == '/')
            continue;
        unsigned long v = strtoul(p, &end, 16);
        if (end == p) {
            fprintf(stderr, "rvsoc: %s: dong khong phai hex: %s", path, line);
            fclose(fp);
            return -1;
        }
        if ((size_t)n >= max_words) {
            fprintf(stderr, "rvsoc: %s: qua %zu word\n", path, max_words);
            fclose(fp);
            return -1;
        }
        buf[n++] = (U32)v;
    }
    fclose(fp);
    return n;
}

void rvsoc_dmem_read(const rvsoc_t *s, U32 byte_off, U32 *buf, size_t n)
{
    for (size_t i = 0; i < n; i++)
        buf[i] = s->dmem[(byte_off >> 2) + i];
}

void rvsoc_dmem_write(const rvsoc_t *s, U32 byte_off, const U32 *buf, size_t n)
{
    for (size_t i = 0; i < n; i++)
        s->dmem[(byte_off >> 2) + i] = buf[i];
}

int rvsoc_run(rvsoc_t *s, U32 max_cycles, int timeout_ms, rvsoc_result_t *res)
{
    memset(res, 0, sizeof(*res));
    rvsoc_stop(s);
    rvsoc_wr(s, RVSOC_IRQ_STATUS, RVSOC_IRQ_DONE | RVSOC_IRQ_TIMEOUT);
    rvsoc_wr(s, RVSOC_MAXC, max_cycles);
    rvsoc_wr(s, RVSOC_IRQ_EN, s->fd_irq >= 0 ? (RVSOC_IRQ_DONE | RVSOC_IRQ_TIMEOUT) : 0);
    if (s->fd_irq >= 0) {
        U32 cnt;
        struct pollfd pf = { .fd = s->fd_irq, .events = POLLIN };
        while (poll(&pf, 1, 0) > 0 && read(s->fd_irq, &cnt, sizeof(cnt)) == sizeof(cnt))
            ;                                        /* bo ngat cu con treo */
        uio_irq_enable(s->fd_irq);
    }
    double t0 = now_ms();
    rvsoc_wr(s, RVSOC_CTRL, 1);
    if (s->fd_irq >= 0) {
        struct pollfd pf = { .fd = s->fd_irq, .events = POLLIN };
        int r = poll(&pf, 1, timeout_ms);
        if (r > 0) {
            U32 cnt = 0;
            if (read(s->fd_irq, &cnt, sizeof(cnt)) == sizeof(cnt)) {
                res->by_irq = 1;
                res->irq_count = cnt;
            }
        } else if (r < 0) {
            fprintf(stderr, "rvsoc: poll /dev/%s: %s\n", s->uio_regs, strerror(errno));
        }
        res->timed_out = !res->by_irq;
    } else {
        while (!(rvsoc_rd(s, RVSOC_IRQ_STATUS) & (RVSOC_IRQ_DONE | RVSOC_IRQ_TIMEOUT))) {
            if (now_ms() - t0 > timeout_ms) {
                res->timed_out = 1;
                break;
            }
        }
    }
    res->wait_ms = now_ms() - t0;
    res->irq_status = rvsoc_rd(s, RVSOC_IRQ_STATUS);
    rvsoc_wr(s, RVSOC_IRQ_STATUS, res->irq_status);   /* W1C: chan irq ve 0 */
    if (s->fd_irq >= 0)
        uio_irq_enable(s->fd_irq);                    /* bat lai sau khi nguon ngat da xoa */
    res->status = rvsoc_rd(s, RVSOC_STATUS);
    res->cycles = rvsoc_rd(s, RVSOC_CYCLES);
    res->pc = rvsoc_rd(s, RVSOC_PC);
    res->mdone = rvsoc_rd(s, RVSOC_MDONE);
    res->exit_code = rvsoc_rd(s, RVSOC_EXIT);
    if (res->timed_out && !res->irq_status)
        return 1;
    return ((res->status & RVSOC_ST_HALTED) && !(res->status & RVSOC_ST_TIMEOUT) && res->exit_code == 1) ? 0 : 1;
}

U32 rvsoc_mreg_read(const rvsoc_t *s, unsigned id, unsigned row, unsigned beat)
{
    rvsoc_wr(s, RVSOC_MSEL, ((beat & 7u) << 16) | ((row & 7u) << 8) | (id & 7u));
    return rvsoc_rd(s, RVSOC_MDATA);
}

void rvsoc_mreg_write(const rvsoc_t *s, unsigned id, unsigned row, unsigned beat, U32 val)
{
    rvsoc_wr(s, RVSOC_MSEL, ((beat & 7u) << 16) | ((row & 7u) << 8) | (id & 7u));
    rvsoc_wr(s, RVSOC_MDATA, val);
}
