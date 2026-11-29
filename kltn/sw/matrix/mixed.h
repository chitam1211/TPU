/* Mixed scalar FPU + matrix unit kernels (mixed.c). */
#ifndef MIXED_H
#define MIXED_H
#include <stdint.h>

/* Independent scalar FP job, one step after every matrix multiply-accumulate. Step t:
 *   lt += x[t] < y[t];  y[t] = fma(alpha, x[t], y[t]);  q[t] = x[t] / y[t] (old y);
 *   r[t] = sqrt(|x[t]|);  s = s + x[t] * x[t];  mn = fmin(mn, x[t]);  mx = fmax(mx, x[t]). */
typedef struct {
    const float *x;
    float *y, *q, *r;
    float alpha, s, mn, mx;
    int lt, t;
} job_t;

/* C = (A * sa) * B, D = fma(C, sc, bias); As receives A * sa. A, As: M x ld; Bt: N x ld. */
void mixed_f32(const float *A, float *As, const float *Bt, float *C, float *D,
               int M, int N, int K, int ld, float sa, float sc, float bias, job_t *j);

/* A8 = (int8)(Af * qs); C = A8 * B (int32); F = (float)C * sc; G = (int)F.
 * Af: M x K; A8, Bt: rows of ld bytes (ld multiple of 4). */
void mixed_i8(const float *Af, int8_t *A8, const int8_t *Bt, int32_t *C, float *F, int32_t *G,
              int M, int N, int K, int ld, float qs, float sc, job_t *j);

uint32_t read_fcsr(void);
#endif
