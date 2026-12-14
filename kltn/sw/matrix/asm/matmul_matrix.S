/* GEMM tren core ma tran, VIET TAY bang asm RV32IF + lenh ma tran (cach lam: C scalar ->
 * riscv64-unknown-elf-gcc -S -> matmul_scalar.s; ban nay giu khung vong lap cua matmul_scalar
 * va thay phan tinh toan bang lenh ma tran). Khong qua gcc nen so chu ky khong doi theo phien ban gcc.
 * Cung giao dien / bo cuc du lieu / thu tu lenh voi ../matmul.c:
 *   void matmul_i8 (const int8_t *A, const int8_t *Bt, int32_t *C, int M, int N, int K, int ld);
 *   void matmul_f32(const uint32_t *A, const uint32_t *Bt, uint32_t *C, int M, int N, int K, int ld);
 * A: M x K, Bt (B chuyen vi): N x K, hang cach nhau `ld` phan tu; C: M x N. Moi vong ngoai xu ly mot
 * khoi 4 hang x 4 cot cua C, vong trong chay theo K (int8: 16 / lan, fp32: 4 / lan), cong don vao ACC0;
 * khoi cuoi dung mtilem / mtilen / mtilek nho hon. Yeu cau M, N, K >= 1. Ham la, khong dung stack;
 * chi dung thanh ghi a0-a7, t0-t6.
 * Thanh ghi vao: a0 = A, a1 = Bt, a2 = C, a3 = M, a4 = N, a5 = K, a6 = ld.
 */
.include "matrix_insn.inc"      /* macro lenh ma tran (sinh tu verify/matrix/ctest/tools/ctgen.py); gcc -I sw/matrix/asm */

    .text
    .align 2

/* ---------------------------------------------------------------- int8 -> int32
 * a0 = a_rows (byte), a1 = Bt, a2 = c_rows (byte), a3 = M, a4 = N, a5 = K, a6 = ld (= stride theo byte)
 * a7 = i, t0 = j, t1 = b_rows, t2 = k, t3 / t4 / t5 = tam, t6 = 4 (hang so min)
 */
    .globl matmul_i8
    .type matmul_i8, @function
matmul_i8:
    li      a7, 0                   # i = 0
    li      t6, 4
.Li8_i:
    mv      t1, a1                  # b_rows = Bt
    li      t0, 0                   # j = 0
.Li8_j:
    mzero   acc0
    sub     t3, a3, a7              # mtilem = min(M - i, 4)
    ble     t3, t6, 1f
    mv      t3, t6
1:  msettilem t3
    sub     t3, a4, t0              # mtilen = min(N - j, 4)
    ble     t3, t6, 2f
    mv      t3, t6
2:  msettilen t3
    li      t2, 0                   # k = 0
.Li8_k:
    sub     t3, a5, t2              # mtilek = min(K - k, 16)
    li      t4, 16
    ble     t3, t4, 3f
    mv      t3, t4
3:  msettilek t3
    add     t4, a0, t2              # &A[i][k]
    mlae8   tr0, (t4), a6
    add     t5, t1, t2              # &Bt[j][k]
    mlbe8   tr1, (t5), a6
    mmacc.w.b acc0, tr1, tr0
    addi    t2, t2, 16
    blt     t2, a5, .Li8_k
    slli    t3, a4, 2               # stride cua C (byte) = N * 4
    slli    t4, t0, 2
    add     t4, a2, t4              # &C[i][j]
    msce32  acc0, (t4), t3
    addi    t0, t0, 4               # j += 4
    slli    t3, a6, 2
    add     t1, t1, t3              # b_rows += 4 * ld
    blt     t0, a4, .Li8_j
    addi    a7, a7, 4               # i += 4
    slli    t3, a6, 2
    add     a0, a0, t3              # a_rows += 4 * ld
    slli    t3, a4, 4
    add     a2, a2, t3              # c_rows += 4 * N * 4
    blt     a7, a3, .Li8_i
    ret
    .size matmul_i8, .-matmul_i8

/* ---------------------------------------------------------------- fp32
 * a0 = a_rows (byte), a1 = Bt, a2 = c_rows (byte), a3 = M, a4 = N, a5 = K, a6 = ld * 4 (stride theo byte)
 * a7 = i, t0 = j, t1 = b_rows, t2 = k, t3 / t4 / t5 = tam, t6 = 4
 */
    .globl matmul_f32
    .type matmul_f32, @function
matmul_f32:
    slli    a6, a6, 2               # stride cua A va Bt (byte) = ld * 4
    li      a7, 0
    li      t6, 4
.Lf32_i:
    mv      t1, a1
    li      t0, 0
.Lf32_j:
    mzero   acc0
    sub     t3, a3, a7
    ble     t3, t6, 1f
    mv      t3, t6
1:  msettilem t3
    sub     t3, a4, t0
    ble     t3, t6, 2f
    mv      t3, t6
2:  msettilen t3
    li      t2, 0
.Lf32_k:
    sub     t3, a5, t2              # mtilek = min(K - k, 4)
    ble     t3, t6, 3f
    mv      t3, t6
3:  msettilek t3
    slli    t3, t2, 2               # k * 4 byte
    add     t4, a0, t3
    mlae32  tr0, (t4), a6
    add     t5, t1, t3
    mlbe32  tr1, (t5), a6
    mfmacc.s acc0, tr1, tr0
    addi    t2, t2, 4
    blt     t2, a5, .Lf32_k
    slli    t3, a4, 2               # stride cua C (byte) = N * 4
    slli    t4, t0, 2
    add     t4, a2, t4
    msce32  acc0, (t4), t3
    addi    t0, t0, 4
    slli    t3, a6, 2
    add     t1, t1, t3              # b_rows += 4 hang
    blt     t0, a4, .Lf32_j
    addi    a7, a7, 4
    slli    t3, a6, 2
    add     a0, a0, t3
    slli    t3, a4, 4
    add     a2, a2, t3
    blt     a7, a3, .Lf32_i
    ret
    .size matmul_f32, .-matmul_f32
