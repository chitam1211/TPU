#!/usr/bin/env python3
"""Matrix instruction test in C for the instructions the matmul programs (run_matrix_sw.py) do not
use, with a golden model written from the specification (RISC-V Matrix Specification Proposal
v0.6.0, spec/integer_ew.adoc, float_ew.adoc), not from the RTL.

Kernel ew (one program per case, random M x N tile, M, N in 1..4):
  ACC1 <- X (mlce32), ACC2 <- Y (mlce32), then for every operation  md = ms2 op ms1  with
  ms2 = ACC1, ms1 = ACC2 (or the row ms1[imm3] for .mv), msce32 of the result:
    integer .w.mm and .w.mv.i: madd msub mmul mmulh mmax mumax mmin mumin msrl msll msra
    fp32 .s.mm:                mfadd mfsub mfmul mfmax mfmin
  and two in-place operations at the end (md = ms2, then a .mv with md = ms1).
  Every word of the 4 x 4 output block is checked: the M x N tile against the model, the rest
  must stay 0 (msce32 writes only the tile).

Operand order of the subtractions (proposal PDF, chapter 5, page 44: "For matrix-vector
instructions, src2 is matrix and src1 is one row of matrix ... msub performs the subtraction of
src2 from src1", with the vector in ms1[imm3], so src1 = ms1, src2 = ms2):
  msub           md = ms1 - ms2 (stated by the specification)
  mfsub          md = ms2 - ms1 (section 5.5.2, page 47, does not state the order; the matrix RTL
                 designer confirmed ms2 - ms1, 2026-11-28); --mfsub ms1-ms2 checks the other order
Model choices where the specification is not explicit:
  shifts         ms2 shifted by ms1[4:0]
  mmulh          signed x signed, high 32 bits
  saturation     off, rounding RNE: xmsaten and xmfrm reset to 0 and no instruction writes them
                 (a single mode by design, confirmed by the matrix RTL designer)
  mfmax / mfmin  RISC-V F rules: one NaN -> the other operand, two NaNs -> canonical NaN, -0 < +0
  NaN results    canonical NaN 0x7fc00000
FP data mixes random values of every magnitude with +-0, +-inf, quiet and signalling NaNs,
subnormals, the largest finite value and near-cancelling pairs.

Usage (WSL, from kltn/):
  python3 scripts/run_matrix_ops.py --xif --random 200        # 200 ew cases on core_matrix_xif
  python3 scripts/run_matrix_ops.py --xif --tag t_ops --random 20
Results: reports/matrix_sw/results_<tag>.csv; programs in sim/build/matrix_sw/<tag>/<case>/ (with
mem.hex, sim.log and expect.txt like run_matrix_sw.py, so tb/soc_xif/bd_cases.py can use them).
"""
import argparse
import csv
import random
import shutil
import subprocess
import sys
from fractions import Fraction
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from run_matrix_regress import sources  # noqa: E402
from run_matrix_sw import TOOL, SW, b2frac, frac_to_f32, run  # noqa: E402
import gen_matrix_regress as G  # noqa: E402   instruction encoders, to cross-check the C macros

CFLAGS = ["-march=rv32i", "-mabi=ilp32", "-O2", "-ffreestanding", "-nostdlib", "-nostartfiles",
          "-mno-relax", "-Wall", "-Wextra", "-Werror"]
M32 = 0xFFFFFFFF
QNAN = 0x7FC00000
EW = ["madd", "msub", "mmul", "mmulh", "mmax", "mumax", "mmin", "mumin", "msrl", "msll", "msra"]
FEW = ["mfadd", "mfsub", "mfmul", "mfmax", "mfmin"]
ACC1, ACC2, ACC3 = 5, 6, 7


# ---------------------------------------------------------------- golden model (specification)
def s32(v):
    return v - (1 << 32) if v >> 31 else v


def ew_int(op, b, a, msub_order):
    """b = ms2 element, a = ms1 element (32-bit words); no saturation."""
    if op == "madd":
        return (b + a) & M32
    if op == "msub":
        return ((b - a) if msub_order == "ms2-ms1" else (a - b)) & M32
    if op == "mmul":
        return (s32(b) * s32(a)) & M32
    if op == "mmulh":
        return ((s32(b) * s32(a)) >> 32) & M32
    if op == "mmax":
        return b if s32(b) > s32(a) else a
    if op == "mumax":
        return b if b > a else a
    if op == "mmin":
        return b if s32(b) < s32(a) else a
    if op == "mumin":
        return b if b < a else a
    if op == "msrl":
        return b >> (a & 31)
    if op == "msll":
        return (b << (a & 31)) & M32
    if op == "msra":
        return (s32(b) >> (a & 31)) & M32
    raise ValueError(op)


def is_nan(x):
    return (x & 0x7F800000) == 0x7F800000 and (x & 0x7FFFFF) != 0


def is_inf(x):
    return (x & 0x7FFFFFFF) == 0x7F800000


def is_zero(x):
    return (x & 0x7FFFFFFF) == 0


def f_add(a, b):
    if is_nan(a) or is_nan(b):
        return QNAN
    if is_inf(a) or is_inf(b):
        if is_inf(a) and is_inf(b) and (a ^ b) >> 31:
            return QNAN                                   # +inf + -inf
        return a if is_inf(a) else b
    exact = b2frac(a) + b2frac(b)
    if exact == 0:                                       # RNE: -0 only for (-0) + (-0)
        return 0x80000000 if (a >> 31 and b >> 31 and is_zero(a) and is_zero(b)) else 0
    return frac_to_f32(exact)


def f_mul(a, b):
    if is_nan(a) or is_nan(b):
        return QNAN
    sign = (a ^ b) & 0x80000000
    if is_inf(a) or is_inf(b):
        return QNAN if (is_zero(a) or is_zero(b)) else sign | 0x7F800000
    if is_zero(a) or is_zero(b):
        return sign
    r = frac_to_f32(b2frac(a) * b2frac(b))
    return r if r & 0x7FFFFFFF else sign | r                 # underflow to zero keeps the sign


def f_lt(a, b):
    """a < b for non-NaN values, with -0 < +0"""
    fa, fb = (float("-inf") if a == 0xFF800000 else float("inf") if a == 0x7F800000 else b2frac(a),
              float("-inf") if b == 0xFF800000 else float("inf") if b == 0x7F800000 else b2frac(b))
    if fa == fb:
        return (a >> 31) > (b >> 31)                     # equal values: only -0 vs +0 differ
    return fa < fb


def f_minmax(a, b, want_max):
    if is_nan(a) and is_nan(b):
        return QNAN
    if is_nan(a):
        return b
    if is_nan(b):
        return a
    return (a if f_lt(b, a) else b) if want_max else (a if f_lt(a, b) else b)


def ew_fp(op, b, a, mfsub_order="ms2-ms1"):
    """b = ms2, a = ms1: mfadd b + a, mfsub b - a, mfmul b * a, mfmax / mfmin"""
    if op == "mfadd":
        return f_add(b, a)
    if op == "mfsub":
        return f_add(a, b ^ 0x80000000) if mfsub_order == "ms1-ms2" else f_add(b, a ^ 0x80000000)
    if op == "mfmul":
        return f_mul(b, a)
    if op == "mfmax":
        return f_minmax(b, a, True)
    if op == "mfmin":
        return f_minmax(b, a, False)
    raise ValueError(op)


# ---------------------------------------------------------------- data
SPECIAL_F = [0x00000000, 0x80000000, 0x7F800000, 0xFF800000, 0x7FC00000, 0xFFC00001, 0x7F800001,
             0xFFA00000, 0x00000001, 0x80000001, 0x007FFFFF, 0x00400000, 0x00800000, 0x80800000,
             0x7F7FFFFF, 0xFF7FFFFF, 0x3F800000, 0xBF800000]


def rnd_f(rng):
    r = rng.random()
    if r < 0.15:
        return rng.choice(SPECIAL_F)
    if r < 0.25:                                          # subnormal
        return (rng.getrandbits(1) << 31) | rng.randint(1, 0x7FFFFF)
    if r < 0.40:                                          # any exponent (overflow / underflow)
        return (rng.getrandbits(1) << 31) | (rng.randint(1, 254) << 23) | rng.getrandbits(23)
    return (rng.getrandbits(1) << 31) | (rng.randint(110, 145) << 23) | rng.getrandbits(23)


def rnd_i(rng):
    r = rng.random()
    if r < 0.2:
        return rng.choice([0, 1, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000, 0x80000001, 31, 32, 33])
    if r < 0.5:
        return rng.randint(-40, 40) & M32                # small values, small shift amounts
    return rng.getrandbits(32)


def near_cancel(rng, x):
    """y with x + y (or x - y) cancelling most bits"""
    return (x ^ 0x80000000) + rng.randint(-2, 2) & M32 if not (is_nan(x) or is_inf(x)) else x


# ---------------------------------------------------------------- program generation
def make_ew(name, rng, M, N, msub_order, mfsub_order):
    X = [[rnd_i(rng) for _ in range(4)] for _ in range(4)]
    Y = [[rnd_i(rng) for _ in range(4)] for _ in range(4)]
    XF = [[rnd_f(rng) for _ in range(4)] for _ in range(4)]
    YF = [[near_cancel(rng, XF[i][j]) if rng.random() < 0.15 else rnd_f(rng) for j in range(4)] for i in range(4)]
    ops = []                                              # (label, kind, func4, md, ms2, ms1, imm3)
    for f4, op in enumerate(EW):
        ops.append((f"{op}.w.mm", "int", f4, ACC3, ACC1, ACC2, 7))
    for f4, op in enumerate(EW):
        ops.append((f"{op}.w.mv.i", "int", f4, ACC3, ACC1, ACC2, rng.randrange(M)))
    for f4, op in enumerate(FEW):
        ops.append((f"{op}.s.mm", "fp", f4, ACC3, ACC1, ACC2, 7))
    # in place: md = ms2 (madd), then a .mv with md = ms1 (msub)
    ops.append(("madd.w.mm md=ms2", "int", 0, ACC1, ACC1, ACC2, 7))
    ops.append(("msub.w.mv.i md=ms1", "int", 1, ACC2, ACC1, ACC2, rng.randrange(M)))

    # golden: simulate the registers over the tile
    def tile(src):
        return [[src[i][j] for j in range(N)] for i in range(M)]
    regs_int = {ACC1: tile(X), ACC2: tile(Y)}
    regs_fp = {ACC1: tile(XF), ACC2: tile(YF)}
    expect, lines = [], []
    for k, (label, kind, f4, md, ms2, ms1, imm3) in enumerate(ops):
        regs = regs_fp if kind == "fp" else regs_int
        b, a = regs[ms2], regs[ms1]
        res = [[0] * N for _ in range(M)]
        for i in range(M):
            for j in range(N):
                av = a[imm3][j] if imm3 != 7 else a[i][j]
                res[i][j] = ew_fp(FEW[f4], b[i][j], av, mfsub_order) if kind == "fp" else ew_int(EW[f4], b[i][j], av, msub_order)
        regs[md] = res
        expect.append((label, [res[i][j] if i < M and j < N else 0 for i in range(4) for j in range(4)], "OUT", 16 * k))
        if kind == "fp":
            lines.append(f"    MFEW_S_MM({f4}, {md}, {ms2}, {ms1});")
        else:
            lines.append(f"    MEW_W({f4}, {md}, {ms2}, {ms1}, {imm3});")
        lines.append(f"    MSCE32({md}, OUT + {16 * k}, 16);")
        if k == len(EW) * 2 - 1:                          # fp operations on their own data
            lines.append("    MLCE32(ACC1, XF, 16);\n    MLCE32(ACC2, YF, 16);")
        if k == len(EW) * 2 + len(FEW) - 1:               # back to the integer data
            lines.append("    MLCE32(ACC1, X, 16);\n    MLCE32(ACC2, Y, 16);")

    def arr(nm, rows):
        return f"const uint32_t {nm}[16] __attribute__((aligned(4))) = {{{', '.join(f'0x{v:08x}u' for r in rows for v in r)}}};\n"
    src = ("#include <stdint.h>\n#include \"matrix_ops.h\"\n" + arr("X", X) + arr("Y", Y) + arr("XF", XF) + arr("YF", YF)
           + f"uint32_t OUT[{16 * len(ops)}] __attribute__((aligned(4)));\n"
           + "int main(void)\n{\n"
           + f"    MSETTILEM({M});\n    MSETTILEN({N});\n"
           + "    MLCE32(ACC1, X, 16);\n    MLCE32(ACC2, Y, 16);\n"
           + "\n".join(lines) + "\n    return 0;\n}\n")
    # instruction words the C macros must produce (gen_matrix_regress.py encoders)
    enc = [G.mfew(f4, md, ms1, ms2) if kind == "fp" else G.mew(f4, md, ms1, ms2, imm3)
           for _, kind, f4, md, ms2, ms1, imm3 in ops]
    return src, expect, enc


MAC_NAMES = ["mmaccu", "mmaccus", "mmaccsu", "mmacc"]
CANARY = 0xA5


def make_mac(name, rng, M, N, K, K32):
    """mmacc{u,us,su,}.w.b: md = md + ms1 * ms2^T from an accumulator loaded with mlce32 (C0),
    ms1 = TR0 (A, M x K bytes, mlae8), ms2 = TR1 (Bt, N x K bytes, mlbe8). Signedness from the
    specification's comments: mmaccu both unsigned, mmaccus ms1 unsigned / ms2 signed, mmaccsu
    ms1 signed / ms2 unsigned, mmacc both signed; 32-bit wrap-around (no saturation).
    Then store round trips into areas filled with 0xA5 (only the tile may change):
    msae8 TR0 (M x K bytes), msbe8 TR1 (N x K bytes), and with mtilek = K32 (1..4)
    mlae32 / msae32 through TR2 (M x K32 words), mlbe32 / msbe32 through TR3 (N x K32 words)."""
    A = [[rng.getrandbits(8) for _ in range(K)] for _ in range(M)]
    Bt = [[rng.getrandbits(8) for _ in range(K)] for _ in range(N)]
    C0 = [[rng.getrandbits(32) for _ in range(N)] for _ in range(M)]
    A32 = [[rng.getrandbits(32) for _ in range(K32)] for _ in range(M)]
    B32 = [[rng.getrandbits(32) for _ in range(K32)] for _ in range(N)]
    s8 = lambda v: v - 256 if v & 0x80 else v          # noqa: E731
    expect = []
    for v, op in enumerate(MAC_NAMES):
        sa, sb = v in (2, 3), v in (1, 3)                 # ms1 (A) signed, ms2 (B) signed
        res = [[(C0[i][j] + sum((s8(A[i][k]) if sa else A[i][k]) * (s8(Bt[j][k]) if sb else Bt[j][k])
                                for k in range(K))) & M32 for j in range(N)] for i in range(M)]
        expect.append((f"{op}.w.b", [res[i][j] if i < M and j < N else 0 for i in range(4) for j in range(4)], "OUT", 16 * v))

    def bytes_area(rows, nrows, ncols):                   # 4 rows x 16 bytes, tile replaced
        b = [CANARY] * 64
        for i in range(nrows):
            for k in range(ncols):
                b[16 * i + k] = rows[i][k]
        return [int.from_bytes(bytes(b[w:w + 4]), "little") for w in range(0, 64, 4)]

    def words_area(rows, nrows, ncols):
        wds = [CANARY * 0x01010101] * 16
        for i in range(nrows):
            for k in range(ncols):
                wds[4 * i + k] = rows[i][k]
        return wds
    expect += [("msae8", bytes_area(A, M, K), "SA8", 0), ("msbe8", bytes_area(Bt, N, K), "SB8", 0),
               ("msae32", words_area(A32, M, K32), "SA32", 0), ("msbe32", words_area(B32, N, K32), "SB32", 0)]

    def arr8(nm, rows):
        b = [0] * 64
        for i, r in enumerate(rows):
            b[16 * i:16 * i + len(r)] = r
        return f"const uint8_t {nm}[64] __attribute__((aligned(4))) = {{{', '.join(str(x) for x in b)}}};\n"

    def arr32(nm, rows, width):
        wds = [0] * (4 * width)
        for i, r in enumerate(rows):
            wds[width * i:width * i + len(r)] = r
        return f"const uint32_t {nm}[{4 * width}] __attribute__((aligned(4))) = {{{', '.join(f'0x{x:08x}u' for x in wds)}}};\n"
    imm = rng.random() < 0.5                              # msettile{m,n,k}i instead of the rs1 forms
    sfx = "I" if imm else ""
    lines = [f"    MSETTILEM{sfx}({M});", f"    MSETTILEN{sfx}({N});", f"    MSETTILEK{sfx}({K});",
             "    MLAE8(TR0, A, 16);", "    MLBE8(TR1, Bt, 16);"]
    for v in range(4):
        lines += ["    MLCE32(ACC1, C0, 16);", f"    MX_MMAC({v}, ACC1, TR0, TR1);",
                  f"    MSCE32(ACC1, OUT + {16 * v}, 16);"]
    lines += ["    MX_LS(0, 1, MX_E8, TR0, (uint8_t *)SA8, 16);", "    MX_LS(1, 1, MX_E8, TR1, (uint8_t *)SB8, 16);",
              f"    MSETTILEK{sfx}({K32});", "    MLAE32(TR2, A32, 16);", "    MLBE32(TR3, B32, 16);",
              "    MX_LS(0, 1, MX_E32, TR2, (uint32_t *)SA32, 16);", "    MX_LS(1, 1, MX_E32, TR3, (uint32_t *)SB32, 16);"]
    fill = ", ".join(["0xa5a5a5a5u"] * 16)
    src = ("#include <stdint.h>\n#include \"matrix_ops.h\"\n" + arr8("A", A) + arr8("Bt", Bt)
           + arr32("C0", C0, 4) + arr32("A32", A32, 4) + arr32("B32", B32, 4)
           + f"uint32_t OUT[64] __attribute__((aligned(4)));\n"
           + "".join(f"uint32_t {nm}[16] __attribute__((aligned(4))) = {{{fill}}};\n" for nm in ("SA8", "SB8", "SA32", "SB32"))
           + "int main(void)\n{\n" + "\n".join(lines) + "\n    return 0;\n}\n")
    enc = [G.mmac(v, ACC1, 0, 1) for v in range(4)]
    return src, expect, enc


SLIDES = {5: "mrslidedown", 6: "mrslideup", 7: "mcslidedown.w", 8: "mcslideup.w"}


def make_misc(name, rng, M, N):
    """Data moves (spec/mslide.adoc, data_move.adoc, data_move_gpr.adoc), on accumulators with a
    4 x 4 tile so that whole registers are observed with msce32:
      slides of ACC1 = X by imm3 0..7 (only log2(4) = 2 bits used), zero fill:
        mrslidedown md[i,:] = ms1[i+s,:]   mrslideup md[i,:] = ms1[i-s,:]
        mcslidedown.w md[:,j] = ms1[:,j+s] mcslideup.w md[:,j] = ms1[:,j-s]
      mmov.mm ACC <- ACC, mmov.mm ACC <- TR (TR2 loaded by mlae32, 4 x 4 words),
      mmovw.m.x into ACC1 (3 elements, index = row * 4 + column), then msce32 of ACC1,
      mmovw.x.m of 4 elements into a GPR (stored by C),
      mdupw.m.x with an M x N tile: the stored tile holds the value, the rest stays 0."""
    X = [[rng.getrandbits(32) for _ in range(4)] for _ in range(4)]
    A32 = [[rng.getrandbits(32) for _ in range(4)] for _ in range(4)]
    expect, lines, enc = [], ["    MSETTILEM(4);", "    MSETTILEN(4);", "    MSETTILEK(4);",
                              "    MLCE32(ACC1, X, 16);", "    MLAE32(TR2, A32, 16);"], []
    blk = 0

    def out(label, rows4):
        nonlocal blk
        expect.append((label, [v for r in rows4 for v in r], "OUT", 16 * blk))
        lines.append(f"    MSCE32(ACC3, OUT + {16 * blk}, 16);" if not label.startswith("mmovw.m.x")
                     else f"    MSCE32(ACC1, OUT + {16 * blk}, 16);")
        blk += 1
    for f4 in (5, 6, 7, 8):
        for imm in sorted({rng.randrange(4), rng.randrange(4, 8)}):
            s = imm & 3
            if f4 == 5:
                r = [X[i + s] if i + s < 4 else [0] * 4 for i in range(4)]
            elif f4 == 6:
                r = [X[i - s] if i >= s else [0] * 4 for i in range(4)]
            elif f4 == 7:
                r = [[X[i][j + s] if j + s < 4 else 0 for j in range(4)] for i in range(4)]
            else:
                r = [[X[i][j - s] if j >= s else 0 for j in range(4)] for i in range(4)]
            lines.append(f"    MSLIDE({f4}, ACC3, ACC1, {imm});")
            enc.append(G.mslide(f4, ACC3, ACC1, imm))
            out(f"{SLIDES[f4]} {imm}", r)
    lines.append("    MMOV_MM(ACC3, ACC1);")
    enc.append(G.mmov_mm(ACC3, ACC1))
    out("mmov.mm acc<-acc", X)
    lines.append("    MMOV_MM(ACC3, TR2);")
    enc.append(G.mmov_mm(ACC3, 2))
    out("mmov.mm acc<-tr", A32)
    Xw = [row[:] for row in X]
    for idx in rng.sample(range(16), 3):
        v = rng.getrandbits(32)
        Xw[idx // 4][idx % 4] = v
        lines.append(f"    MMOVW_M_X(ACC1, 0x{v:08x}u, {idx});")
    out("mmovw.m.x", Xw)
    gidx = [rng.randrange(16) for _ in range(4)]
    for k, idx in enumerate(gidx):
        lines.append(f"    {{ uint32_t v; MMOVW_X_M(v, ACC1, {idx}); OUTW[{k}] = v; }}")
    expect.append(("mmovw.x.m", [Xw[i // 4][i % 4] for i in gidx], "OUTW", 0))
    v = rng.getrandbits(32)
    lines += [f"    MSETTILEM({M});", f"    MSETTILEN({N});", f"    MDUPW_M_X(ACC3, 0x{v:08x}u);"]
    out(f"mdupw.m.x {M}x{N}", [[v if i < M and j < N else 0 for j in range(4)] for i in range(4)])

    def arr(nm, rows):
        return f"const uint32_t {nm}[16] __attribute__((aligned(4))) = {{{', '.join(f'0x{x:08x}u' for r in rows for x in r)}}};\n"
    src = ("#include <stdint.h>\n#include \"matrix_ops.h\"\n" + arr("X", X) + arr("A32", A32)
           + f"uint32_t OUT[{16 * blk}] __attribute__((aligned(4)));\nvolatile uint32_t OUTW[4];\n"
           + "int main(void)\n{\n" + "\n".join(lines) + "\n    return 0;\n}\n")
    return src, expect, enc


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dut", default="core_matrix")
    ap.add_argument("--core", default=None)
    ap.add_argument("--xif", action="store_true", help="CV-X-IF version (core_matrix_xif), the design inside the SoC")
    ap.add_argument("--tag", default=None, help="default ops_<dut>")
    ap.add_argument("--random", type=int, default=20, metavar="N", help="number of cases of each kernel (default 20)")
    ap.add_argument("--kernels", nargs="+", choices=("ew", "mac", "misc"), default=["ew", "mac", "misc"])
    ap.add_argument("--seed", type=int, default=11)
    ap.add_argument("--msub", choices=("ms1-ms2", "ms2-ms1"), default="ms1-ms2",
                    help="operand order of msub in the model (default ms1-ms2, as the specification states)")
    ap.add_argument("--mfsub", choices=("ms1-ms2", "ms2-ms1"), default="ms2-ms1",
                    help="operand order of mfsub in the model (default ms2-ms1, as the matrix RTL designer confirmed)")
    a = ap.parse_args()
    if a.xif:
        a.dut, a.core = "core_matrix_xif", a.core or "uut.u_core"
    tag = a.tag or f"ops_{a.dut}"
    work = ROOT / "sim" / "build" / "matrix_sw" / tag
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)
    sim = work / "tb.out"
    comp = subprocess.run(["iverilog", "-g2012", "-Wno-timescale", f"-DDUT={a.dut}"] +
                          ([f"-DCORE={a.core}"] if a.core else []) + ["-s", "tb_matrix_regress", "-o", str(sim)] +
                          sources([], xif=a.xif), capture_output=True, text=True)
    if comp.returncode:
        sys.exit("testbench compile failed:\n" + comp.stdout + comp.stderr)

    rng = random.Random(a.seed)
    w = max(2, len(str(a.random - 1)))
    rows, fails = [], 0
    per_op_bad = {}
    jobs = [(kern, c) for c in range(a.random) for kern in a.kernels]
    for kern, c in jobs:
        M, N = rng.randint(1, 4), rng.randint(1, 4)
        if kern == "ew":
            name = f"ew{c:0{w}d}_{M}x{N}"
            src, expect, enc = make_ew(name, rng, M, N, a.msub, a.mfsub)
            def sel(x):                                       # element-wise: func3 001
                return x & 0x7F == 0x2B and (x >> 12) & 7 == 1
        elif kern == "misc":
            name = f"misc{c:0{w}d}_{M}x{N}"
            src, expect, enc = make_misc(name, rng, M, N)
            def sel(x):                                       # mmov.mm and slides: uop 11, func4 1, 5-8
                return x & 0x7F == 0x2B and (x >> 12) & 7 == 0 and (x >> 26) & 3 == 3 and x >> 28 in (1, 5, 6, 7, 8)
        else:
            K, K32 = rng.randint(1, 16), rng.randint(1, 4)
            name = f"mac{c:0{w}d}_{M}x{N}x{K}"
            src, expect, enc = make_mac(name, rng, M, N, K, K32)
            def sel(x):                                       # integer matmul: func4 0001, uop 10
                return x & 0x7F == 0x2B and (x >> 12) & 7 == 0 and x >> 28 == 1 and (x >> 26) & 3 == 2
        d = work / name
        d.mkdir()
        (d / "case.c").write_text(src)
        elf = d / "prog.elf"
        run([TOOL + "gcc", *CFLAGS, f"-I{SW}", "-T", str(SW / "link.ld"), str(SW / "start.S"),
             str(d / "case.c"), "-o", str(elf)])
        run([TOOL + "objcopy", "-O", "verilog", "--verilog-data-width=1", str(elf), str(d / "mem.hex")])
        dis = run([TOOL + "objdump", "-d", str(elf)])
        (d / "prog.dis").write_text(dis)
        words = [int(l.split("\t")[1].strip(), 16) for l in dis.splitlines()
                 if l.count("\t") >= 2 and l.split("\t")[1].strip() and
                 all(ch in "0123456789abcdef" for ch in l.split("\t")[1].strip())]
        ew_words = [x for x in words if sel(x)]
        if ew_words != enc:
            sys.exit(f"{name}: instruction words of the C macros differ from gen_matrix_regress.py:\n"
                     f"  C   {[hex(x) for x in ew_words]}\n  ref {[hex(x) for x in enc]}")
        syms = {l.split()[2]: int(l.split()[0], 16) for l in run([TOOL + "nm", str(elf)]).splitlines()
                if len(l.split()) == 3}
        checks = [("C", f"{label}[{i}]", syms[sym] + 4 * (off + i), v)
                  for label, vals, sym, off in expect for i, v in enumerate(vals)]
        (d / "expect.txt").write_text(
            f"# {name}: kernel {kern}, M={M} N={N}, model of {Path(__file__).name} (msub {a.msub}, mfsub {a.mfsub})\n"
            + "".join(f"{t} 0x{addr:x} 0x{v:08x}\n" for t, _, addr, v in checks))
        res = subprocess.run(["vvp", "-n", str(sim), f"+mem={d / 'mem.hex'}", "+max_cycles=2000000"],
                             capture_output=True, text=True, cwd=d)
        (d / "sim.log").write_text(res.stdout + res.stderr)
        mem, done = {}, None
        for line in res.stdout.splitlines():
            if line.startswith("STATE mem"):
                k, v = line[9:].split()
                mem[int(k, 16)] = int(v, 16)
            elif line.startswith("MATRIX_REGRESS_DONE"):
                done = dict(kv.split("=") for kv in line.split()[1:])
        bad = []
        if done is None:
            bad.append("no MATRIX_REGRESS_DONE: " + ((res.stdout + res.stderr).strip().splitlines() or ["?"])[-1])
        else:
            for _, label, addr, v in checks:
                got = mem.get(addr, 0)
                if got != v:
                    bad.append(f"{label} got {got:08x} expected {v:08x}")
                    op = label.split("[")[0]
                    per_op_bad[op] = per_op_bad.get(op, 0) + 1
        status = "PASS" if not bad else "FAIL"
        fails += status != "PASS"
        print(f"{name:10s} {status}  M,N={M},{N}  words {len(checks) - len(bad)}/{len(checks)}"
              f"  cycles {done['cycles'] if done else ''}  matrix insns {done['matrix_insns'] if done else ''}")
        for b in bad[:4]:
            print("   ", b)
        rows.append([name, status, M, N, done["cycles"] if done else "", done["matrix_insns"] if done else "",
                     len(bad), len(checks)])
    if per_op_bad:
        print("wrong words per operation (all cases):")
        for op, n in sorted(per_op_bad.items(), key=lambda x: -x[1]):
            print(f"  {op:20s} {n}")
    rep = ROOT / "reports" / "matrix_sw"
    rep.mkdir(parents=True, exist_ok=True)
    with open(rep / f"results_{tag}.csv", "w", newline="") as f:
        wr = csv.writer(f)
        wr.writerow(["case", "status", "M", "N", "cycles", "matrix_insns", "errors", "words_checked"])
        wr.writerows(rows)
    print(f"results : reports/matrix_sw/results_{tag}.csv")
    print("MATRIX_OPS_PASS" if not fails else f"MATRIX_OPS_FAIL ({fails} of {len(rows)})")
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
