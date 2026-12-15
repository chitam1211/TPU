/* Ban co core ma tran cua GEMM: wrapper mong, thuat toan nam trong matmul_gemm.c (GEMM_MATRIX).
 * Giu ten file nay cho scripts/run_matrix_sw.py, run_matrix_bench.py. Can -I <sw/matrix> khi bien dich
 * (matrix_mn.h .include "asm/matrix_insn.inc"). */
#define GEMM_MATRIX 1
#include "matmul_gemm.c"
