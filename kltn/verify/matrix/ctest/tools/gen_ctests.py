#!/usr/bin/env python3
"""Sinh test C cho Verify/matrix/ctest/tests/<lenh>/ (test.c + expect.json) va runtime (ctest.h, ctest.c).

  python tools/gen_ctests.py            # tat ca (58 lenh ma tran)
  python tools/gen_ctests.py madd.w.mm fadd.s

Case cua lenh ma tran lay theo testbench SV tuong ung (Verify/matrix/sv/tools/gen_*.py): cung du lieu de doc,
gia tri bien, tile chua day / rong / vuot gioi han, trung thanh ghi, encoding khong ho tro.
Khac testbench: test C chay tren CPU nen
  - thanh ghi ma tran duoc nap bang mlae32 / mlce32 (tile 4x4x4) va doc ra bang msae32 / msce32,
    khong qua cong host; 4 lenh nay + msettile*i la dieu kien de moi test chay dung;
  - CSR tile va fflags cua core ma tran khong doc duoc tu CPU: cau hinh duoc kiem tra gian tiep
    (lenh store "probe" ghi dung so hang / cot), fflags ma tran khong kiem tra;
  - "DUT tu choi" = lenh duoc bo qua, trang thai khong doi (CPU khong co ngoai le).
GHI DE cac file trong tests/.
"""
import os
import sys
import zlib

from ctgen import *

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
F = fbits
INT_MAX, INT_MIN = 0x7FFFFFFF, 0x80000000


def seed_of(name):
    return zlib.crc32(name.encode())


def fill_all(c):
    for r in range(8):
        c.set_rand(r)


# =============================================================================
# Element-wise integer (22) - theo Verify/matrix/sv/tools/gen_ew.py
# =============================================================================
EW_INT_OPS = [
    ("madd", 0, "md[i][j] = ms2[i][j] + ms1[i][j] (32-bit, wrap)", False),
    ("msub", 1, "md[i][j] = ms1[i][j] - ms2[i][j] (32-bit, wrap; proposal: src1 - src2)", False),
    ("mmul", 2, "md[i][j] = low32(ms2[i][j] * ms1[i][j])", False),
    ("mmulh", 3, "md[i][j] = high32(ms2[i][j] * ms1[i][j]) (co dau 64-bit)", False),
    ("mmax", 4, "md[i][j] = max_signed(ms2[i][j], ms1[i][j])", False),
    ("mumax", 5, "md[i][j] = max_unsigned(ms2[i][j], ms1[i][j])", False),
    ("mmin", 6, "md[i][j] = min_signed(ms2[i][j], ms1[i][j])", False),
    ("mumin", 7, "md[i][j] = min_unsigned(ms2[i][j], ms1[i][j])", False),
    ("msrl", 8, "md[i][j] = ms2[i][j] >> ms1[i][j][4:0]", True),
    ("msll", 9, "md[i][j] = ms2[i][j] << ms1[i][j][4:0]", True),
    ("msra", 10, "md[i][j] = ms2[i][j] >>> ms1[i][j][4:0]", True),
]
NORMAL_MS2 = [[10, 20, 30, 40], [-5, -15, 25, 35], [1000, -2000, 3000, -4000], [7, 0, -1, 123456]]
NORMAL_MS1 = [[1, 2, 3, 4], [5, -6, 7, -8], [100, 200, -300, 400], [-7, 9, 1, -654321]]
SHIFT_MS2 = [[0x80000000, 0x12345678, 0xFFFFFFFF, 0x7FFFFFFF], [0xF0F0F0F0, 1, 0x0000FFFF, 0xFFFF0000],
             [0x80000001, 0xDEADBEEF, 0x00000100, 0x40000000], [0xC0000000, 0x0F0F0F0F, 3, 0x87654321]]
SHIFT_MS1 = [[0, 1, 2, 3], [4, 5, 8, 16], [31, 1, 7, 12], [3, 30, 0, 15]]
EDGE_MS2 = [[INT_MAX, INT_MIN, 0xFFFFFFFF, 0], [INT_MAX, INT_MIN, 0xFFFFFFFF, 0],
            [1, 0xFFFFFFFE, INT_MAX, INT_MIN], [0x7FFFFFFE, 0x80000001, 0x0000FFFF, 0xFFFF0000]]
EDGE_MS1 = [[1, 0xFFFFFFFF, 1, 0xFFFFFFFF], [INT_MAX, INT_MIN, INT_MIN, INT_MAX],
            [INT_MIN, INT_MAX, 0xFFFFFFFF, INT_MIN], [2, 0xFFFFFFFE, 0x00010000, 0x00010000]]
EDGE_SH_MS2 = [[0x80000000] * 4, [0xFFFFFFFF, 0x7FFFFFFF, 0x80000001, 0x12345678],
               [1, 0xFFFFFFFF, 0x80000000, 0xA5A5A5A5], [0x7FFFFFFF, 0xFFFFFFFF, 0x00000001, 0xCAFEBABE]]
EDGE_SH_MS1 = [[0, 31, 32, 33], [63, 0xFFFFFFFF, 0x80000000, 0x7FFFFFE1],
               [1, 16, 31, 0], [0x20, 0x3F, 0xFFFFFFE0, 5]]


def gen_ew_int(op, f4, text, is_shift, mm):
    name = "%s.w.%s" % (op, "mm" if mm else "mv.i")
    t = CTest(name, "Element-wise integer (.w = 32-bit)",
              "%s md, ms2, ms1%s" % (name, "" if mm else "[imm3]"),
              [text if mm else text.replace("ms1[i][j]", "ms1[imm3][j]"),
               "chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic"], seed_of(name))

    def run(c, md, ms2, ms1, row=0, ctrl=None):
        ctrl = 7 if mm else (row if ctrl is None else ctrl)
        c.exec(op_ew(name, f4, 1, ctrl, md, ms2, ms1))
        c.dump_regs()

    def raw_size(c):
        ctrl = 7 if mm else 0
        c.exec(op_raw(enc_raw(f4, 1, ctrl, ACC1, 0, ACC2, 1, 0, ACC0), "%s (s_size = d_size = 00)" % name))
        c.dump_regs()

    m2, m1 = (SHIFT_MS2, SHIFT_MS1) if is_shift else (NORMAL_MS2, NORMAL_MS1)
    e2, e1 = (EDGE_SH_MS2, EDGE_SH_MS1) if is_shift else (EDGE_MS2, EDGE_MS1)

    c = t.case("01", "normal", "tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien" + ("" if mm else ", vector hang 0"))
    c.set_rand(ACC1); c.set_rand(ACC2); c.set_rand(ACC0); c.tile(4, 4, 4); run(c, ACC0, ACC1, ACC2, 0)
    c = t.case("02", "normal", "tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0" + ("" if mm else ", vector hang 2"))
    c.set_matrix(ACC2, m2, "ms2"); c.set_matrix(ACC0, m1, "ms1"); c.tile(4, 4, 4); run(c, ACC3, ACC2, ACC0, 2)
    if mm:
        c = t.case("03", "normal", "tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic")
        c.set_rand(ACC1); c.set_rand(ACC2); c.set_rand(ACC3); c.tile(3, 2, 4); run(c, ACC3, ACC1, ACC2)
    else:
        c = t.case("03", "normal", "tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)")
        c.set_rand(ACC1); c.set_rand(ACC2); c.set_rand(ACC3); c.tile(2, 3, 4); run(c, ACC3, ACC1, ACC2, 3)
    c = t.case("04", "edge", ("gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000" if is_shift
                              else "gia tri bien: INT32_MAX/MIN, -1, 0, tran so") + ("" if mm else ", vector hang 1"))
    c.set_matrix(ACC1, e2, "ms2"); c.set_matrix(ACC2, e1, "ms1"); c.tile(4, 4, 4); run(c, ACC0, ACC1, ACC2, 1)
    n = 5
    if not mm:
        c = t.case("05", "edge", "vector la hang 3 cua ms1, cac gia tri bien")
        c.set_matrix(ACC1, e2, "ms2"); c.set_matrix(ACC2, e1, "ms1"); c.tile(4, 4, 4); run(c, ACC0, ACC1, ACC2, 3)
        n = 6
    c = t.case("%02d" % n, "edge", "trung thanh ghi md = ms2 (ghi de len chinh nguon)"); n += 1
    c.set_rand(ACC1); c.set_rand(ACC2); c.tile(4, 4, 4); run(c, ACC1, ACC1, ACC2, 0)
    if mm:
        c = t.case("%02d" % n, "edge", "trung thanh ghi md = ms1 = ms2 (ca 3 la acc2)"); n += 1
        c.set_rand(ACC2); c.tile(4, 4, 4); run(c, ACC2, ACC2, ACC2)
    else:
        c = t.case("%02d" % n, "edge", "trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu)"); n += 1
        c.set_rand(ACC1); c.set_rand(ACC2); c.tile(4, 4, 4); run(c, ACC2, ACC1, ACC2, 1)
    c = t.case("%02d" % n, "edge", "tile 1x1 (chi phan tu [0][0])"); n += 1
    c.set_rand(ACC0); c.set_rand(ACC3); c.set_rand(ACC1); c.tile(1, 1, 4); run(c, ACC1, ACC0, ACC3, 2)
    c = t.case("%02d" % n, "edge", "tile rong mtilem = 0: lenh van phai hoan thanh"); n += 1
    c.set_rand(ACC1); c.set_rand(ACC2); c.tile(0, 4, 4); run(c, ACC0, ACC1, ACC2, 0)
    c = t.case("%02d" % n, "edge", "cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1)"); n += 1
    c.set_rand(ACC3); c.set_rand(ACC0); c.tile(7, 9, 4); run(c, ACC1, ACC3, ACC0, 0)
    c = t.case("%02d" % n, "edge", "encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi"); n += 1
    c.set_rand(ACC1); c.set_rand(ACC2); c.tile(4, 4, 4); raw_size(c)
    if not mm:
        c = t.case("%02d" % n, "edge", "imm3 = 4 vuot ROWNUM -> chi dung 2 bit thap -> hang 0")
        c.set_rand(ACC1); c.set_rand(ACC2); c.tile(4, 4, 4); run(c, ACC0, ACC1, ACC2, ctrl=4)
    return t


# =============================================================================
# Element-wise FP32 (5)
# =============================================================================
FP_EW = [("mfadd", 0, "md[i][j] = ms2[i][j] + ms1[i][j] (FP32, RNE)"),
         ("mfsub", 1, "md[i][j] = ms2[i][j] - ms1[i][j] (FP32, RNE)"),
         ("mfmul", 2, "md[i][j] = ms2[i][j] * ms1[i][j] (FP32, RNE)"),
         ("mfmax", 3, "md[i][j] = fmax(ms2[i][j], ms1[i][j]) (RISC-V: NaN bi bo qua, -0 < +0)"),
         ("mfmin", 4, "md[i][j] = fmin(ms2[i][j], ms1[i][j])")]
FP_NORMAL_MS2 = [[F(1), F(2), F(3), F(4)], [F(-1.5), F(0.25), F(10), F(-100)],
                 [F(1000.5), F(-0.125), F(7), F(65536)], [F(3.75), F(-8), F(0.5), F(12345)]]
FP_NORMAL_MS1 = [[F(0.5), F(-2), F(1.5), F(4)], [F(2.5), F(0.75), F(-10), F(0.01)],
                 [F(0.5), F(8), F(-3), F(1024)], [F(-3.75), F(2), F(0.5), F(-1)]]
SNAN = 0x7F800001
FP_SPEC_MS2 = [[0x00000000, 0x80000000, 0x7F800000, 0xFF800000], [0x7FC00000, SNAN, F(1.0), F(-1.0)],
               [0x7F7FFFFF, 0xFF7FFFFF, 0x00000001, 0x007FFFFF], [0x00800000, F(3.0), 0x80000000, 0x7F800000]]
FP_SPEC_MS1 = [[0x80000000, 0x80000000, 0xFF800000, 0xFF800000], [F(1.0), F(1.0), 0x7FC00000, SNAN],
               [0x7F7FFFFF, 0x7F7FFFFF, 0x00000001, 0x80000001], [0x80800000, 0x00000000, 0x00000000, 0x00000000]]
FP_ROUND_MS2 = [[F(1.0), F(1.0), 0x7F7FFFFF, 0x00800000], [0x00000001, 0x80000001, F(1e30), F(3.0)],
                [F(-1.5), 0x3F800001, F(2.0 ** -75), F(2.0 ** 64)], [0x80000000, 0x00000000, 0x00800001, F(1.0)]]
FP_ROUND_MS1 = [[F(2.0 ** -24), F(3 * 2.0 ** -24), 0x7F7FFFFF, 0x80000001], [0x00000001, 0x80000001, F(1.0), 0x3EAAAAAB],
                [F(1.5), 0x3F800001, F(2.0 ** -75), F(2.0 ** 64)], [0x80000000, 0x80000000, 0x80800000, F(-1.0)]]


def gen_fp_ew(op, f4, text):
    name = "%s.s.mm" % op
    t = CTest(name, "Element-wise floating-point (FP32, matrix-matrix)", "%s md, ms2, ms1" % name,
              [text, "lam tron RNE (xmfrm mac dinh); chi xet tile mtilem x mtilen"], seed_of(name),
              notes=["fflags cua core ma tran khong doc duoc tu CPU -> chi so gia tri (NaN canonical, inf, subnormal)."])

    def run(c, md, ms2, ms1):
        c.exec(op_ew(name, f4, 2, 7, md, ms2, ms1)); c.dump_regs()

    c = t.case("01", "normal", "tile 4x4, so FP32 de doc")
    c.set_matrix(ACC1, FP_NORMAL_MS2, "ms2"); c.set_matrix(ACC2, FP_NORMAL_MS1, "ms1"); c.tile(4, 4, 4); run(c, ACC0, ACC1, ACC2)
    c = t.case("02", "normal", "tile 4x4, so FP32 ngau nhien (lam tron RNE)")
    c.set_fp_rand(ACC2); c.set_fp_rand(ACC3); c.tile(4, 4, 4); run(c, ACC1, ACC2, ACC3)
    c = t.case("03", "normal", "tile chua day M=2 N=3; ngoai tile agnostic")
    c.set_fp_rand(ACC1); c.set_fp_rand(ACC2); c.set_rand(ACC0); c.tile(2, 3, 4); run(c, ACC0, ACC1, ACC2)
    c = t.case("04", "edge", "gia tri dac biet: +-0, +-inf, qNaN, sNaN, FLT_MAX, subnormal")
    c.set_matrix(ACC1, FP_SPEC_MS2, "ms2"); c.set_matrix(ACC2, FP_SPEC_MS1, "ms1"); c.tile(4, 4, 4); run(c, ACC0, ACC1, ACC2)
    c = t.case("05", "edge", "lam tron hoa (tie-to-even), tran so, underflow ve subnormal/0, triet tieu -> +0")
    c.set_matrix(ACC1, FP_ROUND_MS2, "ms2"); c.set_matrix(ACC2, FP_ROUND_MS1, "ms1"); c.tile(4, 4, 4); run(c, ACC3, ACC1, ACC2)
    c = t.case("06", "edge", "trung thanh ghi md = ms1 = ms2 (acc3 OP acc3)")
    c.set_fp_rand(ACC3); c.tile(4, 4, 4); run(c, ACC3, ACC3, ACC3)
    c = t.case("07", "edge", "tile rong mtilem = 0")
    c.set_fp_rand(ACC1); c.set_fp_rand(ACC2); c.tile(0, 4, 4); run(c, ACC0, ACC1, ACC2)
    c = t.case("08", "edge", "cau hinh vuot gioi han M=6 N=5 -> illegal, khong ghi md (proposal 5.5.2)")
    c.set_fp_rand(ACC1); c.set_fp_rand(ACC2); c.tile(6, 5, 4); run(c, ACC0, ACC1, ACC2)
    c = t.case("09", "edge", "dang .mv.i (imm3 = 0) cua lenh FP chua ho tro -> phai bi bo qua")
    c.set_fp_rand(ACC1); c.set_fp_rand(ACC2); c.tile(4, 4, 4)
    c.exec(op_raw(enc_ew(f4, 2, 0, ACC1, ACC2, ACC0), "%s acc0, acc1, acc2[0] (.mv.i)" % op)); c.dump_regs()
    c = t.case("10", "edge", "FP16 (s_size = d_size = 01) chua ho tro -> phai bi bo qua")
    c.tile(4, 4, 4)
    c.exec(op_raw(enc_raw(f4, 2, 7, ACC1, 1, ACC2, 1, 1, ACC0), "%s.h.mm acc0, acc1, acc2" % op)); c.dump_regs()
    return t


# =============================================================================
# Load / store (10) - theo gen_ls.py
# =============================================================================
LS = [("mlae8", "A", 1, 0), ("mlae32", "A", 4, 0), ("mlbe8", "B", 1, 0), ("mlbe32", "B", 4, 0),
      ("mlce32", "C", 4, 0), ("msae8", "A", 1, 1), ("msae32", "A", 4, 1), ("msbe8", "B", 1, 1),
      ("msbe32", "B", 4, 1), ("msce32", "C", 4, 1)]
SHAPE = {"A": ("M", "K"), "B": ("N", "K"), "C": ("M", "N")}
BUF_WORDS = 512      # vung nho 2 KB moi case (harness SV: 4 KB; DMEM 64 KB cua SoC khong du cho 12 vung 4 KB)


def gen_ls(name, mat, esz, store):
    rowsn, colsn = SHAPE[mat]
    R = (lambda i: 4 + i) if mat == "C" else (lambda i: i)
    t = CTest(name, "Load/Store tile (%s, ma tran %s, e%d)" % ("store" if store else "load", mat, 8 * esz),
              "%s %s, (rs1), rs2" % (name, "ms3" if store else "md"),
              ["%s; rs1 = base, rs2 = stride hang (byte)" % ("mem[base + r*stride ...] <- reg[r][...]" if store
                                                              else "reg[r][...] <- mem[base + r*stride ...]"),
               "so hang = %s, so cot = %s (e%d), toi da 16 byte / hang" % (rowsn, colsn, 8 * esz)], seed_of(name),
              notes=["Vung nho 2 KB: %s." % ("moi case 1 vung trong ct_out, lap day 0xA5 truoc lenh, kiem tra ca 2 KB"
                                              if store else "ct_src (du lieu ngau nhien, hang so)")])
    if not store:
        t.set_src([t.rng.getrandbits(32) for _ in range(BUF_WORDS)])

    def tile(c, rows, cols):
        if mat == "A":
            c.tile(rows, 2, cols)
        elif mat == "B":
            c.tile(1, rows, cols)
        else:
            c.tile(rows, cols, 1)

    def body(c, rows, cols, reg, base, stride, ds=None):
        if store:
            c.set_rand(R(0)); c.set_rand(R(3))
            buf = c.fill_buf(BUF_WORDS)
            addr = Addr("out", 4 * buf + base)
        else:
            c.set_rand(R(0)); c.set_rand(R(3)); c.set_rand(R(1))
            addr = Addr("src", base)
        tile(c, rows, cols)
        c.exec(op_ls(name, reg, ds), addr, stride, "base +0x%X, stride %d" % (base, stride))
        c.dump_regs()
        if store:
            c.check_buf(buf, BUF_WORDS)

    full = 16 if esz == 1 else 4
    body(t.case("01", "normal", "tile day du: %s=4, %s=%d, base=+0x100, stride=16" % (rowsn, colsn, full)), 4, full, R(0), 0x100, 16)
    body(t.case("02", "normal", "stride = 32 (giua cac hang co khoang trong), base=+0x200"), 4, full, R(0), 0x200, 32)
    pc = 8 if esz == 1 else 3
    body(t.case("03", "normal", "tile chua day: %s=3, %s=%d, base=+0x340, stride=24" % (rowsn, colsn, pc)), 3, pc, R(0), 0x340, 24)
    if esz == 1:
        body(t.case("04", "edge", "%s=5: hang co 1 word day + 1 byte le" % colsn), 4, 5, R(0), 0x400, 16)
        body(t.case("05", "edge", "%s=3: chi 3 byte dau moi hang" % colsn), 4, 3, R(0), 0x480, 16)
    else:
        body(t.case("04", "edge", "%s=1: moi hang chi 1 phan tu 32-bit" % colsn), 4, 1, R(0), 0x400, 16)
        body(t.case("05", "edge", "%s=1, %s=2: tile 1 hang x 2 phan tu" % (rowsn, colsn)), 1, 2, R(0), 0x480, 16)
    body(t.case("06", "edge", "stride = 0: moi hang dung chung 1 dia chi%s" % (" (hang sau ghi de)" if store else "")), 4, full, R(0), 0x500, 0)
    body(t.case("07", "edge", "base o cuoi vung 2 KB: +0x7C0..+0x7FF"), 4, full, R(0), 0x7C0, 16)
    body(t.case("08", "edge", "%s = 0: tile rong -> khong truyen du lieu" % rowsn), 0, full, R(0), 0x100, 16)
    body(t.case("09", "edge", "%s = 0: hang rong -> khong truyen du lieu" % colsn), 4, 0, R(0), 0x100, 16)
    if esz == 1:
        body(t.case("10", "edge", "vuot gioi han %s=9, %s=20 -> illegal, khong truyen du lieu" % (rowsn, colsn)), 9, 20, R(0), 0x600, 16)
    else:
        body(t.case("10", "edge", "vuot gioi han %s=9 -> illegal, khong truyen du lieu" % rowsn), 9, 4, R(0), 0x600, 16)
    body(t.case("11", "edge", "thanh ghi chi so lon nhat %s, thanh ghi khac giu nguyen" % RNAME[R(3)]), 4, full, R(3), 0x700, 20 if esz == 4 else 16)
    body(t.case("12", "edge", "do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua"), 4, full, R(0), 0x100, 16, ds=1)
    return t


# =============================================================================
# Matmul (5) - theo gen_mac.py
# =============================================================================
INT_MAC = [("mmaccu.w.b", 0, "u8 x u8"), ("mmaccus.w.b", 1, "u8 x s8"), ("mmaccsu.w.b", 2, "s8 x u8"),
           ("mmacc.w.b", 3, "s8 x s8")]


def pack(bs):
    v = 0
    for i, b in enumerate(bs):
        v |= (b & 0xFF) << (8 * i)
    return v


def gen_int_mac(name, var, sgn):
    au, bu = var in (0, 1), var in (0, 2)
    t = CTest(name, "Matrix multiplication integer (int8 -> int32)", "%s md, ms2, ms1" % name,
              ["md(acc) += ms1(A, MxK) * ms2(B chuyen vi, NxK)^T, tich luy 32-bit wrap (%s)" % sgn], seed_of(name))

    def run(c, md, ms2, ms1):
        c.exec(op_mmac(name, var, md, ms2, ms1)); c.dump_regs()

    c = t.case("01", "normal", "tile day du M=4 N=4 K=16, A/B/C ngau nhien")
    c.set_rand(TR0); c.set_rand(TR1); c.set_rand(ACC0); c.tile(4, 4, 16); run(c, ACC0, TR1, TR0)
    c = t.case("02", "normal", "K=4, gia tri nho de doc, C = 0; byte ngoai K la rac (phai bi bo qua)")
    A = [[1, 2, 3, 4], [5, 6, 7, 8], [10, 20, 30, 40], [100, 1, 2, 3]]
    B = [[1, 0, 0, 0], [0, 1, 0, 0], [1, 1, 1, 1], [2, 3, 4, 5]]
    if not au:
        A[3] = [-100, 1, -2, 3]
    if not bu:
        B[3] = [2, -3, 4, -5]
    c.set(TR2, [w for i in range(4) for w in [pack(A[i]), 0x7F7F7F7F, 0x7F7F7F7F, 0x7F7F7F7F]], "A, word 1..3 = rac")
    c.set(TR3, [w for j in range(4) for w in [pack(B[j]), 0x81818181, 0x81818181, 0x81818181]], "B, word 1..3 = rac")
    c.set_fill(ACC1, 0); c.tile(4, 4, 4); run(c, ACC1, TR3, TR2)
    c = t.case("03", "normal", "tile chua day M=2 N=3 K=7")
    c.set_rand(TR0); c.set_rand(TR2); c.set_rand(ACC2); c.tile(2, 3, 7); run(c, ACC2, TR2, TR0)
    c = t.case("04", "edge", "moi byte = 0x80, K=16: tong tich lon nhat ve do lon")
    c.set_fill(TR0, 0x80808080); c.set_fill(TR1, 0x80808080); c.set_fill(ACC0, 0); c.tile(4, 4, 16); run(c, ACC0, TR1, TR0)
    c = t.case("05", "edge", "moi byte = 0xFF, C = 0x7FFFFFF0 -> tran so 32-bit phai wrap")
    c.set_fill(TR0, 0xFFFFFFFF); c.set_fill(TR1, 0xFFFFFFFF); c.set_fill(ACC3, 0x7FFFFFF0); c.tile(4, 4, 16); run(c, ACC3, TR1, TR0)
    c = t.case("06", "edge", "K = 1, byte 0x7F / 0x80 xen ke")
    c.set_fill(TR0, 0x807F807F); c.set_fill(TR1, 0x7F807F80); c.set_rand(ACC1); c.tile(4, 4, 1); run(c, ACC1, TR1, TR0)
    c = t.case("07", "edge", "K = 5: phan tu k=4 o word 1, byte 5..15 la rac")
    c.set_rand(TR2); c.set_rand(TR3); c.set_rand(ACC0); c.tile(4, 4, 5); run(c, ACC0, TR3, TR2)
    c = t.case("08", "edge", "ms1 = ms2 = tr1: C += A * A^T")
    c.set_rand(TR1); c.set_rand(ACC2); c.tile(4, 4, 16); run(c, ACC2, TR1, TR1)
    c = t.case("09", "edge", "K = 0: tong rong -> C giu nguyen")
    c.set_rand(TR0); c.set_rand(TR1); c.set_rand(ACC1); c.tile(4, 4, 0); run(c, ACC1, TR1, TR0)
    c = t.case("10", "edge", "vuot gioi han M=9 N=6 K=20 -> illegal, khong ghi C")
    c.set_rand(TR3); c.set_rand(TR0); c.set_rand(ACC3); c.tile(9, 6, 20); run(c, ACC3, TR0, TR3)
    c = t.case("11", "edge", "bien the int4 (inst[25] = 1) chua ho tro -> phai bi bo qua")
    c.tile(4, 4, 16)
    c.exec(op_raw(enc_mma(1, var | 4, TR1, 0, TR0, 2, ACC0), "%s acc0, tr1, tr0 (int4)" % name)); c.dump_regs()
    return t


def gen_fmac():
    name = "mfmacc.s"
    t = CTest(name, "Matrix multiplication floating-point (FP32)", "mfmacc.s md, ms2, ms1",
              ["md(acc) = md + ms1(A, MxK) * ms2(B chuyen vi, NxK)^T, FP32, moi FMA lam tron RNE",
               "thu tu cong theo mang DiP: cot j cong k = j, j+1, j+2, j+3 (mod 4); M, N, K <= 4"], seed_of(name),
              notes=["fflags cua core ma tran khong doc duoc tu CPU -> chi so gia tri."])

    def run(c, md, ms2, ms1):
        c.exec(op_mfmacc(md, ms2, ms1)); c.dump_regs()

    c = t.case("01", "normal", "M=N=K=4, so nho / 2^-n -> ket qua chinh xac")
    A = [[1, 2, 3, 4], [0, 1, 0, 1], [-1, -2, -3, -4], [0.5, 0.25, 2, 8]]
    B = [[1, 0, 0, 0], [0, 1, 0, 0], [1, 1, 1, 1], [2, -1, 0.5, -0.25]]
    Cm = [[0, 0, 0, 0], [10, 20, 30, 40], [0.5, -0.5, 1.5, -1.5], [100, 200, 300, 400]]
    c.set_matrix(TR0, [[F(x) for x in r] for r in A], "A")
    c.set_matrix(TR1, [[F(x) for x in r] for r in B], "B")
    c.set_matrix(ACC0, [[F(x) for x in r] for r in Cm], "C")
    c.tile(4, 4, 4); run(c, ACC0, TR1, TR0)
    c = t.case("02", "normal", "M=N=K=4, ngau nhien (lam tron moi buoc FMA)")
    c.set_fp_rand(TR2); c.set_fp_rand(TR3); c.set_fp_rand(ACC1); c.tile(4, 4, 4); run(c, ACC1, TR3, TR2)
    c = t.case("03", "normal", "tile chua day M=3 N=2 K=3")
    c.set_fp_rand(TR0); c.set_fp_rand(TR1); c.set_fp_rand(ACC2); c.tile(3, 2, 3); run(c, ACC2, TR1, TR0)
    c = t.case("04", "normal", "K = 1: tich ngoai")
    c.set_fp_rand(TR1); c.set_fp_rand(TR2); c.set_fp_rand(ACC3); c.tile(4, 4, 1); run(c, ACC3, TR2, TR1)
    c = t.case("05", "edge", "gia tri dac biet: inf*0 -> NaN, inf-inf, NaN lan truyen, -0 + -0")
    PINF, NINF, QN, SN = 0x7F800000, 0xFF800000, 0x7FC00000, 0x7F800001
    A = [[PINF, F(1), F(1), F(1)], [F(1)] * 4, [0x80000000] * 4, [QN, F(2), F(3), F(4)]]
    B = [[F(0), F(1), F(1), F(1)], [F(1)] * 4, [F(1)] * 4, [F(1), SN, F(1), F(1)]]
    Cm = [[F(1)] * 4, [NINF, PINF, F(5), F(-5)], [0x80000000, 0x00000000, 0x80000000, F(1)], [F(1)] * 4]
    c.set_matrix(TR0, A, "A"); c.set_matrix(TR1, B, "B"); c.set_matrix(ACC0, Cm, "C"); c.tile(4, 4, 4); run(c, ACC0, TR1, TR0)
    c = t.case("06", "edge", "triet tieu lon 1e20 + 1 - 1e20 (phu thuoc thu tu cong DiP)")
    A = [[F(1e20), F(1), F(-1e20), F(1)], [F(1), F(1e20), F(1), F(-1e20)],
         [F(3), F(-3), F(2.0 ** -30), F(1)], [F(1.0 + 2.0 ** -23), F(-1), F(2.0 ** -24), F(2.0 ** -24)]]
    B = [[F(1)] * 4, [F(1)] * 4, [F(1)] * 4, [F(1), F(-1), F(1), F(-1)]]
    c.set_matrix(TR2, A, "A"); c.set_matrix(TR3, B, "B"); c.set_fill(ACC0, 0); c.tile(4, 4, 4); run(c, ACC0, TR3, TR2)
    c = t.case("07", "edge", "tran so -> +inf, underflow -> subnormal")
    A = [[0x7F7FFFFF, 0x7F7FFFFF, F(1), F(1)], [F(2.0 ** -70)] * 4, [0x00800000, 0x00000001, F(0.5), F(0.5)],
         [0xFF7FFFFF, F(1), F(1), F(1)]]
    B = [[F(2), F(2), F(0), F(0)], [F(2.0 ** -70)] * 4, [F(0.5), F(0.5), F(2.0 ** -126), F(2.0 ** -127)],
         [F(4), F(0), F(0), F(0)]]
    c.set_matrix(TR0, A, "A"); c.set_matrix(TR1, B, "B"); c.set_fill(ACC2, 0); c.tile(4, 4, 4); run(c, ACC2, TR1, TR0)
    c = t.case("08", "edge", "K = 8 > 4 -> illegal, khong ghi C")
    c.set_fp_rand(TR0); c.set_fp_rand(TR1); c.set_fp_rand(ACC1); c.tile(4, 4, 8); run(c, ACC1, TR1, TR0)
    c = t.case("09", "edge", "M = 0: C giu nguyen")
    c.set_fp_rand(TR0); c.set_fp_rand(TR1); c.set_fp_rand(ACC0); c.tile(0, 4, 4); run(c, ACC0, TR1, TR0)
    c = t.case("10", "edge", "ms1 = ms2 = tr3, md = acc3")
    c.set_fp_rand(TR3); c.set_fp_rand(ACC3); c.tile(4, 4, 4); run(c, ACC3, TR3, TR3)
    c = t.case("11", "edge", "mfmacc.s.h (s_size = 01, nguon FP16) chua ho tro -> phai bi bo qua")
    c.tile(4, 4, 4)
    c.exec(op_raw(enc_mma(0, 0, TR1, 1, TR0, 2, ACC0), "mfmacc.s.h acc0, tr1, tr0")); c.dump_regs()
    return t


# =============================================================================
# MISC (9) - theo gen_misc.py
# =============================================================================
def misc_test(name, syntax, sem):
    return CTest(name, "MISC (thao tac thanh ghi ma tran)", syntax, sem, seed_of(name),
                 notes=["Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi)."])


def gen_mzero():
    t = misc_test("mzero", "mzero md", ["md[i][j] = 0 voi moi i, j"])
    for cid, kind, desc, md, pre in [("01", "normal", "xoa tr1 (thanh ghi khac ngau nhien, giu nguyen)", TR1, "all"),
                                     ("02", "normal", "xoa acc2", ACC2, "all"),
                                     ("03", "normal", "xoa tr0", TR0, "all"),
                                     ("04", "normal", "xoa acc3", ACC3, None),
                                     ("05", "edge", "xoa thanh ghi da bang 0 (acc3)", ACC3, None),
                                     ("06", "edge", "tile M=N=K=1 khong anh huong: van xoa ca 16 word cua tr2", TR2, "tile")]:
        c = t.case(cid, kind, desc)
        if pre == "all":
            fill_all(c)
        if pre == "tile":
            c.set_fill(TR2, 0xFFFFFFFF); c.tile(1, 1, 1)
        c.exec(op_mzero(md)); c.dump_regs()
    c = t.case("07", "edge", "mzero2r (imm3 = 001) chua ho tro -> phai bi bo qua")
    fill_all(c)
    c.exec(op_raw(enc_raw(0, 3, 1, 0, 0, 0, 0, 0, ACC0), "mzero2r acc0")); c.dump_regs()
    return t


def gen_mmov():
    t = misc_test("mmov.mm", "mmov.mm md, ms1", ["md[i][j] = ms1[i][j] (tile hoac acc)"])
    for cid, kind, desc, md, ms1 in [("01", "normal", "tile -> tile: tr2 = tr1", TR2, TR1),
                                     ("02", "normal", "acc -> acc: acc3 = acc0", ACC3, ACC0),
                                     ("03", "normal", "tile -> acc: acc1 = tr3", ACC1, TR3),
                                     ("04", "normal", "acc -> tile: tr0 = acc2", TR0, ACC2),
                                     ("05", "edge", "md = ms1 (tr1 = tr1)", TR1, TR1)]:
        c = t.case(cid, kind, desc); fill_all(c); c.exec(op_mmov(md, ms1)); c.dump_regs()
    c = t.case("06", "edge", "gia tri bien 0 / 0xFFFFFFFF / 0x80000000 / 0x7FFFFFFF xen ke: tr3 = acc0")
    c.set(ACC0, [[0, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF][(i + j) % 4] for i in range(4) for j in range(4)])
    c.exec(op_mmov(TR3, ACC0)); c.dump_regs()
    c = t.case("07", "edge", "tile M=N=K=1 khong anh huong: acc2 = tr0 (ca 16 word)")
    fill_all(c); c.tile(1, 1, 1); c.exec(op_mmov(ACC2, TR0)); c.dump_regs()
    return t


def gen_mmovw_x_m():
    t = misc_test("mmovw.x.m", "mmovw.x.m rd, ms2, rs1",
                  ["x[rd] = ms2[idx / 4][idx % 4], idx = 4 bit thap cua rs1", "thanh ghi ma tran khong doi"])
    t.notes.append("rd x5/x8 cua testbench SV doi thanh x7/x29 (x5, x6 = t0, t1 giu rs1/rs2; x8 = frame pointer).")
    for cid, kind, desc, rd, ms2, idx, pre in [
            ("01", "normal", "doc phan tu 0 cua tr0 vao x7", 7, TR0, 0, "all"),
            ("02", "normal", "doc phan tu 6 ([1][2]) cua acc1 vao x10", 10, ACC1, 6, None),
            ("03", "normal", "doc phan tu 9 ([2][1]) cua tr2 vao x7", 7, TR2, 9, None),
            ("04", "edge", "phan tu cuoi idx = 15 cua acc3, rd = x31", 31, ACC3, 15, None),
            ("05", "edge", "gia tri 0x80000000 (tr3[2][3]) -> x29 nhan nguyen 32 bit", 29, TR3, 11, "int_min"),
            ("06", "edge", "rd = x0 -> khong ghi GPR (chi kiem tra lenh hoan thanh, trang thai khong doi)", 0, ACC0, 3, None),
            ("07", "edge", "idx = 17 -> 4 bit thap = 1 ([0][1])", 30, TR1, 17, None)]:
        c = t.case(cid, kind, desc)
        if pre == "all":
            fill_all(c)
        if pre == "int_min":
            w = [t.st.rf[TR3][i][j] for i in range(4) for j in range(4)]
            w[11] = 0x80000000
            c.set(TR3, w, "tr3[2][3] = INT32_MIN")
        c.exec(op_mmovw_x_m(rd, ms2), idx, 0, "t0 = %d" % idx); c.dump_regs()
    return t


def gen_mmovw_m_x():
    t = misc_test("mmovw.m.x", "mmovw.m.x md, rs2, rs1",
                  ["md[idx / 4][idx % 4] = x[rs2], idx = 4 bit thap cua rs1", "cac phan tu khac giu nguyen"])
    for cid, kind, desc, md, idx, val, pre in [
            ("01", "normal", "ghi 0x12345678 vao phan tu 0 cua tr0", TR0, 0, 0x12345678, "all"),
            ("02", "normal", "ghi vao phan tu 9 ([2][1]) cua acc2", ACC2, 9, 0xCAFEBABE, None),
            ("03", "normal", "ghi vao phan tu 6 ([1][2]) cua tr1", TR1, 6, 0x00000042, None),
            ("04", "edge", "phan tu cuoi idx = 15 cua acc3, 0xFFFFFFFF", ACC3, 15, 0xFFFFFFFF, None),
            ("05", "edge", "ghi 0 vao phan tu 5 cua tr3", TR3, 5, 0, None),
            ("06", "edge", "tile M=N=K=1 khong anh huong: phan tu 14 cua acc0", ACC0, 14, 0x80000000, "tile"),
            ("07", "edge", "idx = 18 -> 4 bit thap = 2 ([0][2]) cua acc1", ACC1, 18, 0x5A5A5A5A, None)]:
        c = t.case(cid, kind, desc)
        if pre == "all":
            fill_all(c)
        if pre == "tile":
            c.tile(1, 1, 1)
        c.exec(op_mmovw_m_x(md), idx, val, "t0 = %d, t1 = 0x%08X" % (idx, val)); c.dump_regs()
    return t


def gen_mdupw():
    t = misc_test("mdupw.m.x", "mdupw.m.x md, rs2", ["md[i][j] = x[rs2] voi moi i, j"])
    for cid, kind, desc, md, val, pre in [("01", "normal", "tr1 = 0x12345678", TR1, 0x12345678, "all"),
                                          ("02", "normal", "acc0 = 0xDEADBEEF", ACC0, 0xDEADBEEF, None),
                                          ("03", "edge", "acc3 = 0xFFFFFFFF", ACC3, 0xFFFFFFFF, None),
                                          ("04", "edge", "tr3 = 0 (nhu mzero)", TR3, 0, None),
                                          ("05", "edge", "tile M=N=K=1 khong anh huong: tr0 = 0x80000001", TR0, 0x80000001, "tile")]:
        c = t.case(cid, kind, desc)
        if pre == "all":
            fill_all(c)
        if pre == "tile":
            c.tile(1, 1, 1)
        c.exec(op_mdupw(md), 0, val, "t1 = 0x%08X" % val); c.dump_regs()
    c = t.case("06", "edge", "mdupb.m.x (d_size = 00) chua ho tro -> phai bi bo qua")
    fill_all(c)
    c.exec(op_raw(enc_mdupw(TR2, X_RS2, ds=0), "mdupb.m.x tr2, t1"), 0, 0xAB); c.dump_regs()
    return t


SLIDES = [("mrslidedown", 5, "hang", "md[i][:] = ms1[i+imm][:] neu i+imm < 4, nguoc lai 0"),
          ("mrslideup", 6, "hang", "md[i][:] = ms1[i-imm][:] neu i >= imm, nguoc lai 0"),
          ("mcslidedown.w", 7, "cot", "md[:][j] = ms1[:][j+imm] neu j+imm < 4, nguoc lai 0"),
          ("mcslideup.w", 8, "cot", "md[:][j] = ms1[:][j-imm] neu j >= imm, nguoc lai 0")]


def gen_slide(name, f4, what, sem):
    t = misc_test(name, "%s md, ms1, imm3" % name, [sem, "chi dung 2 bit thap cua imm3; md, ms1 cung loai"])
    for cid, kind, desc, md, ms1, imm, pre in [
            ("01", "normal", "dich 1 %s: tr1 <- tr0" % what, TR1, TR0, 1, "all"),
            ("02", "normal", "dich 2 %s: acc1 <- acc0" % what, ACC1, ACC0, 2, "all"),
            ("03", "normal", "dich 3 %s: tr3 <- tr2" % what, TR3, TR2, 3, "all"),
            ("04", "edge", "imm = 0: md = ms1", ACC2, ACC3, 0, "all"),
            ("05", "edge", "md = ms1 (tr2 dich tai cho 1 %s)" % what, TR2, TR2, 1, "all"),
            ("06", "edge", "tile M=N=K=1 khong anh huong: acc2 <- acc3, imm = 1", ACC2, ACC3, 1, "tile"),
            ("07", "edge", "imm = 5 -> 2 bit thap -> dich 1 %s" % what, TR0, TR1, 5, "all")]:
        c = t.case(cid, kind, desc)
        fill_all(c)
        if pre == "tile":
            c.tile(1, 1, 1)
        c.exec(op_slide(name, f4, md, ms1, imm)); c.dump_regs()
    c = t.case("08", "edge", "md la tile, ms1 la acc (khac loai) -> encoding khong hop le, phai bi bo qua")
    fill_all(c)
    c.exec(op_slide(name, f4, TR1, ACC0, 1, legal=False)); c.dump_regs()
    return t


# =============================================================================
# Configuration (7)
# =============================================================================
def probe(c):
    """Kiem tra CSR tile gian tiep: msce32 acc0 (M hang x N cot) va msae8 tr0 (M hang x K byte)
    vao 2 vung nho lap day 0xA5. Tile vuot gioi han -> lenh store illegal -> khong ghi."""
    b1 = c.fill_buf(16)
    b2 = c.fill_buf(16)
    c.exec(op_ls("msce32", ACC0), Addr("out", 4 * b1), 16, "probe M x N")
    c.exec(op_ls("msae8", TR0), Addr("out", 4 * b2), 16, "probe M x K")
    c.check_buf(b1, 16, "probe_msce32")
    c.check_buf(b2, 16, "probe_msae8")


CFG = {"msettilemi": ("mtilem", 4, False), "msettilem": ("mtilem", 4, True),
       "msettileni": ("mtilen", 4, False), "msettilen": ("mtilen", 4, True),
       "msettileki": ("mtilek", 16, False), "msettilek": ("mtilek", 16, True)}


def gen_cfg(name):
    csr, mx, use_rs1 = CFG[name]
    t = CTest(name, "Configuration", "%s %s" % (name, "rs1" if use_rs1 else "uimm10"),
              ["%s = %s (giu nguyen gia tri, khong clamp); lenh dung tile kiem tra gioi han" % (csr, "x[rs1]" if use_rs1 else "uimm10"),
               "CSR khac va thanh ghi ma tran khong doi"], seed_of(name),
              notes=["CSR tile khong doc duoc tu CPU: sau lenh, msce32 acc0 / msae8 tr0 (probe) ghi so hang/cot",
                     "dung theo CSR moi; gia tri > gioi han -> probe illegal, khong ghi gi.",
                     "Trang thai dau moi case: M=2 N=3 K=5."])
    vals = ([3, mx, 1, 0, mx + 1, 0xFFFFFFFF, 0x80000000, 0x00010002] if use_rs1
            else [mx, 2, 1, 0, mx + 1, 1023, 7 if mx == 4 else 15])
    for i, v in enumerate(vals):
        kind = "normal" if i < 3 or (i == 6 and not use_rs1) else "edge"
        d = {0: "gia tri hop le", 1: "gia tri lon nhat hop le" if use_rs1 else "gia tri 2", 2: "gia tri 1",
             3: "gia tri 0 (tile rong)", 4: "vuot gioi han -> CSR giu %d, lenh dung tile la illegal" % v}.get(i, "")
        if i == 0 and not use_rs1:
            d = "gia tri lon nhat hop le"
        if v == 1023:
            d = "uimm10 lon nhat (1023)"
        if v >= 0x80000000:
            d = "CSR giu du 32 bit khong dau"
        if v == 0x00010002:
            d = "CSR giu 65538, khong cat bit (neu cat -> 2 se ghi 2 hang)"
        if i == 6 and not use_rs1:
            d = "gia tri %d (vuot gioi han)" % v
            kind = "edge"
        c = t.case("%02d" % (i + 1), kind, "%s = %d (0x%X): %s" % ("rs1" if use_rs1 else "imm", v, v, d))
        c.set_rand(ACC0); c.set_rand(TR0); c.tile(2, 3, 5)
        if use_rs1:
            c.exec(op_cfg(name), v, 0, "t0 = 0x%08X" % v)
        else:
            c.exec(op_cfg(name, v))
        probe(c)
        c.dump_regs()
    return t


def gen_mrelease():
    t = CTest("mrelease", "Configuration", "mrelease",
              ["bao du lieu thanh ghi ma tran co the bo (mstatus.MS = initial)",
               "RTL chua co mstatus.MS -> lenh phai hoan thanh, khong doi CSR tile / thanh ghi ma tran"],
              seed_of("mrelease"), notes=["CSR tile kiem tra gian tiep bang probe msce32 / msae8 (xem test msettile*)."])
    c = t.case("01", "normal", "ngay sau reset (CSR = 0, thanh ghi = 0): probe khong ghi gi")
    c.exec(op_cfg("mrelease")); probe(c); c.dump_regs()
    c = t.case("02", "normal", "sau khi nap du lieu va cau hinh M=3 N=2 K=7: khong gi thay doi")
    fill_all(c); c.tile(3, 2, 7); c.exec(op_cfg("mrelease")); probe(c); c.dump_regs()
    c = t.case("03", "edge", "2 lenh mrelease lien tiep")
    c.tile(3, 2, 7); c.exec(op_cfg("mrelease")); c.exec(op_cfg("mrelease")); probe(c); c.dump_regs()
    c = t.case("04", "edge", "mrelease voi t0 = t1 = 0xFFFFFFFF (lenh khong doc rs1)")
    c.tile(3, 2, 7); c.exec(op_cfg("mrelease"), 0xFFFFFFFF, 0xFFFFFFFF); probe(c); c.dump_regs()
    return t


# =============================================================================
def all_tests():
    ts = []
    ts += [gen_cfg(n) for n in ["msettilek", "msettileki", "msettilem", "msettilemi", "msettilen", "msettileni"]]
    ts.append(gen_mrelease())
    ts += [gen_ls(n, m, e, s) for n, m, e, s in LS]
    ts += [gen_int_mac(n, v, s) for n, v, s in INT_MAC] + [gen_fmac()]
    for op, f4, text, sh in EW_INT_OPS:
        ts += [gen_ew_int(op, f4, text, sh, True), gen_ew_int(op, f4, text, sh, False)]
    ts += [gen_fp_ew(op, f4, text) for op, f4, text in FP_EW]
    ts += [gen_mzero(), gen_mmov(), gen_mmovw_x_m(), gen_mmovw_m_x(), gen_mdupw()]
    ts += [gen_slide(n, f4, w, s) for n, f4, w, s in SLIDES]
    return ts


def main():
    want = set(sys.argv[1:])
    rt = os.path.join(ROOT, "runtime")
    h, c = render_runtime()
    with open(os.path.join(rt, "ctest.h"), "w", encoding="utf-8", newline="\n") as f:
        f.write(h)
    with open(os.path.join(rt, "ctest.c"), "w", encoding="utf-8", newline="\n") as f:
        f.write(c)
    n = 0
    names = []
    for t in all_tests():
        if want and t.name not in want:
            continue
        t.write(os.path.join(ROOT, "tests"))
        names.append(t.name)
        n += 1
        print("%-14s %2d case  %5d diem kiem tra  ct_out %d word" % (
            t.name, len(t.cases), sum(len(c.checks) for c in t.cases), t.nout))
    if not want:
        with open(os.path.join(ROOT, "tests", "test_list.txt"), "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(names) + "\n")
    print("Da sinh %d test trong %s" % (n, os.path.join(ROOT, "tests")))


if __name__ == "__main__":
    main()
