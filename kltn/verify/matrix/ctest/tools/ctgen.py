"""ctgen: khung sinh test C cho Verify/matrix/ctest.

Moi test (1 lenh) gom nhieu case giong testbench SV trong Verify/matrix/sv/<lenh>/. Moi case la
mot chuoi thao tac; ctgen vua sinh code C (inline asm: mnemonic lenh ma tran) cho chuoi do, vua chay
golden model Python tren DUNG chuoi lenh do de tinh gia tri mong doi.

Chuong trinh C ghi ket qua vao mang ct_out[] (word 0 = so case da chay xong):
  - lenh ma tran: sau moi case, 8 thanh ghi ma tran (tile 4x4x4, msae32/msce32) + GPR ket qua
    + vung bo nho dich (lenh store / probe cau hinh);
Golden:
  - ma tran: MxState ben duoi, cung ngu nghia voi Verify/matrix/sv/common/tb_matrix_pkg.sv va
    Verify/system/tb_system/matrix_iss.svh (msub = ms1 - ms2, khong clamp, tile vuot gioi han = illegal,
    phan tu ngoai tile = agnostic);
  - lenh FP ma tran: fp32_ref.py (ban sao tu repo kltn/scripts, mo hinh FP32 chinh xac).
Ket qua mong doi luu trong expect.json; run_ctests.py so ct_out voi file nay.
"""
import json
import os
import random
import struct

import fp32_ref as F32

M32 = 0xFFFFFFFF
OPC = 0x2B
TR0, TR1, TR2, TR3, ACC0, ACC1, ACC2, ACC3 = range(8)
RNAME = ["tr0", "tr1", "tr2", "tr3", "acc0", "acc1", "acc2", "acc3"]
X_RS1, X_RS2 = 5, 6          # t0, t1: GPR trong truong rs1 / rs2 cua lenh duoc kiem tra
A5 = 0xA5A5A5A5              # mau lap day vung nho dich (phat hien ghi tran)


def u32(v):
    return v & M32


def fbits(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


# =============================================================================
# 1. Ma hoa lenh ma tran (giong tb_matrix_pkg.sv)
# =============================================================================
def enc_raw(f4, uop, ctrl, ms2, ss, ms1, f3, ds, md):
    return u32((f4 << 28) | (uop << 26) | (ctrl << 23) | (ms2 << 20) | (ss << 18) |
               (ms1 << 15) | (f3 << 12) | (ds << 10) | (md << 7) | OPC)


def enc_cfg_imm(f4, v):
    return u32((f4 << 28) | ((v & 0x3FF) << 15) | OPC)


def enc_cfg_rs1(f4, rs1):
    return u32((f4 << 28) | (1 << 25) | (rs1 << 15) | OPC)


def enc_ls(f4, st, rs2, rs1, ds, md):
    return u32((f4 << 28) | (1 << 26) | (st << 25) | (rs2 << 20) | (rs1 << 15) | (ds << 10) | (md << 7) | OPC)


def enc_mma(f4, sup, ms2, ss, ms1, ds, md):
    return enc_raw(f4, 2, sup, ms2, ss, ms1, 0, ds, md)


def enc_ew(f4, uop, ctrl, ms2, ms1, md):
    return enc_raw(f4, uop, ctrl, ms2, 2, ms1, 1, 2, md)


def enc_mmovw_x_m(rd, ms2, rs1):
    return u32((0b0010 << 28) | (3 << 26) | (2 << 23) | (ms2 << 20) | (rs1 << 15) | (rd << 7) | OPC)


def enc_mmovw_m_x(md, rs2, rs1):
    return u32((0b0011 << 28) | (3 << 26) | (1 << 25) | (rs2 << 20) | (rs1 << 15) | (2 << 10) | (md << 7) | OPC)


def enc_mdupw(md, rs2, ds=2):
    return u32((0b0011 << 28) | (3 << 26) | (rs2 << 20) | (ds << 10) | (md << 7) | OPC)


# Cac lenh phu tro co dinh (dat tile 4x4x4, nap / luu thanh ghi qua t0 = base, t1 = stride)
def tile_words(m, n, k):
    return [enc_cfg_imm(0b0010, m), enc_cfg_imm(0b0011, n), enc_cfg_imm(0b0001, k)]


def ld_word(reg):          # mlae32 trX / mlce32 accX, (t0), t1
    return enc_ls(2 if reg >= 4 else 0, 0, X_RS2, X_RS1, 2, reg)


def st_word(reg):          # msae32 trX / msce32 accX, (t0), t1
    return enc_ls(2 if reg >= 4 else 0, 1, X_RS2, X_RS1, 2, reg)


# =============================================================================
# 1b. Bang mnemonic: NGUON DUY NHAT cua tang mnemonic.
#     matrix_insn.inc (macro GNU as) do tools/gen_matrix_inc.py sinh tu bang nay, test C / asm viet lenh ma tran
#     bang ten lenh (`madd.w.mm acc0, acc1, acc2`) thay cho `.word 0x...`; ma hoa van la enc_* o tren.
# =============================================================================
# Kieu toan hanh (thu tu nhu khi viet lenh): "M" thanh ghi ma tran tr0..tr3 = 0..3, acc0..acc3 = 4..7 (chap nhan
# ca so); "G" GPR (ten ABI hoac xN, co the viet (t0)); "I3" / "I10" so nguyen khong dau 3 / 10 bit.
OPERAND_BITS = {"M": 3, "G": 5, "I3": 3, "I10": 10}
GPR_ABI = ["zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2", "s0", "s1"] + ["a%d" % i for i in range(8)] + \
          ["s%d" % i for i in range(2, 12)] + ["t3", "t4", "t5", "t6"]
EW_INT_F4 = [("madd", 0), ("msub", 1), ("mmul", 2), ("mmulh", 3), ("mmax", 4), ("mumax", 5), ("mmin", 6),
             ("mumin", 7), ("msrl", 8), ("msll", 9), ("msra", 10)]
FP_EW_F4 = [("mfadd", 0), ("mfsub", 1), ("mfmul", 2), ("mfmax", 3), ("mfmin", 4)]
LS_F4 = [("mlae8", 0, 0, 0), ("mlae32", 0, 0, 2), ("mlbe8", 1, 0, 0), ("mlbe32", 1, 0, 2), ("mlce32", 2, 0, 2),
         ("msae8", 0, 1, 0), ("msae32", 0, 1, 2), ("msbe8", 1, 1, 0), ("msbe32", 1, 1, 2), ("msce32", 2, 1, 2)]
INT_MAC_VARIANT = [("mmaccu.w.b", 0), ("mmaccus.w.b", 1), ("mmaccsu.w.b", 2), ("mmacc.w.b", 3)]
SLIDE_F4 = [("mrslidedown", 5), ("mrslideup", 6), ("mcslidedown.w", 7), ("mcslideup.w", 8)]

MNEMONICS = {}               # ten -> (kieu toan hanh, ham ma hoa(*toan hanh) -> word 32 bit)


def _mn(name, kinds, fn):
    assert name not in MNEMONICS, name
    MNEMONICS[name] = (kinds, fn)


for _n, _f4 in (("msettilek", 1), ("msettilem", 2), ("msettilen", 3)):
    _mn(_n, ["G"], lambda r, f4=_f4: enc_cfg_rs1(f4, r))
    _mn(_n + "i", ["I10"], lambda v, f4=_f4: enc_cfg_imm(f4, v))
_mn("mrelease", [], lambda: enc_cfg_imm(0, 0))
for _n, _f4, _st, _ds in LS_F4:                                         # op md, (rs1), rs2
    _mn(_n, ["M", "G", "G"], lambda md, rs1, rs2, f4=_f4, st=_st, ds=_ds: enc_ls(f4, st, rs2, rs1, ds, md))
for _n, _v in INT_MAC_VARIANT:                                          # op md, ms2, ms1
    _mn(_n, ["M", "M", "M"], lambda md, ms2, ms1, v=_v: enc_mma(1, v, ms2, 0, ms1, 2, md))
_mn("mfmacc.s", ["M", "M", "M"], lambda md, ms2, ms1: enc_mma(0, 0, ms2, 2, ms1, 2, md))
for _n, _f4 in EW_INT_F4:                                               # .mm: md, ms2, ms1; .mv.i: md, ms2, ms1, imm3
    _mn(_n + ".w.mm", ["M", "M", "M"], lambda md, ms2, ms1, f4=_f4: enc_ew(f4, 1, 7, ms2, ms1, md))
    _mn(_n + ".w.mv.i", ["M", "M", "M", "I3"], lambda md, ms2, ms1, i, f4=_f4: enc_ew(f4, 1, i, ms2, ms1, md))
for _n, _f4 in FP_EW_F4:
    _mn(_n + ".s.mm", ["M", "M", "M"], lambda md, ms2, ms1, f4=_f4: enc_ew(f4, 2, 7, ms2, ms1, md))
_mn("mzero", ["M"], lambda md: enc_raw(0, 3, 0, 0, 0, 0, 0, 0, md))
_mn("mmov.mm", ["M", "M"], lambda md, ms1: enc_raw(1, 3, 0, 0, 0, ms1, 0, 0, md))
_mn("mmovw.x.m", ["G", "M", "G"], lambda rd, ms2, rs1: enc_mmovw_x_m(rd, ms2, rs1))
_mn("mmovw.m.x", ["M", "G", "G"], lambda md, rs2, rs1: enc_mmovw_m_x(md, rs2, rs1))
_mn("mdupw.m.x", ["M", "G"], lambda md, rs2: enc_mdupw(md, rs2))
for _n, _f4 in SLIDE_F4:                                                # op md, ms1, imm3
    _mn(_n, ["M", "M", "I3"],
        lambda md, ms1, i, f4=_f4: enc_raw(f4, 3, i & 7, 0, 0 if f4 in (5, 6) else 2, ms1, 0, 0 if f4 in (5, 6) else 2, md))


def _operand(kind, text):
    t = text.strip()
    if kind == "M":
        return RNAME.index(t) if t in RNAME else int(t, 0)
    if kind == "G":
        if t.startswith("(") and t.endswith(")"):
            t = t[1:-1].strip()
        if t == "fp":
            return 8
        if t in GPR_ABI:
            return GPR_ABI.index(t)
        if t[0] == "x" and t[1:].isdigit() and int(t[1:]) < 32:
            return int(t[1:])
        raise ValueError("GPR khong hop le: %r" % text)
    return int(t, 0)


def assemble(line):
    """'madd.w.mm acc0, acc1, acc2' -> word 32 bit (cung ma hoa voi macro trong matrix_insn.inc)."""
    line = line.split("#", 1)[0].strip()
    name, _, rest = line.partition(" ")
    kinds, fn = MNEMONICS[name]
    ops = [o for o in rest.split(",")] if rest.strip() else []
    if len(ops) != len(kinds):
        raise ValueError("%s can %d toan hanh: %r" % (name, len(kinds), line))
    return fn(*[_operand(k, o) for k, o in zip(kinds, ops)])


# =============================================================================
# 2. Golden model ma tran
# =============================================================================
def ref_ew_int(f4, a, b):
    """md = ms2 OP ms1 ; a = ms1, b = ms2 (giong ref_ew_int trong tb_matrix_pkg)."""
    sa = a - (1 << 32) if a & 0x80000000 else a
    sb = b - (1 << 32) if b & 0x80000000 else b
    if f4 == 0: return u32(b + a)
    if f4 == 1: return u32(a - b)                     # msub = ms1 - ms2 (proposal 5.5.1)
    if f4 == 2: return u32(b * a)
    if f4 == 3: return u32((sb * sa) >> 32)
    if f4 == 4: return a if sa > sb else b
    if f4 == 5: return a if a > b else b
    if f4 == 6: return a if sa < sb else b
    if f4 == 7: return a if a < b else b
    if f4 == 8: return b >> (a & 31)
    if f4 == 9: return u32(b << (a & 31))
    if f4 == 10: return u32(sb >> (a & 31))
    return 0


def ref_ew_fp(f4, a, b):
    """md = ms2 OP ms1 (FP32, RNE, NaN canonical) ; a = ms1, b = ms2."""
    if f4 == 0: return F32.fadd(b, a, F32.RNE).bits
    if f4 == 1: return F32.fadd(b, a, F32.RNE, sub=True).bits
    if f4 == 2: return F32.fmul(b, a, F32.RNE).bits
    if f4 == 3: return F32.fminmax(b, a, True).bits
    return F32.fminmax(b, a, False).bits


def byte_of(w, i):
    return (w >> (8 * i)) & 0xFF


def ext8(w, i, uns):
    b = byte_of(w, i)
    return b if uns or b < 128 else b - 256


class MxState:
    """8 thanh ghi x 4 hang x 4 word (+ mat na 'care' tung bit: 0 = agnostic), CSR tile,
    bo nho byte (dia chi ao) voi co 'known'."""

    def __init__(self):
        self.rf = [[[0] * 4 for _ in range(4)] for _ in range(8)]
        self.care = [[[M32] * 4 for _ in range(4)] for _ in range(8)]
        self.m = self.n = self.k = 0
        self.mem = {}

    # ---- bo nho ----
    def wr_byte(self, a, v, known=True):
        self.mem[a] = (v & 0xFF, known)

    def rd_byte(self, a):
        return self.mem.get(a, (0, False))

    def wr_word(self, a, v):
        for i in range(4):
            self.wr_byte(a + i, byte_of(v, i))

    def rd_word(self, a):
        v, c = 0, 0
        for i in range(4):
            b, k = self.rd_byte(a + i)
            v |= b << (8 * i)
            if k:
                c |= 0xFF << (8 * i)
        return v, c

    # ---- tien ich ----
    def set_reg(self, r, words):
        for i in range(4):
            for j in range(4):
                self.rf[r][i][j] = u32(words[4 * i + j])
                self.care[r][i][j] = M32

    def snap(self, r):
        return ([row[:] for row in self.rf[r]], [row[:] for row in self.care[r]])

    # ---- lenh ----
    def ew(self, f4, uop, ctrl, md, ms1, ms2):
        if self.m > 4 or self.n > 4:
            return                                       # illegal (proposal 5.5): khong ghi md
        v1, c1 = self.snap(ms1)
        v2, c2 = self.snap(ms2)
        for i in range(4):
            for j in range(4):
                if i < self.m and j < self.n:
                    ri = i if ctrl == 7 else ctrl % 4   # .mv.i: chi dung log2(ROWNUM) bit
                    a, ca, b, cb = v1[ri][j], c1[ri][j], v2[i][j], c2[i][j]
                    known = ca == M32 and cb == M32
                    self.rf[md][i][j] = ref_ew_int(f4, a, b) if uop == 1 else ref_ew_fp(f4, a, b)
                    self.care[md][i][j] = M32 if known else 0
                else:
                    self.care[md][i][j] = 0              # ngoai tile -> agnostic

    def mac_int(self, variant, md, ms1, ms2):
        if self.m > 4 or self.n > 4 or self.k > 16:
            return
        au = variant in (0, 1)
        bu = variant in (0, 2)
        va, ca = self.snap(ms1)
        vb, cb = self.snap(ms2)
        for i in range(4):
            for j in range(4):
                if i < self.m and j < self.n:
                    acc = self.rf[md][i][j]
                    known = self.care[md][i][j] == M32
                    for k in range(self.k):
                        bm = 0xFF << (8 * (k % 4))
                        known = known and (ca[i][k // 4] & bm) == bm and (cb[j][k // 4] & bm) == bm
                        acc = u32(acc + ext8(va[i][k // 4], k % 4, au) * ext8(vb[j][k // 4], k % 4, bu))
                    self.rf[md][i][j] = acc
                    self.care[md][i][j] = M32 if known else 0
                else:
                    self.care[md][i][j] = 0

    def mac_fp(self, md, ms1, ms2):
        if self.m > 4 or self.n > 4 or self.k > 4:
            return
        va, ca = self.snap(ms1)
        vb, cb = self.snap(ms2)
        for i in range(4):
            for j in range(4):
                if i < self.m and j < self.n:
                    acc = self.rf[md][i][j]
                    known = self.care[md][i][j] == M32
                    for t in range(4):                   # thu tu cong cua mang DiP
                        k = (j + t) % 4
                        if k < self.k:
                            known = known and ca[i][k] == M32 and cb[j][k] == M32
                            acc = F32.fma(va[i][k], vb[j][k], acc, F32.RNE).bits
                    self.rf[md][i][j] = acc
                    self.care[md][i][j] = M32 if known else 0
                else:
                    self.care[md][i][j] = 0

    def _ls_shape(self, f4, esz):
        rows = self.n if f4 == 1 else self.m
        cols = self.n if f4 == 2 else self.k
        illegal = rows > 4 or cols > 16 // esz
        return rows, min(cols * esz, 16), illegal

    def load(self, f4, esz, md, base, stride):
        rows, rbytes, illegal = self._ls_shape(f4, esz)
        if illegal:
            return
        tgt = 4 + (md & 3) if f4 == 2 else md & 3
        for r in range(4):
            for w in range(4):
                nb = rbytes - 4 * w
                if r < rows and nb > 0:
                    v, c = self.rd_word(u32(base + r * stride + 4 * w))
                    if nb < 4:
                        c &= (1 << (8 * nb)) - 1
                    self.rf[tgt][r][w] = v
                    self.care[tgt][r][w] = c
                else:
                    self.care[tgt][r][w] = 0

    def store(self, f4, esz, ms, base, stride):
        rows, rbytes, illegal = self._ls_shape(f4, esz)
        if illegal:
            return
        src = 4 + (ms & 3) if f4 == 2 else ms & 3
        for r in range(rows):
            for b in range(rbytes):
                w = self.rf[src][r][b // 4]
                known = (self.care[src][r][b // 4] >> (8 * (b % 4))) & 0xFF == 0xFF
                self.wr_byte(u32(base + r * stride + b), byte_of(w, b % 4), known)

    def slide(self, f4, md, ms1, imm):
        v, c = self.snap(ms1)
        s = imm % 4
        for i in range(4):
            for j in range(4):
                si, sj = i, j
                if f4 == 5: si = i + s
                if f4 == 6: si = i - s
                if f4 == 7: sj = j + s
                if f4 == 8: sj = j - s
                if 0 <= si < 4 and 0 <= sj < 4:
                    self.rf[md][i][j], self.care[md][i][j] = v[si][sj], c[si][sj]
                else:
                    self.rf[md][i][j], self.care[md][i][j] = 0, M32


# =============================================================================
# 3. Mo ta lenh ma tran (word + tac dong len golden)
# =============================================================================
class Op:
    """word: ma lenh 32 bit; asm: chu thich; fx(state, x) -> None hoac (gia tri, care) cho GPR rd;
    rd: GPR nhan ket qua (None = khong doc ket qua GPR)."""

    def __init__(self, word, asm, fx=None, rd=None, mn=None):
        self.word, self.asm, self.fx, self.rd = word, asm, fx, rd
        self.mn = mn                         # dang mnemonic day du (None: encoding khong co ten lenh -> .word)
        if mn is not None:
            assert assemble(mn) == word, "mnemonic %r khong khop ma hoa 0x%08x" % (mn, word)


CFG_F4 = {"msettilek": (1, "k"), "msettilem": (2, "m"), "msettilen": (3, "n"),
          "msettileki": (1, "k"), "msettilemi": (2, "m"), "msettileni": (3, "n"), "mrelease": (0, None)}


def op_cfg(name, v=0):
    """msettile{k,m,n}i v (uimm10) / msettile{k,m,n} t0 / mrelease."""
    f4, attr = CFG_F4[name]
    use_rs1 = name in ("msettilek", "msettilem", "msettilen")

    def fx(s, x):
        if attr:
            setattr(s, attr, x[X_RS1] if use_rs1 else v)
    if use_rs1:
        return Op(enc_cfg_rs1(f4, X_RS1), "%s t0" % name, fx, mn="%s t0" % name)
    if attr is None:
        return Op(enc_cfg_imm(0, 0), "mrelease", fx, mn="mrelease")
    return Op(enc_cfg_imm(f4, v), "%s %d" % (name, v), fx, mn="%s %d" % (name, v))


def op_tile(m, n, k):
    """3 lenh msettile{m,n,k}i (dung de cau hinh trong case)."""
    def fx(s, x):
        s.m, s.n, s.k = m, n, k
    return [Op(tile_words(m, n, k)[0], "msettilemi %d" % m, mn="msettilemi %d" % m),
            Op(tile_words(m, n, k)[1], "msettileni %d" % n, mn="msettileni %d" % n),
            Op(tile_words(m, n, k)[2], "msettileki %d" % k, fx, mn="msettileki %d" % k)]


def op_ls(name, reg, ds=None):
    f4 = {"a": 0, "b": 1, "c": 2}[name[2]]
    st = 1 if name[1] == "s" else 0
    esz = 1 if name.endswith("8") else 4
    dsv = (0 if esz == 1 else 2) if ds is None else ds
    word = enc_ls(f4, st, X_RS2, X_RS1, dsv, reg)
    asm = "%s %s, (t0), t1%s" % (name, RNAME[reg], "" if ds is None else " [d_size=%d]" % ds)
    if ds is not None and ds != (0 if esz == 1 else 2):
        return Op(word, asm)                              # encoding khong ho tro: khong doi trang thai (khong co ten lenh)

    def fx(s, x):
        if st:
            s.store(f4, esz, reg, x[X_RS1], x[X_RS2])
        else:
            s.load(f4, esz, reg, x[X_RS1], x[X_RS2])
    return Op(word, asm, fx, mn="%s %s, (t0), t1" % (name, RNAME[reg]))


def op_ew(name, f4, uop, ctrl, md, ms2, ms1):
    asm = "%s %s, %s, %s" % (name, RNAME[md], RNAME[ms2], RNAME[ms1]) + ("" if ctrl == 7 else "[%d]" % ctrl)
    mn = "%s %s, %s, %s" % (name, RNAME[md], RNAME[ms2], RNAME[ms1]) + ("" if ctrl == 7 else ", %d" % ctrl)
    return Op(enc_ew(f4, uop, ctrl, ms2, ms1, md), asm, lambda s, x: s.ew(f4, uop, ctrl, md, ms1, ms2), mn=mn)


def op_mmac(name, variant, md, ms2, ms1):
    asm = "%s %s, %s, %s" % (name, RNAME[md], RNAME[ms2], RNAME[ms1])
    return Op(enc_mma(1, variant, ms2, 0, ms1, 2, md), asm, lambda s, x: s.mac_int(variant, md, ms1, ms2), mn=asm)


def op_mfmacc(md, ms2, ms1):
    asm = "mfmacc.s %s, %s, %s" % (RNAME[md], RNAME[ms2], RNAME[ms1])
    return Op(enc_mma(0, 0, ms2, 2, ms1, 2, md), asm, lambda s, x: s.mac_fp(md, ms1, ms2), mn=asm)


def op_raw(word, asm):
    """Encoding khong ho tro: DUT phai bo qua, trang thai khong doi."""
    return Op(word, asm + "  [phai bi tu choi]")


def op_mzero(md):
    def fx(s, x):
        s.set_reg(md, [0] * 16)
    return Op(enc_raw(0, 3, 0, 0, 0, 0, 0, 0, md), "mzero %s" % RNAME[md], fx, mn="mzero %s" % RNAME[md])


def op_mmov(md, ms1):
    def fx(s, x):
        v, c = s.snap(ms1)
        s.rf[md], s.care[md] = v, c
    asm = "mmov.mm %s, %s" % (RNAME[md], RNAME[ms1])
    return Op(enc_raw(1, 3, 0, 0, 0, ms1, 0, 0, md), asm, fx, mn=asm)


def op_mmovw_x_m(rd, ms2):
    def fx(s, x):
        e = x[X_RS1] & 15
        return s.rf[ms2][e // 4][e % 4], s.care[ms2][e // 4][e % 4]
    asm = "mmovw.x.m x%d, %s, t0" % (rd, RNAME[ms2])
    return Op(enc_mmovw_x_m(rd, ms2, X_RS1), asm, fx, rd=rd if rd else None, mn=asm)


def op_mmovw_m_x(md):
    def fx(s, x):
        e = x[X_RS1] & 15
        s.rf[md][e // 4][e % 4], s.care[md][e // 4][e % 4] = x[X_RS2], M32
    asm = "mmovw.m.x %s, t1, t0" % RNAME[md]
    return Op(enc_mmovw_m_x(md, X_RS2, X_RS1), asm, fx, mn=asm)


def op_mdupw(md):
    def fx(s, x):
        s.set_reg(md, [x[X_RS2]] * 16)
    asm = "mdupw.m.x %s, t1" % RNAME[md]
    return Op(enc_mdupw(md, X_RS2), asm, fx, mn=asm)


def op_slide(name, f4, md, ms1, imm, legal=True):
    ss = 0 if f4 in (5, 6) else 2
    word = enc_raw(f4, 3, imm & 7, 0, ss, ms1, 0, ss, md)
    asm = "%s %s, %s, %d" % (name, RNAME[md], RNAME[ms1], imm)
    if not legal:
        return op_raw(word, asm)
    return Op(word, asm, lambda s, x: s.slide(f4, md, ms1, imm), mn=asm)


# =============================================================================
# 4. Gia tri tham so GPR cho lenh: so nguyen hoac dia chi trong mot vung (src / buf)
# =============================================================================
SRC_V = 0x10000000           # dia chi ao cua ct_src trong golden
OUT_V = 0x20000000           # dia chi ao cua ct_out trong golden


class Addr:
    def __init__(self, region, off):
        self.region, self.off = region, off

    def c(self):
        return "(uint32_t)%s + %du" % ("ct_src" if self.region == "src" else "ct_out", self.off)

    def v(self):
        return (SRC_V if self.region == "src" else OUT_V) + self.off


def acomment(text):
    """Chu thich dat TRONG chuoi asm (de song sot qua gcc -S, khac chu thich C): bo ky tu dac biet cua C / asm."""
    return "".join(ch if ch not in '"\\%\n' else " " for ch in text)


def cval(x):
    return x.c() if isinstance(x, Addr) else "0x%08Xu" % u32(x)


def gval(x):
    return x.v() if isinstance(x, Addr) else u32(x)


# =============================================================================
# 5. Test / case
# =============================================================================
class Case:
    def __init__(self, test, cid, kind, desc):
        self.t, self.id, self.kind, self.desc = test, cid, kind, desc
        self.code = []          # dong C
        self.checks = []        # (chi so word trong ct_out, exp, care, nhan)

    def C(self, line):
        self.code.append(line)

    # ---- thiet lap ----
    def set(self, reg, words, note=""):
        name = self.t.data_array(words)
        self.C("ct_set(%d, %s);%s" % (reg, name, ("  /* %s */" % note) if note else ""))
        st = self.t.st
        st.m = st.n = st.k = 4
        st.set_reg(reg, words)

    def set_rand(self, reg):
        self.set(reg, [self.t.rng.getrandbits(32) for _ in range(16)], "%s ngau nhien" % RNAME[reg])

    def set_fill(self, reg, v):
        self.set(reg, [v] * 16, "%s = 0x%08X" % (RNAME[reg], u32(v)))

    def set_fp_rand(self, reg):
        def fp_from_rand(r):
            ex = 119 + ((r >> 24) & 7) + ((r >> 27) & 7) + ((r >> 30) & 1)
            return (r & 0x80000000) | (ex << 23) | (r & 0x7FFFFF)
        self.set(reg, [fp_from_rand(self.t.rng.getrandbits(32)) for _ in range(16)], "%s FP32 ngau nhien" % RNAME[reg])

    def set_matrix(self, reg, rows, note=""):
        self.set(reg, [u32(rows[i][j]) for i in range(4) for j in range(4)], note)

    def tile(self, m, n, k):
        for op in op_tile(m, n, k):
            self.exec(op)

    def fill_buf(self, words, v=A5):
        """Cap 1 vung nho trong ct_out (dau case), lap day v. Tra ve chi so word."""
        off = self.t.alloc(words)
        self.C("ct_fill(&ct_out[%d], 0x%08Xu, %d);" % (off, v, words))
        for i in range(words):
            self.t.st.wr_word(OUT_V + 4 * off + 4 * i, v)
        return off

    # ---- chay 1 lenh ----
    def exec(self, op, rs1=0, rs2=0, note=""):
        st = self.t.st
        x = {X_RS1: gval(rs1), X_RS2: gval(rs2)}
        res = op.fx(st, x) if op.fx else None
        cm = acomment("%s%s" % (op.asm, (" - " + note) if note else ""))
        if op.mn is not None:               # lenh co ten: viet mnemonic (macro trong matrix_insn.inc); chu thich chi khi them gi do
            insn = op.mn + ("" if cm == acomment(op.mn) else "  # " + cm)
        else:                               # encoding khong co ten lenh (bi tu choi): giu .word
            insn = ".word 0x%08x  # %s" % (op.word, cm)
        if op.rd is None:
            self.C('{ register uint32_t a_ asm("t0") = %s; register uint32_t b_ asm("t1") = %s;' % (cval(rs1), cval(rs2)))
            self.C('  __asm__ volatile("%s" :: "r"(a_), "r"(b_) : "memory"); }' % insn)
        else:
            idx = self.t.alloc(1)
            self.C('{ register uint32_t a_ asm("t0") = %s; register uint32_t b_ asm("t1") = %s; uint32_t r_;'
                   % (cval(rs1), cval(rs2)))
            self.C('  __asm__ volatile("%s\\n\\tmv %%0, x%d" : "=r"(r_) : "r"(a_), "r"(b_) : "x%d", "memory");'
                   % (insn, op.rd, op.rd))
            self.C('  ct_out[%d] = r_; }' % idx)
            v, c = res
            self.checks.append((idx, v, c, "x%d (GPR ket qua)" % op.rd))

    # ---- doc ket qua ----
    def check_buf(self, off, words, label="mem"):
        for i in range(words):
            v, c = self.t.st.rd_word(OUT_V + 4 * (off + i))
            self.checks.append((off + i, v, c, "%s[+0x%03X]" % (label, 4 * i)))

    def dump_regs(self):
        off = self.t.alloc(128)
        self.C("ct_dump(&ct_out[%d]);" % off)
        st = self.t.st
        st.m = st.n = st.k = 4
        for r in range(8):
            for i in range(4):
                for j in range(4):
                    self.checks.append((off + 16 * r + 4 * i + j, st.rf[r][i][j], st.care[r][i][j],
                                        "%s[%d][%d]" % (RNAME[r], i, j)))


class CTest:
    def __init__(self, name, group, syntax, semantic, seed, kind="matrix", notes=None):
        self.name, self.group, self.syntax, self.semantic = name, group, syntax, semantic
        self.kind = kind
        self.notes = notes or []
        self.rng = random.Random(seed)
        self.st = MxState()
        self.cases = []
        self.data = []          # (ten, words)
        self.src = None         # du lieu ct_src (load)
        self.nout = 1           # ct_out[0] = so case da xong

    def alloc(self, words):
        off = self.nout
        self.nout += words
        return off

    def data_array(self, words):
        name = "d%d" % len(self.data)
        self.data.append((name, [u32(w) for w in words]))
        return name

    def set_src(self, words):
        self.src = [u32(w) for w in words]
        for i, w in enumerate(self.src):
            self.st.wr_word(SRC_V + 4 * i, w)

    def case(self, cid, kind, desc):
        c = Case(self, cid, kind, desc)
        self.cases.append(c)
        return c

    # ---- xuat file ----
    def render_c(self):
        L = ["/* =============================================================================",
             " * Test C lenh : %s" % self.name,
             " * Nhom lenh   : %s" % self.group,
             " * Cu phap     : %s" % self.syntax]
        L += [" * Ngu nghia   : %s" % s if i == 0 else " *               %s" % s for i, s in enumerate(self.semantic)]
        L += [" * Danh sach case:"]
        L += [" *   %s [%-6s] %s" % (c.id, c.kind, c.desc) for c in self.cases]
        L += [" * Ghi chu     : %s" % s if i == 0 else " *               %s" % s for i, s in enumerate(self.notes)]
        L += [" * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi",
              " * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.",
              " * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.",
              " * ============================================================================= */",
              '#include "ctest.h"', "",
              '__asm__(".include \\"matrix_insn.inc\\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */',
              "uint32_t ct_out[%d] __attribute__((aligned(16)));" % self.nout]
        if self.src is not None:
            L.append("static const uint32_t ct_src[%d] __attribute__((aligned(16))) = {" % len(self.src))
            for i in range(0, len(self.src), 8):
                L.append("    " + ", ".join("0x%08Xu" % w for w in self.src[i:i + 8]) + ",")
            L.append("};")
        for name, words in self.data:
            L.append("static const uint32_t %s[16] __attribute__((aligned(16))) = {%s};"
                     % (name, ", ".join("0x%08Xu" % w for w in words)))
        L += ["", "int main(void)", "{"]
        for n, c in enumerate(self.cases, 1):
            L.append("    /* ---- CASE %s [%s] %s ---- */" % (c.id, c.kind, c.desc))
            L.append('    __asm__ volatile("# ---- CASE %s [%s]");' % (c.id, c.kind))    # dau moc case, song sot qua gcc -S
            L += ["    " + s for s in c.code]
            L.append("    ct_out[0] = %d;" % n)
            L.append("")
        L += ["    return 0;", "}", ""]
        return "\n".join(L)

    def render_expect(self):
        return {
            "name": self.name, "kind": self.kind, "group": self.group, "syntax": self.syntax,
            "out_words": self.nout,
            "cases": [{"id": c.id, "kind": c.kind, "desc": c.desc,
                       "checks": [[i, v, m, lab] for (i, v, m, lab) in c.checks]} for c in self.cases],
        }

    def write(self, root):
        d = os.path.join(root, self.name)
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, "test.c"), "w", encoding="utf-8", newline="\n") as f:
            f.write(self.render_c())
        with open(os.path.join(d, "expect.json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(self.render_expect(), f, indent=0)
        return d


# =============================================================================
# 6. Runtime dung chung (ctest.h / ctest.c), sinh tu cac encoder o tren
# =============================================================================
def render_runtime():
    h = """/* ctest.h - runtime dung chung cho test C (Verify/matrix/ctest). FILE SINH TU DONG boi tools/gen_ctests.py. */
#ifndef CTEST_H
#define CTEST_H
#include <stdint.h>

extern uint32_t ct_out[];
void ct_tile444(void);                              /* msettile{m,n,k}i 4 */
void ct_set(int reg, const uint32_t *src);         /* tile 4x4x4 + mlae32 trX / mlce32 accX tu src (16 word) */
void ct_dump(uint32_t *dst);                       /* tile 4x4x4 + msae32 tr0..3, msce32 acc0..3 -> dst[0..127] */
void ct_fill(uint32_t *dst, uint32_t v, int n);    /* dst[0..n-1] = v */

#endif
"""
    t = tile_words(4, 4, 4)
    tl = ["msettilemi 4", "msettileni 4", "msettileki 4"]
    assert [assemble(x) for x in tl] == t
    c = ['/* ctest.c - runtime dung chung cho test C. FILE SINH TU DONG boi tools/gen_ctests.py. */',
         '#include "ctest.h"', '',
         '__asm__(".include \\"matrix_insn.inc\\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */', '',
         'void ct_tile444(void)', '{',
         '    __asm__ volatile("%s" ::: "memory");' % "\\n\\t".join(tl), '}', '',
         'void ct_set(int reg, const uint32_t *src)', '{',
         '    ct_tile444();                       /* goi ham truoc khi gan t0/t1 (ham co the ghi de) */',
         '    register uint32_t a_ asm("t0") = (uint32_t)src;',
         '    register uint32_t b_ asm("t1") = 16;',
         '    switch (reg) {']
    for r in range(8):
        mn = "%s %s, (t0), t1" % ("mlce32" if r >= 4 else "mlae32", RNAME[r])
        assert assemble(mn) == ld_word(r)
        c.append('    case %d: __asm__ volatile("%s" :: "r"(a_), "r"(b_) : "memory"); break;' % (r, mn))
    c += ['    default: break;', '    }', '}', '',
          'void ct_dump(uint32_t *dst)', '{',
          '    ct_tile444();',
          '    register uint32_t b_ asm("t1") = 16;']
    for r in range(8):
        c.append('    { register uint32_t a_ asm("t0") = (uint32_t)(dst + %d);' % (16 * r))
        mn = "%s %s, (t0), t1" % ("msce32" if r >= 4 else "msae32", RNAME[r])
        assert assemble(mn) == st_word(r)
        c.append('      __asm__ volatile("%s" :: "r"(a_), "r"(b_) : "memory"); }' % mn)
    c += ['}', '',
          'void ct_fill(uint32_t *dst, uint32_t v, int n)', '{',
          '    for (int i = 0; i < n; i++)',
          '        ((volatile uint32_t *)dst)[i] = v;',
          '}', '']
    return h, "\n".join(c)
