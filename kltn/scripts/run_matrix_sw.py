#!/usr/bin/env python3
"""Matrix software test: C programs using sw/matrix (matrix.h + tiled matmul_i8 / matmul_f32),
compiled with the stock riscv64-unknown-elf GCC, run on tb/matrix/tb_matrix_regress.sv.

Each case builds A (M x K) and B (K x N) at random, compiles a small main() calling the tiled
routine, runs it, and compares C in the dumped RAM with Python:
  int8 -> int32  exact integer product (mmacc.w.b, both signed);
  fp32           bit-exact model of the hardware: per 4-wide K chunk, column j adds the
                 products in order k = j, j+1, j+2, j+3 (mod 4) with one FMA rounding each
                 (round to nearest even), starting from the accumulator value.

Mixed cases (mix_f32 / mix_i8, sw/matrix/mixed.c) also run the RV32F unit of the core between
the matrix instructions: the FPU writes the A operand (scale, or quantise to int8), one step of an
independent scalar FP job follows every matrix multiply-accumulate (fmadd, fdiv, fsqrt, fmin,
fmax, flt, fmul, fadd), and the FPU reads every C tile right after the matrix store (fma, or
fcvt + fmul + fcvt). Every result word is checked against the bit-exact model below (RNE).

Usage (WSL, from kltn/):
  python3 scripts/run_matrix_sw.py              # all cases
  python3 scripts/run_matrix_sw.py i8_8x8x8 f32_10x10x10
  python3 scripts/run_matrix_sw.py --dut core_matrix_xif --core uut.u_core --extra 'rtl/xif/*'
  python3 scripts/run_matrix_sw.py --xif --random 20 --random-mix 10   # + random sizes
Results: reports/matrix_sw/results_<tag>.csv; programs and logs in sim/build/matrix_sw/<tag>/.
"""
import argparse
import csv
import glob
import math
import random
import shutil
import struct
import subprocess
import sys
from fractions import Fraction
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from run_matrix_regress import sources  # noqa: E402

SW = ROOT / "sw" / "matrix"
TOOL = "riscv64-unknown-elf-"
CFLAGS = ["-march=rv32i", "-mabi=ilp32", "-O2", "-ffreestanding", "-nostdlib", "-nostartfiles",
          "-mno-relax", "-Wall", "-Wextra", "-Werror"]
# mixed cases: F instructions; no contraction except the explicit fmaf; sqrt as one instruction
CFLAGS_MIX = ["-march=rv32if_zicsr" if f == "-march=rv32i" else f for f in CFLAGS] + \
             ["-ffp-contract=off", "-fno-math-errno"]

# name: (type, M, N, K)
CASES = {
    "i8_user4x4":   ("i8", 4, 4, 4),     # the 4x4 example from the discussion
    "i8_8x8x8":     ("i8", 8, 8, 8),
    "i8_10x10x10":  ("i8", 10, 10, 10),
    "i8_6x9x7":     ("i8", 6, 9, 7),
    "i8_5x3x20":    ("i8", 5, 3, 20),    # K > 16: two K chunks
    "i8_8x8x33":    ("i8", 8, 8, 33),    # three K chunks, short tail
    "f32_4x4x4":    ("f32", 4, 4, 4),
    "f32_8x8x8":    ("f32", 8, 8, 8),
    "f32_10x10x10": ("f32", 10, 10, 10),
    "f32_5x7x9":    ("f32", 5, 7, 9),
    # scalar FPU + matrix unit (sw/matrix/mixed.c)
    "mix_f32_4x4x4":  ("mix_f32", 4, 4, 4),
    "mix_f32_7x6x9":  ("mix_f32", 7, 6, 9),
    "mix_f32_9x5x13": ("mix_f32", 9, 5, 13),
    "mix_i8_4x4x16":  ("mix_i8", 4, 4, 16),
    "mix_i8_6x7x20":  ("mix_i8", 6, 7, 20),
    "mix_i8_9x9x33":  ("mix_i8", 9, 9, 33),
}


def add_random(n, seed):
    """n extra cases with random type and size (M, N 1..16, K 1..40), named rnd<k>_<type>_<M>x<N>x<K>."""
    r, w = random.Random(seed), max(2, len(str(n - 1)))
    names = []
    for k in range(n):
        kind = r.choice(("i8", "f32"))
        M, N, K = r.randint(1, 16), r.randint(1, 16), r.randint(1, 40)
        name = f"rnd{k:0{w}d}_{kind}_{M}x{N}x{K}"
        CASES[name] = (kind, M, N, K)
        names.append(name)
    return names


def add_random_mix(n, seed):
    """n extra mixed cases (M, N 1..12, K 1..24), named rndmix<k>_<type>_<M>x<N>x<K>."""
    r, w = random.Random(seed), max(2, len(str(n - 1)))
    names = []
    for k in range(n):
        kind = r.choice(("mix_i8", "mix_f32"))
        M, N, K = r.randint(1, 12), r.randint(1, 12), r.randint(1, 24)
        name = f"rndmix{k:0{w}d}_{kind[4:]}_{M}x{N}x{K}"
        CASES[name] = (kind, M, N, K)
        names.append(name)
    return names


USER_A = [[2, 3, 4, 5], [2, 3, 2, 3], [1, 2, 3, 4], [2, 3, 4, 5]]
USER_B = [[2, 3, 2, 5], [2, 3, 2, 3], [2, 2, 3, 5], [2, 3, 4, 5]]


# ---------- fp32 helpers ----------
def f2b(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def b2frac(b):
    return Fraction(struct.unpack("<f", struct.pack("<I", b))[0])


def frac_to_f32(x, neg_zero=False):
    """Round an exact rational to fp32 bits, round to nearest even (finite inputs only)."""
    if x == 0:
        return 0x80000000 if neg_zero else 0
    sign = 0x80000000 if x < 0 else 0
    x = abs(x)
    e = x.numerator.bit_length() - x.denominator.bit_length()
    if Fraction(2) ** e > x:
        e -= 1
    e = max(e, -126)                                  # subnormal range keeps e = -126
    q = x / Fraction(2) ** (e - 23)
    m = q.numerator // q.denominator
    rem = q - m
    if rem > Fraction(1, 2) or (rem == Fraction(1, 2) and m & 1):
        m += 1
    if m == 1 << 24:
        m, e = 1 << 23, e + 1
    if e > 127:
        return sign | 0x7F800000
    if m < 1 << 23:
        return sign | m                               # subnormal
    return sign | ((e + 127) << 23) | (m - (1 << 23))


def fma32(a, b, c):
    """fp32 a*b + c with one rounding (a, b, c bit patterns, finite)."""
    exact = b2frac(a) * b2frac(b) + b2frac(c)
    if exact == 0:
        psign = ((a ^ b) >> 31) & 1
        csign = (c >> 31) & 1
        return frac_to_f32(exact, neg_zero=bool(psign and csign))
    return frac_to_f32(exact)


def mul32(a, b):
    """fp32 a*b (RNE); an exact zero takes the XOR of the signs (IEEE 754), e.g. 0 * -x = -0"""
    return frac_to_f32(b2frac(a) * b2frac(b), neg_zero=bool((a ^ b) >> 31))


def add32(a, b):
    """fp32 a+b (RNE); an exact zero is -0 only for (-0) + (-0)"""
    return frac_to_f32(b2frac(a) + b2frac(b), neg_zero=bool(a >> 31 and b >> 31))


def div32(a, b):
    """fp32 a/b (RNE, b != 0); a zero quotient takes the XOR of the signs"""
    return frac_to_f32(b2frac(a) / b2frac(b), neg_zero=bool((a ^ b) >> 31))


def sqrt32(a):
    """fp32 sqrt of a positive finite value, correctly rounded (RNE)."""
    x = b2frac(a)
    num, d = x.numerator, x.denominator.bit_length() - 1      # x = num / 2^d
    if d % 2:
        num, d = num << 1, d + 1
    s = 30                                                    # r has >= 31 bits
    n = num << (2 * s)
    r = math.isqrt(n)
    v = Fraction(r) if r * r == n else Fraction(4 * r + 1, 4)  # inexact: strictly inside (r, r+1)
    return frac_to_f32(v / Fraction(2) ** (d // 2 + s))


def i2f32(v):
    """fcvt.s.w of a signed 32-bit word."""
    return frac_to_f32(Fraction(v - (1 << 32) if v >> 31 else v))


def f2i_rtz(a):
    """fcvt.w.s with rtz (C cast), saturating; as a 32-bit word."""
    v = int(b2frac(a))
    return max(-(1 << 31), min((1 << 31) - 1, v)) & 0xFFFFFFFF


def hexf(b):
    """C hex float literal with the exact value of fp32 bits b."""
    return float.hex(struct.unpack("<f", struct.pack("<I", b))[0]) + "f"


def job_ref(X, Y, alpha, T):
    """Golden model of job_step() in sw/matrix/mixed.c, T steps."""
    y, q, r = list(Y), [], []
    s, mn, mx, lt = 0, f2b(1e30), f2b(-1e30), 0
    for t in range(T):
        xv, yv = X[t], y[t]
        lt += b2frac(xv) < b2frac(yv)
        y[t] = fma32(alpha, xv, yv)
        q.append(div32(xv, yv))
        r.append(sqrt32(xv & 0x7FFFFFFF))
        s = add32(s, mul32(xv, xv))
        mn = xv if b2frac(xv) < b2frac(mn) else mn
        mx = xv if b2frac(xv) > b2frac(mx) else mx
    return y, q, r, [s, mn, mx, lt]


def ref_f32(A, B, M, N, K):
    C = [[0] * N for _ in range(M)]
    for i in range(M):
        for j in range(N):
            acc = 0                                   # mzero: +0.0
            for kb in range(0, K, 4):
                kt = min(4, K - kb)
                for r in range(4):                    # PE rows of column j % 4
                    kl = ((j % 4) + r) % 4
                    if kl < kt:
                        acc = fma32(A[i][kb + kl], B[kb + kl][j], acc)
            C[i][j] = acc
    return C


def ref_i8(A, B, M, N, K):
    return [[sum(A[i][k] * B[k][j] for k in range(K)) & 0xFFFFFFFF for j in range(N)] for i in range(M)]


# ---------- program generation ----------
def c_array(ctype, name, values, align=4):
    body = ", ".join(str(v) if ctype == "int8_t" else f"0x{v:08x}u" for v in values)
    return f"const {ctype} {name}[{len(values)}] __attribute__((aligned({align}))) = {{{body}}};\n"


def rnd_f32(rng, lo, hi, min_abs=0.0):
    """random fp32 bits: uniform(lo, hi), or random sign with |x| in [min_abs, hi) when min_abs > 0"""
    if min_abs:
        return f2b(rng.choice((-1, 1)) * rng.uniform(min_abs, hi))
    return f2b(rng.uniform(lo, hi))


def make_mixed(name, rng):
    """Program and golden words of a mix_f32 / mix_i8 case (sw/matrix/mixed.c)."""
    kind, M, N, K = CASES[name]

    def ceil(a, b):
        return -(-a // b)
    kc = 4 if kind == "mix_f32" else 16
    T = ceil(M, 4) * ceil(N, 4) * ceil(K, kc)          # one job step per multiply-accumulate
    X = [rnd_f32(rng, -4, 4, 2 ** -6) for _ in range(T)]
    Y = [rnd_f32(rng, -4, 4, 0.5) for _ in range(T)]
    alpha = rnd_f32(rng, -2, 2, 0.25)
    y, q, r, res = job_ref(X, Y, alpha, T)
    res.append(0x01)                                    # fcsr: only NX set, frm = RNE
    if kind == "mix_f32":
        A = [[rnd_f32(rng, -4, 4) for _ in range(K)] for _ in range(M)]
        B = [[rnd_f32(rng, -4, 4) for _ in range(N)] for _ in range(K)]
        sa, sc, bias = (rnd_f32(rng, -2, 2, 0.25) for _ in range(3))
        As = [[mul32(A[i][k], sa) for k in range(K)] for i in range(M)]
        Cm = ref_f32(As, B, M, N, K)
        D = [[fma32(Cm[i][j], sc, bias) for j in range(N)] for i in range(M)]
        bt = [B[k][j] for j in range(N) for k in range(K)]
        decl = [f"const float A[{M * K}] = {{{', '.join(hexf(v) for row in A for v in row)}}};\n",
                f"float As[{M * K}];\n",
                f"const float Bt[{N * K}] = {{{', '.join(hexf(v) for v in bt)}}};\n",
                f"float C[{M * N}];\n", f"float D[{M * N}];\n"]
        call = (f"mixed_f32(A, As, Bt, C, D, {M}, {N}, {K}, {K}, {hexf(sa)}, {hexf(sc)}, "
                f"{hexf(bias)}, &J);")
        words = {"As": [v for row in As for v in row], "C": [v for row in Cm for v in row],
                 "D": [v for row in D for v in row]}
    else:
        qs = f2b(31.75)                                 # |Af * qs| < 127: no clamping
        Af = [[rnd_f32(rng, -4, 4) for _ in range(K)] for _ in range(M)]
        B = [[rng.randint(-128, 127) for _ in range(N)] for _ in range(K)]
        sc = rnd_f32(rng, -2, 2, 2 ** -8)
        ld = (K + 3) & ~3
        A8 = [[f2i_rtz(mul32(Af[i][k], qs)) for k in range(K)] for i in range(M)]
        A8s = [[v - (1 << 32) if v >> 31 else v for v in row] for row in A8]
        Cm = ref_i8(A8s, B, M, N, K)
        F = [[mul32(i2f32(Cm[i][j]), sc) for j in range(N)] for i in range(M)]
        G = [[f2i_rtz(F[i][j]) for j in range(N)] for i in range(M)]
        a8 = [A8s[i][k] & 0xFF if k < K else 0 for i in range(M) for k in range(ld)]
        bt = [B[k][j] if k < K else 0 for j in range(N) for k in range(ld)]
        decl = [f"const float Af[{M * K}] = {{{', '.join(hexf(v) for row in Af for v in row)}}};\n",
                f"int8_t A8[{M * ld}] __attribute__((aligned(4)));\n",
                c_array("int8_t", "Bt", bt),
                f"int32_t C[{M * N}];\n", f"float F[{M * N}];\n", f"int32_t G[{M * N}];\n"]
        call = f"mixed_i8(Af, A8, Bt, C, F, G, {M}, {N}, {K}, {ld}, {hexf(qs)}, {hexf(sc)}, &J);"
        words = {"A8": [int.from_bytes(bytes(a8[w:w + 4]), "little") for w in range(0, len(a8), 4)],
                 "C": [v for row in Cm for v in row], "F": [v for row in F for v in row],
                 "G": [v for row in G for v in row]}
    words.update({"Y": y, "Q": q, "R": r, "RES": res})
    src = ["#include <stdint.h>\n#include \"mixed.h\"\n", *decl,
           f"const float X[{T}] = {{{', '.join(hexf(v) for v in X)}}};\n",
           f"float Y[{T}] = {{{', '.join(hexf(v) for v in Y)}}};\n",
           f"float Q[{T}];\nfloat R[{T}];\nuint32_t RES[5];\n",
           f"job_t J = {{X, Y, Q, R, {hexf(alpha)}, 0.0f, {hexf(f2b(1e30))}, {hexf(f2b(-1e30))}, 0, 0}};\n",
           "static uint32_t bits(float f) { union { float f; uint32_t u; } v = { f }; return v.u; }\n",
           f"int main(void) {{\n    {call}\n"
           "    RES[0] = bits(J.s); RES[1] = bits(J.mn); RES[2] = bits(J.mx); RES[3] = (uint32_t)J.lt;\n"
           "    RES[4] = read_fcsr();\n    return 0;\n}\n"]
    return "".join(src), words, (M, N, K)


def make_case(name, rng):
    kind, M, N, K = CASES[name]
    if kind.startswith("mix_"):
        return make_mixed(name, rng)
    if kind == "i8":
        if name == "i8_user4x4":
            A, B = USER_A, USER_B
        else:
            A = [[rng.randint(-128, 127) for _ in range(K)] for _ in range(M)]
            B = [[rng.randint(-128, 127) for _ in range(N)] for _ in range(K)]
        ld = (K + 3) & ~3                              # word-aligned rows
        expect = ref_i8(A, B, M, N, K)
        ctype, func, ctype_c = "int8_t", "matmul_i8", "int32_t"
    else:
        A = [[f2b(rng.uniform(-4, 4)) for _ in range(K)] for _ in range(M)]
        B = [[f2b(rng.uniform(-4, 4)) for _ in range(N)] for _ in range(K)]
        ld = K
        expect = ref_f32(A, B, M, N, K)
        ctype, func, ctype_c = "uint32_t", "matmul_f32", "uint32_t"
    pad = 0
    a_flat = [A[i][k] if k < K else pad for i in range(M) for k in range(ld)]
    bt_flat = [B[k][j] if k < K else pad for j in range(N) for k in range(ld)]
    src = ["#include <stdint.h>\n",
           f"void {func}(const {ctype} *, const {ctype} *, {ctype_c} *, int, int, int, int);\n",
           c_array(ctype, "A", a_flat), c_array(ctype, "Bt", bt_flat),
           f"{ctype_c} C[{M * N}] __attribute__((aligned(4)));\n",
           f"int main(void) {{ {func}(A, Bt, C, {M}, {N}, {K}, {ld}); return 0; }}\n"]
    return "".join(src), {"C": [v for row in expect for v in row]}, (M, N, K)


def coverage(rows, a):
    """Summary of what the run covered (types, tile tails, K chunks, words checked), for the report."""
    kc = {"i8": 16, "mix_i8": 16, "f32": 4, "mix_f32": 4}
    out = [f"matrix_sw coverage: {len(rows)} cases, dut {a.dut}, seed {a.seed}, random {a.random} "
           f"(rseed {a.rseed}), random-mix {a.random_mix} (rseed {a.rseed + 1})",
           f"  {'type':8s} {'cases':>6s} {'PASS':>6s} {'M|N tail':>9s} {'K tail':>7s} {'K>1 chunk':>9s} "
           f"{'1 tile':>6s} {'max MxNxK':>10s} {'words':>8s} {'scalar':>7s} {'cycles':>10s} {'mx insns':>9s}"]
    tot = [0] * 7
    for t in ("i8", "f32", "mix_i8", "mix_f32"):
        rs = [r for r in rows if r[8] == t]
        if not rs:
            continue
        k = kc[t]
        n_pass = sum(r[1] == "PASS" for r in rs)
        mn_tail = sum(r[2] % 4 != 0 or r[3] % 4 != 0 for r in rs)        # partial 4-row/col tile
        k_tail = sum(r[4] % k != 0 for r in rs)                          # partial K chunk
        k_multi = sum(r[4] > k for r in rs)                              # accumulation over chunks
        one = sum(r[2] <= 4 and r[3] <= 4 and r[4] <= k for r in rs)     # a single tile
        big = max(rs, key=lambda r: r[2] * r[3] * r[4])
        words = sum(r[9] for r in rs)
        scal = sum(r[10] for r in rs)
        cyc = sum(int(r[5] or 0) for r in rs)
        mxi = sum(int(r[6] or 0) for r in rs)
        out.append(f"  {t:8s} {len(rs):6d} {n_pass:6d} {mn_tail:9d} {k_tail:7d} {k_multi:9d} {one:6d} "
                   f"{f'{big[2]}x{big[3]}x{big[4]}':>10s} {words:8d} {scal:7d} {cyc:10d} {mxi:9d}")
        for i, v in enumerate((len(rs), n_pass, words, scal, cyc, mxi, 0)):
            tot[i] += v
    out.append(f"  {'total':8s} {tot[0]:6d} {tot[1]:6d} {'':9s} {'':7s} {'':9s} {'':6s} {'':10s} "
               f"{tot[2]:8d} {tot[3]:7d} {tot[4]:10d} {tot[5]:9d}")
    out.append("  M|N tail: M or N not a multiple of 4; K tail: K not a multiple of the K chunk (16 int8, 4 fp32);"
               " K>1 chunk: accumulation over several K chunks; 1 tile: the whole product in one tile;"
               " words: result words checked against the golden model (scalar: FPU results)")
    return "\n".join(out) + "\n"


def run(cmd, **kw):
    res = subprocess.run(cmd, capture_output=True, text=True, **kw)
    if res.returncode:
        sys.exit(f"command failed: {' '.join(map(str, cmd))}\n{res.stdout}{res.stderr}")
    return res.stdout


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cases", nargs="*", help="case names (default: all)")
    ap.add_argument("--dut", default="core_matrix")
    ap.add_argument("--core", default=None)
    ap.add_argument("--extra", nargs="*", default=[])
    ap.add_argument("--tag", default=None)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--xif", action="store_true",
                    help="CV-X-IF version (core_matrix_xif, the design inside the SoC), tag core_matrix_xif")
    ap.add_argument("--random", type=int, default=0, metavar="N",
                    help="add N cases of random type and size (seed --rseed)")
    ap.add_argument("--rseed", type=int, default=7)
    ap.add_argument("--random-mix", type=int, default=0, metavar="N",
                    help="add N mixed scalar FPU + matrix cases of random type and size (seed --rseed + 1)")
    a = ap.parse_args()
    if a.xif:
        a.dut, a.core = "core_matrix_xif", a.core or "uut.u_core"
    rnd = add_random(a.random, a.rseed) if a.random else []
    rnd += add_random_mix(a.random_mix, a.rseed + 1) if a.random_mix else []
    tag = a.tag or a.dut
    work = ROOT / "sim" / "build" / "matrix_sw" / tag
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)

    extra = [str(Path(p).resolve()) for e in a.extra for p in sorted(glob.glob(str(ROOT / e)))]
    sim = work / "tb.out"
    comp = subprocess.run(["iverilog", "-g2012", "-Wno-timescale", f"-DDUT={a.dut}"] +
                          ([f"-DCORE={a.core}"] if a.core else []) + ["-s", "tb_matrix_regress", "-o", str(sim)] +
                          sources(extra, xif=a.xif), capture_output=True, text=True)
    if comp.returncode:
        sys.exit("testbench compile failed:\n" + comp.stdout + comp.stderr)

    rng = random.Random(a.seed)
    names = (a.cases or [n for n in CASES if n not in rnd]) + [n for n in rnd if n not in a.cases]
    rows, fails = [], 0
    for name in names:
        d = work / name
        d.mkdir()
        src, words, (M, N, K) = make_case(name, rng)
        mixed = CASES[name][0].startswith("mix_")
        (d / "case.c").write_text(src)
        elf = d / "prog.elf"
        run([TOOL + "gcc", *(CFLAGS_MIX if mixed else CFLAGS), f"-I{SW}", "-T", str(SW / "link.ld"),
             str(SW / "start.S"), str(SW / ("mixed.c" if mixed else "matmul.c")), str(d / "case.c"),
             "-o", str(elf)])
        run([TOOL + "objcopy", "-O", "verilog", "--verilog-data-width=1", str(elf), str(d / "mem.hex")])
        dis = run([TOOL + "objdump", "-d", str(elf)])
        (d / "prog.dis").write_text(dis)
        if mixed and any(f"<{fn}>" in dis for fn in ("fminf", "fmaxf", "sqrtf", "fmaf", "__")):
            sys.exit(f"{name}: a float builtin became a library call (see {d / 'prog.dis'})")
        syms = {l.split()[2]: int(l.split()[0], 16) for l in run([TOOL + "nm", str(elf)]).splitlines()
                if len(l.split()) == 3}
        # golden words, (label, byte address, word): C = matrix result, S = scalar FPU result
        checks = [("C" if sym == "C" else "S", f"{sym}[{k}]", syms[sym] + 4 * k, v)
                  for sym, vals in words.items() for k, v in enumerate(vals)]
        # for later checks of the same image (tb/soc_xif/bd_cases.py): tag, byte address, word
        (d / "expect.txt").write_text(
            f"# {name}: {CASES[name][0]} M={M} N={N} K={K}, C at 0x{syms['C']:x}, reference model of "
            f"{Path(__file__).name}; C = matrix C, S = scalar FPU result ({', '.join(w for w in words if w != 'C') or 'none'})\n"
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
                got = mem.get(addr)
                if got != v:
                    bad.append(f"{label} got {got if got is None else f'{got:08x}'} expected {v:08x}")
        status = "PASS" if not bad else "FAIL"
        fails += status != "PASS"
        cyc = done["cycles"] if done else ""
        mx = done["matrix_insns"] if done else ""
        nwrong = len([b for b in bad if " got " in b])
        nfp = sum(1 for line in dis.splitlines() if "\tf" in line and line.split("\t")[2].startswith("f"))
        extra = f"  FPU insns in program {nfp}" if mixed else ""
        print(f"{name:13s} {status}  M,N,K={M},{N},{K}  words {len(checks) - nwrong}/{len(checks)}"
              f"  cycles {cyc}  matrix insns {mx}{extra}")
        for b in bad[:6]:
            print("   ", b)
        if name == "i8_user4x4" and done:
            print("    C =", [[mem.get(syms["C"] + 4 * (i * N + j)) for j in range(N)] for i in range(M)])
        rows.append([name, status, M, N, K, cyc, mx, len(bad), CASES[name][0], len(checks),
                     sum(1 for c in checks if c[0] == "S")])

    rep = ROOT / "reports" / "matrix_sw"
    rep.mkdir(parents=True, exist_ok=True)
    with open(rep / f"results_{tag}.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["case", "status", "M", "N", "K", "cycles", "matrix_insns", "errors", "type",
                    "words_checked", "scalar_words"])
        w.writerows(rows)
    cov = coverage(rows, a)
    (rep / f"coverage_{tag}.txt").write_text(cov)
    print(cov, end="")
    print(f"results : reports/matrix_sw/results_{tag}.csv, coverage_{tag}.txt")
    print("MATRIX_SW_PASS" if not fails else f"MATRIX_SW_FAIL ({fails} of {len(names)})")
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
