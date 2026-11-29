/* Mixed scalar FPU + matrix unit kernels: the RV32F unit of the core and the matrix
 * coprocessor work on the same data, with scalar FP instructions between the matrix ones.
 *
 * What the kernels exercise:
 *   1. scalar FP store -> matrix load : the FPU writes the A operand (mixed_f32: As = A * sa,
 *      fmul.s + fsw; mixed_i8: A8 = (int8)(Af * qs), fmul.s + fcvt.w.s + sb), and the matrix
 *      unit loads it right after (mlae32 / mlae8);
 *   2. scalar FP work between matrix instructions: one step of an independent job after every
 *      matrix multiply-accumulate (fmadd.s, fdiv.s, fsqrt.s, fmin.s, fmax.s, flt.s, fsgnjx.s,
 *      fmul.s, fadd.s), with FP values held in f registers across the matrix instructions;
 *   3. matrix store -> scalar FP load : right after msce32 of a C tile, the FPU reads that tile
 *      (mixed_f32: D = fma(C, sc, bias); mixed_i8: F = (float)C * sc, G = (int)F).
 *
 * Same tiling as matmul.c (4 x 4 blocks of C, K chunks of 4 for fp32 and 16 for int8).
 * Built with -march=rv32if_zicsr -ffp-contract=off -fno-math-errno: no fused multiply-add
 * except the explicit __builtin_fmaf, and sqrt / fmin / fmax are single instructions.
 * No M extension: no integer multiplication.
 */
#include <stdint.h>
#include "matrix.h"
#include "mixed.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* One step of the independent scalar job (step t = j->t). */
static inline __attribute__((always_inline)) void job_step(job_t *j)
{
    int t = j->t++;
    float xv = j->x[t], yv = j->y[t];
    j->lt += xv < yv;                                   /* flt.s */
    j->y[t] = __builtin_fmaf(j->alpha, xv, yv);         /* fmadd.s */
    j->q[t] = xv / yv;                                  /* fdiv.s */
    j->r[t] = __builtin_sqrtf(__builtin_fabsf(xv));     /* fsgnjx.s (fabs) + fsqrt.s */
    j->s = j->s + xv * xv;                              /* fmul.s + fadd.s */
    j->mn = __builtin_fminf(j->mn, xv);                 /* fmin.s */
    j->mx = __builtin_fmaxf(j->mx, xv);                 /* fmax.s */
}

void mixed_f32(const float *A, float *As, const float *Bt, float *C, float *D,
               int M, int N, int K, int ld, float sa, float sc, float bias, job_t *j)
{
    const float *a_rows = A;
    float *as_rows = As, *c_rows = C, *d_rows = D;
    int ab_stride = ld << 2, c_stride = N << 2;

    for (int i = 0; i < M; i += 4, a_rows += ld << 2, as_rows += ld << 2,
                                   c_rows += N << 2, d_rows += N << 2) {
        int mt = MIN(M - i, 4);
        /* 1. FPU writes this block of rows of the matrix operand */
        const float *a = a_rows;
        float *as = as_rows;
        for (int r = 0; r < mt; r++, a += ld, as += ld)
            for (int k = 0; k < K; k++)
                as[k] = a[k] * sa;

        const float *b_rows = Bt;
        for (int jj = 0; jj < N; jj += 4, b_rows += ld << 2) {
            int nt = MIN(N - jj, 4);
            MZERO(ACC0);
            MSETTILEM(mt);
            MSETTILEN(nt);
            for (int k = 0; k < K; k += 4) {
                MSETTILEK(MIN(K - k, 4));
                MLAE32(TR0, as_rows + k, ab_stride);
                MLBE32(TR1, b_rows + k, ab_stride);
                MFMACC_S(ACC0, TR0, TR1);
                job_step(j);                            /* 2. */
            }
            MSCE32(ACC0, c_rows + jj, c_stride);
            /* 3. FPU reads the tile the matrix unit has just stored */
            const float *c = c_rows + jj;
            float *d = d_rows + jj;
            for (int r = 0; r < mt; r++, c += N, d += N)
                for (int q = 0; q < nt; q++)
                    d[q] = __builtin_fmaf(c[q], sc, bias);
        }
    }
}

void mixed_i8(const float *Af, int8_t *A8, const int8_t *Bt, int32_t *C, float *F, int32_t *G,
              int M, int N, int K, int ld, float qs, float sc, job_t *j)
{
    const float *af_rows = Af;
    int8_t *a8_rows = A8;
    int32_t *c_rows = C, *g_rows = G;
    float *f_rows = F;
    int c_stride = N << 2;

    for (int i = 0; i < M; i += 4, af_rows += K << 2, a8_rows += ld << 2,
                                   c_rows += N << 2, f_rows += N << 2, g_rows += N << 2) {
        int mt = MIN(M - i, 4);
        /* 1. FPU quantises this block of rows: A8 = (int8)(Af * qs), truncated */
        const float *af = af_rows;
        int8_t *a8 = a8_rows;
        for (int r = 0; r < mt; r++, af += K, a8 += ld)
            for (int k = 0; k < K; k++)
                a8[k] = (int8_t)(int)(af[k] * qs);

        const int8_t *b_rows = Bt;
        for (int jj = 0; jj < N; jj += 4, b_rows += ld << 2) {
            int nt = MIN(N - jj, 4);
            MZERO(ACC0);
            MSETTILEM(mt);
            MSETTILEN(nt);
            for (int k = 0; k < K; k += 16) {
                MSETTILEK(MIN(K - k, 16));
                MLAE8(TR0, a8_rows + k, ld);
                MLBE8(TR1, b_rows + k, ld);
                MMACC_W_B(ACC0, TR0, TR1);
                job_step(j);                            /* 2. */
            }
            MSCE32(ACC0, c_rows + jj, c_stride);
            /* 3. FPU dequantises the tile just stored: F = (float)C * sc, G = (int)F */
            const int32_t *c = c_rows + jj;
            float *f = f_rows + jj;
            int32_t *g = g_rows + jj;
            for (int r = 0; r < mt; r++, c += N, f += N, g += N)
                for (int q = 0; q < nt; q++) {
                    float v = (float)c[q] * sc;
                    f[q] = v;
                    g[q] = (int32_t)v;
                }
        }
    }
}

uint32_t read_fcsr(void)
{
    uint32_t v;
    __asm__ volatile("csrr %0, fcsr" : "=r"(v));
    return v;
}
