/* Matrix instructions not in matrix.h (RISC-V Matrix Specification Proposal v0.6.0), as
 * .insn macros for a stock GCC, same conventions as matrix.h (opcode custom-1, R-type layout:
 * func7 = inst[31:25], rs2 field = inst[24:20], rs1 field = inst[19:15], rd field = inst[11:7]).
 *
 * Element-wise layout: func4[31:28] uop[27:26] ctrl/imm3[25:23] ms2[22:20] s_size[19:18]
 * ms1[17:15] func3[14:12] = 001 d_size[11:10] md[9:7]. The spec writes the operands as
 * "op md, ms2, ms1"; the macros keep that order. Element-wise sources and destination are
 * accumulation registers (ACC0-ACC3).
 */
#ifndef MATRIX_OPS_H
#define MATRIX_OPS_H
#include "matrix.h"

/* Instruction with constant fields only and a given func3. */
#define MX_INSN3(f3, f7, rd, rs1, rs2) \
    __asm__ volatile(".insn r CUSTOM_1, %0, %1, x%2, x%3, x%4" \
                     :: "i"(f3), "i"(f7), "i"(rd), "i"(rs1), "i"(rs2) : "memory")

/* --- Integer element-wise .w (uop 01, s_size = d_size = 10). imm3 = 7: .mm (md = ms2 op ms1);
 *     imm3 = 0..3: .mv.i (md = ms2 op ms1[imm3], one row of ms1 for every row). func4:
 *     0 madd, 1 msub, 2 mmul, 3 mmulh, 4 mmax, 5 mumax, 6 mmin, 7 mumin, 8 msrl, 9 msll, 10 msra. */
#define MEW_W(f4, md, ms2, ms1, imm3) \
    MX_INSN3(1, ((f4) << 3) | (1 << 1) | (((imm3) >> 2) & 1), (MX_E32 << 3) | (md), \
             (MX_E32 << 3) | (ms1), (((imm3) & 3) << 3) | (ms2))
#define MEW_W_MM(f4, md, ms2, ms1)       MEW_W(f4, md, ms2, ms1, 7)
#define MEW_W_MV(f4, md, ms2, ms1, row)  MEW_W(f4, md, ms2, ms1, row)

/* --- FP32 element-wise .s.mm (uop 10, s_size = d_size = 10, imm3 = 7). func4:
 *     0 mfadd, 1 mfsub, 2 mfmul, 3 mfmax, 4 mfmin. (The .mv.i form is not implemented.) */
#define MFEW_S_MM(f4, md, ms2, ms1) \
    MX_INSN3(1, ((f4) << 3) | (2 << 1) | 1, (MX_E32 << 3) | (md), (MX_E32 << 3) | (ms1), (3 << 3) | (ms2))

/* --- msettile{k,m,n}i uimm10 (uop 00, inst[25] = 0): uimm10 in inst[24:15]. --- */
#define MSETTILE_I(f4, v) MX_INSN((f4) << 3, 0, (v) & 31, ((v) >> 5) & 31)
#define MSETTILEKI(v) MSETTILE_I(1, v)
#define MSETTILEMI(v) MSETTILE_I(2, v)
#define MSETTILENI(v) MSETTILE_I(3, v)

/* --- MISC (uop 11, func3 000). --- */
/* mmov.mm md, ms1: copy a whole register (tile or accumulator). */
#define MMOV_MM(md, ms1) MX_INSN((1 << 3) | (3 << 1), (md), (ms1), 0)
/* mmovw.m.x md, rs2, rs1: md[rs1 / 4][rs1 % 4] = rs2 (32-bit element index rs1). */
#define MMOVW_M_X(md, val, idx) \
    __asm__ volatile(".insn r CUSTOM_1, 0, %0, x%1, %2, %3" \
                     :: "i"((3 << 3) | (3 << 1) | 1), "i"((MX_E32 << 3) | (md)), "r"(idx), "r"(val) : "memory")
/* mmovw.x.m rd, ms2, rs1: rd = ms2[rs1 / 4][rs1 % 4]. */
#define MMOVW_X_M(rd_var, ms2, idx) \
    __asm__ volatile(".insn r CUSTOM_1, 0, %1, %0, %2, x%3" \
                     : "=r"(rd_var) : "i"((2 << 3) | (3 << 1)), "r"(idx), "i"((2 << 3) | (ms2)) : "memory")
/* mdupw.m.x md, rs2: every 32-bit element of md = rs2. */
#define MDUPW_M_X(md, val) \
    __asm__ volatile(".insn r CUSTOM_1, 0, %0, x%1, x0, %2" \
                     :: "i"((3 << 3) | (3 << 1)), "i"((MX_E32 << 3) | (md)), "r"(val) : "memory")
/* Slides by imm3 (zero fill): func4 5 mrslidedown, 6 mrslideup (rows, size field 00),
 * 7 mcslidedown.w, 8 mcslideup.w (32-bit columns, size fields 10). */
#define MSLIDE(f4, md, ms1, imm3) \
    MX_INSN(((f4) << 3) | (3 << 1) | (((imm3) >> 2) & 1), (((f4) >= 7 ? MX_E32 : 0) << 3) | (md), \
            (((f4) >= 7 ? MX_E32 : 0) << 3) | (ms1), ((imm3) & 3) << 3)

#endif
