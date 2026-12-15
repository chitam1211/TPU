/* matrix_mn.h - lenh ma tran bang MNEMONIC (inline asm), cung quy uoc va cung ma may voi matrix.h
 * (matrix.h dung .insn). Cac macro duoi day viet ten lenh that (mzero, msettilem, mlae8, ...) qua macro GNU as
 * trong asm/matrix_insn.inc (sinh tu encoder cua verify/matrix/ctest/tools/ctgen.py).
 *
 * Bien dich: gcc -I <sw/matrix> ...  (-I duoc gcc chuyen cho assembler de `.include "asm/matrix_insn.inc"` tim thay).
 * Thanh ghi ma tran viet thang ten: tr0..tr3 (tile), acc0..acc3 (accumulator), vd MLAE8(tr0, base, stride).
 * Moi macro la asm volatile + clobber "memory", gcc giu nguyen thu tu voi load / store xung quanh.
 */
#ifndef MATRIX_MN_H
#define MATRIX_MN_H

__asm__(".include \"asm/matrix_insn.inc\"");

#define MN_R(op, v)        __asm__ volatile(op " %0" :: "r"(v) : "memory")
#define MN_LS(op, md, base, stride) \
    __asm__ volatile(op " " #md ", (%0), %1" :: "r"(base), "r"(stride) : "memory")
#define MN_MM(op, md, ms1, ms2)  __asm__ volatile(op " " #md ", " #ms1 ", " #ms2 ::: "memory")

#define MSETTILEK(v)             MN_R("msettilek", v)
#define MSETTILEM(v)             MN_R("msettilem", v)
#define MSETTILEN(v)             MN_R("msettilen", v)
#define MLAE8(md, base, stride)  MN_LS("mlae8", md, base, stride)
#define MLBE8(md, base, stride)  MN_LS("mlbe8", md, base, stride)
#define MLAE32(md, base, stride) MN_LS("mlae32", md, base, stride)
#define MLBE32(md, base, stride) MN_LS("mlbe32", md, base, stride)
#define MSCE32(ms, base, stride) MN_LS("msce32", ms, base, stride)
#define MMACC_W_B(md, ms1, ms2)  MN_MM("mmacc.w.b", md, ms2, ms1)   /* mnemonic: md, ms2, ms1 */
#define MFMACC_S(md, ms1, ms2)   MN_MM("mfmacc.s", md, ms2, ms1)     /* mnemonic: md, ms2, ms1 */
#define MZERO(md)                __asm__ volatile("mzero " #md ::: "memory")

#endif
