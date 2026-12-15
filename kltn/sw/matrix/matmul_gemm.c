/* GEMM C = A * B cho moi M, N, K - MOT file C cho ca hai ban, chon bang macro GEMM_MATRIX:
 *
 *   khong dinh nghia GEMM_MATRIX : ban chi RV32IF   -> matmul_i8_scalar / matmul_f32_scalar
 *   -DGEMM_MATRIX                : ban co core ma tran -> matmul_i8 / matmul_f32
 *
 * Cung bo cuc du lieu, cung ket qua; chi khac cach tinh. gcc -S cua hai ban -> asm/matmul_scalar.s va
 * asm/matmul_matrix.s (xem ghi chu dau moi file .s); build chi hop dich hai file asm do.
 *
 * Bo cuc: A la M x K, Bt (B chuyen vi) la N x K, row-major, hang cach nhau `ld` phan tu; C la M x N row-major.
 * Core la RV32IF khong co extension M (int8 scalar: moi tich la mot lan goi __mulsi3 cua libgcc, asm/mulsi3.S).
 *
 * Ban ma tran: mot lenh tinh mot tile (M, N <= 4; K <= 16 voi int8, K <= 4 voi fp32); lap tren khoi 4 hang x 4 cot
 * cua C va tren cac doan K, cong don vao ACC0; khoi cuoi dat mtilem / mtilen / mtilek nho hon. Tile load / store
 * doc ca word 32-bit nen moi hang phai bat dau o ranh gioi word (int8: ld la boi so cua 4).
 * Lenh ma tran viet bang mnemonic (matrix_mn.h).
 *
 * Ban scalar fp32: mot fmadd.s moi tich, cong don theo k = 0 .. K-1 tu +0.0, rounding mode dong (frm, RNE).
 */
#include <stdint.h>

#ifdef GEMM_MATRIX
#include "matrix_mn.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void matmul_i8(const int8_t *A, const int8_t *Bt, int32_t *C, int M, int N, int K, int ld)
{
    const int8_t *a_rows = A;
    int32_t *c_rows = C;
    int c_stride = N << 2;                     /* bytes per row of C */

    for (int i = 0; i < M; i += 4, a_rows += ld << 2, c_rows += N << 2) {
        const int8_t *b_rows = Bt;
        for (int j = 0; j < N; j += 4, b_rows += ld << 2) {
            MZERO(acc0);
            MSETTILEM(MIN(M - i, 4));
            MSETTILEN(MIN(N - j, 4));
            for (int k = 0; k < K; k += 16) {
                MSETTILEK(MIN(K - k, 16));
                MLAE8(tr0, a_rows + k, ld);
                MLBE8(tr1, b_rows + k, ld);
                MMACC_W_B(acc0, tr0, tr1);
            }
            MSCE32(acc0, c_rows + j, c_stride);
        }
    }
}

/* FP32 values are passed as their bit patterns (uint32_t): the routine does no float arithmetic of its own. */
void matmul_f32(const uint32_t *A, const uint32_t *Bt, uint32_t *C, int M, int N, int K, int ld)
{
    const uint32_t *a_rows = A;
    uint32_t *c_rows = C;
    int ab_stride = ld << 2;                   /* bytes per row of A and Bt */
    int c_stride = N << 2;

    for (int i = 0; i < M; i += 4, a_rows += ld << 2, c_rows += N << 2) {
        const uint32_t *b_rows = Bt;
        for (int j = 0; j < N; j += 4, b_rows += ld << 2) {
            MZERO(acc0);
            MSETTILEM(MIN(M - i, 4));
            MSETTILEN(MIN(N - j, 4));
            for (int k = 0; k < K; k += 4) {
                MSETTILEK(MIN(K - k, 4));
                MLAE32(tr0, a_rows + k, ab_stride);
                MLBE32(tr1, b_rows + k, ab_stride);
                MFMACC_S(acc0, tr0, tr1);
            }
            MSCE32(acc0, c_rows + j, c_stride);
        }
    }
}

#else /* ---- ban chi RV32IF (khong dung core ma tran) ---- */

void matmul_i8_scalar(const int8_t *A, const int8_t *Bt, int32_t *C, int M, int N, int K, int ld)
{
    const int8_t *a = A;
    int32_t *c = C;
    for (int i = 0; i < M; i++, a += ld, c += N) {
        const int8_t *b = Bt;
        for (int j = 0; j < N; j++, b += ld) {
            int32_t acc = 0;
            for (int k = 0; k < K; k++)
                acc += a[k] * b[k];
            c[j] = acc;
        }
    }
}

void matmul_f32_scalar(const float *A, const float *Bt, float *C, int M, int N, int K, int ld)
{
    const float *a = A;
    float *c = C;
    for (int i = 0; i < M; i++, a += ld, c += N) {
        const float *b = Bt;
        for (int j = 0; j < N; j++, b += ld) {
            float acc = 0.0f;
            for (int k = 0; k < K; k++)
                acc = __builtin_fmaf(a[k], b[k], acc);
            c[j] = acc;
        }
    }
}

#endif
