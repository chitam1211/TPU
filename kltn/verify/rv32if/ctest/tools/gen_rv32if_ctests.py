#!/usr/bin/env python3
r"""gen_rv32if_ctests: sinh test C tung lenh RV32I / RV32F (+ CSR fflags/frm/fcsr) cho SoC rv32if_xif_soc.

  python3 verify/rv32if/ctest/tools/gen_rv32if_ctests.py          # sinh lai tat ca
  python3 verify/rv32if/ctest/tools/gen_rv32if_ctests.py add fadd.s

Moi lenh -> tests/<lenh>/test.c + expect.json (cung dinh dang Verify/matrix/ctest, de
verify/fpga/tools/build_fpga.py dong goi duoc vao scenario 1) va tests/test_list.txt.

Cach test: chuong trinh chay tren CPU cua SoC, moi case la mot vong lap doc bang toan hang trong DMEM,
chay DUNG 1 lenh can test (inline asm, thanh ghi / rm / imm co dinh trong ma lenh), ghi ket qua vao
ct_out[] (lenh F: ca gia tri va fflags, xoa fflags truoc moi lenh). ct_out[0] = so case da chay xong.
Gia tri mong doi:
  - RV32I: mo hinh Python trong file nay (vai dong / lenh).
  - RV32F: kltn/scripts/fp32_ref.py (tinh chinh xac bang phan so, lam tron 1 lan; da doi chieu voi
    Sail qua ACT4), dung cho ca ket qua lan fflags, ca 5 che do lam tron tinh va dong (frm).
Du lieu ngau nhien sinh tu seed co dinh -> chay lai cho cung file.
"""
import json
import os
import random
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))          # verify/rv32if/ctest
KLTN = os.path.dirname(os.path.dirname(os.path.dirname(ROOT)))             # kltn
TESTS = os.path.join(ROOT, "tests")
sys.path.insert(0, os.path.join(KLTN, "scripts"))
import fp32_ref as F  # noqa: E402

M32 = 0xFFFFFFFF
ALL = M32
RM = F.RM_NAMES                      # rne rtz rdn rup rmm


def s32(x):
    x &= M32
    return x - (1 << 32) if x & 0x80000000 else x


def sx12(imm):
    return imm & M32


# =============================================================================
# Khung sinh 1 test
# =============================================================================
class Test:
    def __init__(self, name, kind, group, syntax, semantics, seed):
        self.name, self.kind, self.group, self.syntax, self.sem = name, kind, group, syntax, semantics
        self.rng = random.Random(seed)
        self.cases, self.decls, self.body, self.helpers = [], [], [], []
        self.nout = 1                                   # ct_out[0] = so case da xong
        self.narr = 0
        self.memo = {}

    # ---- bo nho ----
    def array(self, words, align=4):
        key = tuple(w & M32 for w in words)
        if key in self.memo:                            # cung bang toan hang cho nhieu case (moi rm)
            return self.memo[key]
        name = "in%d" % self.narr
        self.memo[key] = name
        self.narr += 1
        rows = ["    " + ", ".join("0x%08Xu" % (w & M32) for w in words[i:i + 6]) for i in range(0, len(words), 6)]
        self.decls.append("static const uint32_t %s[%d] __attribute__((aligned(%d))) = {\n%s\n};"
                          % (name, len(words), align, ",\n".join(rows)))
        return name

    def out(self, n):
        b = self.nout
        self.nout += n
        return b

    def case(self, kind, desc, code, checks):
        cid = "%02d" % (len(self.cases) + 1)
        self.cases.append({"id": cid, "kind": kind, "desc": desc, "checks": checks})
        self.body.append("    /* ---- CASE %s [%s] %s ---- */\n%s\n    ct_out[0] = %d;\n"
                         % (cid, kind, desc, code.rstrip(), len(self.cases)))

    # ---- vong lap: 1 lenh tren bang toan hang ----
    def loop(self, kind, desc, asm, vecs, golden, label, nres=1, clob=("t0", "t1"), pre="", post=""):
        """asm: chuoi lenh, %0..%{nres-1} = ket qua, %{nres}.. = toan hang p[0..k-1].
        golden(v) -> tuple nres gia tri; label(v) -> chuoi."""
        k = len(vecs[0])
        arr = self.array([w for v in vecs for w in v])
        base = self.out(nres * len(vecs))
        outs = ", ".join('"=&r"(r%d)' % j for j in range(nres))
        ins = ", ".join('"r"(p[%d])' % j for j in range(k))
        cl = ", ".join('"%s"' % c for c in tuple(clob) + ("memory",))
        stores = " ".join("o[%d] = r%d;" % (j, j) for j in range(nres))
        code = ("    {\n        const uint32_t *p = %s; uint32_t *o = &ct_out[%d];\n%s"
                "        for (int i = 0; i < %d; i++, p += %d, o += %d) {\n"
                "            uint32_t %s;\n"
                "            __asm__ volatile(\"%s\" : %s : %s : %s);\n"
                "            %s\n        }\n%s    }"
                % (arr, base, pre, len(vecs), k, nres, ", ".join("r%d" % j for j in range(nres)),
                   asm, outs, ins, cl, stores, post))
        checks = []
        for i, v in enumerate(vecs):
            g = golden(v)
            lab = label(v)
            for j in range(nres):
                suffix = "" if nres == 1 else (" kq", " fflags")[j]
                checks.append([base + nres * i + j, g[j] & M32, ALL, lab + suffix])
        self.case(kind, desc, code, checks)

    # ---- danh sach cau lenh rieng (imm / nhan nhay khac nhau) ----
    def stmts(self, kind, desc, items, clob=("t0", "t1")):
        """items: (asm, [bieu thuc C cho %1..], gia tri mong doi, nhan); %0 = ket qua."""
        base = self.out(len(items))
        cl = ", ".join('"%s"' % c for c in tuple(clob) + ("memory",))
        lines, checks = [], []
        for i, (asm, ins, exp, lab) in enumerate(items):
            insc = ", ".join('"r"(%s)' % e for e in ins)
            lines.append("    { uint32_t r; __asm__ volatile(\"%s\" : \"=&r\"(r) : %s : %s); ct_out[%d] = r; }"
                         % (asm, insc, cl, base + i))
            # exp = None: gia tri khong xac dinh (vd. fcsr luc reset) -> care = 0
            checks.append([base + i, 0 if exp is None else exp & M32, 0 if exp is None else ALL, lab])
        self.case(kind, desc, "\n".join(lines), checks)

    # ---- xuat file ----
    def write(self):
        d = os.path.join(TESTS, self.name)
        os.makedirs(d, exist_ok=True)
        lst = "\n".join(" *   %s [%-6s] %s" % (c["id"], c["kind"], c["desc"]) for c in self.cases)
        nchk = sum(len(c["checks"]) for c in self.cases)
        src = ("/* =============================================================================\n"
               " * Test C lenh : %s\n * Nhom lenh   : %s\n * Cu phap     : %s\n * Ngu nghia   : %s\n"
               " * Danh sach case (%d case, %d diem kiem tra):\n%s\n"
               " * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong\n"
               " * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.\n"
               " * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.\n"
               " * ============================================================================= */\n"
               "#include <stdint.h>\n\nuint32_t ct_out[%d] __attribute__((aligned(16)));\n%s\n\n%s\n"
               "int main(void)\n{\n%s    return 0;\n}\n"
               % (self.name, self.group, self.syntax, self.sem, len(self.cases), nchk, lst, self.nout,
                  "\n".join(self.decls), "\n".join(self.helpers), "\n".join(self.body)))
        with open(os.path.join(d, "test.c"), "w", encoding="utf-8", newline="\n") as f:
            f.write(src)
        with open(os.path.join(d, "expect.json"), "w", encoding="utf-8", newline="\n") as f:
            f.write('{\n"name": %s,\n"kind": %s,\n"group": %s,\n"syntax": %s,\n"semantics": %s,\n"out_words": %d,\n"cases": [\n'
                    % (json.dumps(self.name), json.dumps(self.kind), json.dumps(self.group, ensure_ascii=False),
                       json.dumps(self.syntax), json.dumps(self.sem, ensure_ascii=False), self.nout))
            for ci, c in enumerate(self.cases):
                f.write('{"id": "%s", "kind": "%s", "desc": %s, "checks": [\n' % (c["id"], c["kind"],
                                                                                json.dumps(c["desc"], ensure_ascii=False)))
                f.write(",\n".join(json.dumps(ch) for ch in c["checks"]))
                f.write("\n]}%s\n" % ("," if ci + 1 < len(self.cases) else ""))
            f.write("]\n}\n")
        return len(self.cases), nchk


# =============================================================================
# RV32I
# =============================================================================
XS = [0x00000000, 0x00000001, 0x00000002, 0x7FFFFFFF, 0x80000000, 0x80000001, 0xFFFFFFFF, 0xFFFFFFFE,
      0x55555555, 0xAAAAAAAA, 0x0000FFFF, 0xFFFF0000, 0x12345678, 0x0000001F, 0x00000020, 0x7FFFFFFE]

R_OPS = {
    "add": (lambda a, b: a + b, "rd = rs1 + rs2 (wrap 32 bit)"),
    "sub": (lambda a, b: a - b, "rd = rs1 - rs2 (wrap 32 bit)"),
    "sll": (lambda a, b: a << (b & 31), "rd = rs1 << rs2[4:0]"),
    "slt": (lambda a, b: int(s32(a) < s32(b)), "rd = (rs1 < rs2) co dau"),
    "sltu": (lambda a, b: int(a < b), "rd = (rs1 < rs2) khong dau"),
    "xor": (lambda a, b: a ^ b, "rd = rs1 ^ rs2"),
    "srl": (lambda a, b: a >> (b & 31), "rd = rs1 >> rs2[4:0] (logic)"),
    "sra": (lambda a, b: s32(a) >> (b & 31), "rd = rs1 >> rs2[4:0] (so hoc)"),
    "or": (lambda a, b: a | b, "rd = rs1 | rs2"),
    "and": (lambda a, b: a & b, "rd = rs1 & rs2"),
}
I_OPS = {
    "addi": ("add", "rd = rs1 + sext(imm12)"), "slti": ("slt", "rd = (rs1 < sext(imm12)) co dau"),
    "sltiu": ("sltu", "rd = (rs1 < sext(imm12)) khong dau (imm van mo rong dau)"),
    "xori": ("xor", "rd = rs1 ^ sext(imm12)"), "ori": ("or", "rd = rs1 | sext(imm12)"),
    "andi": ("and", "rd = rs1 & sext(imm12)"),
    "slli": ("sll", "rd = rs1 << shamt"), "srli": ("srl", "rd = rs1 >> shamt (logic)"),
    "srai": ("sra", "rd = rs1 >> shamt (so hoc)"),
}
IMMS = [0, 1, -1, 2047, -2048, 0x555, -0x556, 0x7F]
SHAMTS = [0, 1, 2, 15, 16, 30, 31]


def xrand(t, n):
    return [t.rng.getrandbits(32) for _ in range(n)]


def gen_r(name):
    fn, sem = R_OPS[name]
    t = Test(name, "rv32i", "RV32I tinh toan thanh ghi - thanh ghi (R-type)", "%s rd, rs1, rs2" % name, sem, zlib.crc32(name.encode()))
    lab = lambda v: "rs1=%08x rs2=%08x" % v
    g = lambda v: (fn(v[0], v[1]),)
    t.loop("normal", "bang gia tri bien: moi cap trong 16 gia tri (0, +-1, INT_MIN/MAX, mau bit, 31/32 cho dich)",
           "%s %%0,%%1,%%2" % name, [(a, b) for a in XS for b in XS], g, lab)
    t.loop("normal", "64 cap ngau nhien", "%s %%0,%%1,%%2" % name, list(zip(xrand(t, 64), xrand(t, 64))), g, lab)
    t.loop("edge", "rd = rs1 = rs2 (cung 1 thanh ghi t0)", "mv t0,%%1\\n\\t%s t0,t0,t0\\n\\tmv %%0,t0" % name,
           [(a,) for a in XS], lambda v: (fn(v[0], v[0]),), lambda v: "t0=%08x" % v)
    t.loop("edge", "rd = x0: ket qua bi bo, x0 van = 0", "%s zero,%%1,%%2\\n\\tmv %%0,zero" % name,
           [(a, b) for a, b in zip(XS, XS[::-1])], lambda v: (0,), lab)
    # t0 = a; t0 = op(t0, b); t0 = op(t0, b); rd = op(b, t0)
    chain = lambda v: (fn(v[1], fn(fn(v[0], v[1]) & M32, v[1]) & M32),)
    t.loop("edge", "3 lenh phu thuoc lien tiep (forwarding EX->EX, MEM->EX), toan hang dao vi tri",
           "mv t0,%%1\\n\\t%s t0,t0,%%2\\n\\t%s t0,t0,%%2\\n\\t%s %%0,%%2,t0" % (name, name, name),
           list(zip(xrand(t, 24), XS + XS[:8])), chain, lab)
    return t


def gen_i(name):
    base, sem = I_OPS[name]
    fn = R_OPS[base][0]
    shift = name in ("slli", "srli", "srai")
    t = Test(name, "rv32i", "RV32I tinh toan voi hang so (I-type)", "%s rd, rs1, %s" % (name, "shamt" if shift else "imm12"),
             sem, zlib.crc32(name.encode()))
    vals = XS + xrand(t, 16)
    for imm in (SHAMTS if shift else IMMS):
        kind = "normal" if imm in (1, 0x555, 2, 15) else "edge"
        t.loop(kind, "%s = %d, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)" % ("shamt" if shift else "imm", imm),
               "%s %%0,%%1,%d" % (name, imm), [(a,) for a in vals],
               lambda v, imm=imm: (fn(v[0], sx12(imm)),), lambda v, imm=imm: "rs1=%08x imm=%d" % (v[0], imm))
    t.loop("edge", "rd = rs1 (cung t0)", "mv t0,%%1\\n\\t%s t0,t0,%d\\n\\tmv %%0,t0" % (name, 5 if shift else -7),
           [(a,) for a in XS], lambda v: (fn(v[0], sx12(5 if shift else -7)),), lambda v: "t0=%08x" % v[0])
    t.loop("edge", "rd = x0", "%s zero,%%1,%d\\n\\tmv %%0,zero" % (name, 3), [(a,) for a in XS[:8]],
           lambda v: (0,), lambda v: "rs1=%08x" % v[0])
    return t


def gen_lui_auipc(name):
    imms = [0, 1, 0x7FFFF, 0x80000, 0xFFFFF, 0x12345, 0xABCDE, 0x00800]
    if name == "lui":
        t = Test(name, "rv32i", "RV32I hang so lon (U-type)", "lui rd, imm20", "rd = imm20 << 12", 11)
        t.stmts("normal", "8 gia tri imm20 (0, 1, bien dau 0x7FFFF/0x80000, 0xFFFFF, mau bit)",
                [("lui %%0,0x%x" % i, [], i << 12, "imm20=0x%05x" % i) for i in imms])
        t.stmts("edge", "lui roi addi am (cap lui/addi cua li): 0x12345FFF = lui 0x12346 + addi -1",
                [("lui %0,0x12346\\n\\taddi %0,%0,-1", [], 0x12345FFF, "lui+addi -1"),
                 ("lui %0,0x80000\\n\\taddi %0,%0,-2048", [], 0x7FFFF800, "lui 0x80000 + addi -2048")])
        t.stmts("edge", "rd = x0", [("lui zero,0x12345\\n\\tmv %0,zero", [], 0, "x0")])
        return t
    t = Test(name, "rv32i", "RV32I cong PC (U-type)", "auipc rd, imm20", "rd = pc + (imm20 << 12)", 12)
    t.stmts("normal", "auipc rd, imm roi auipc t0, 0 o lenh ke tiep: rd - t0 = (imm << 12) - 4",
            [("auipc %%0,0x%x\\n\\tauipc t0,0\\n\\tsub %%0,%%0,t0" % i, [], (i << 12) - 4, "imm20=0x%05x" % i)
             for i in imms])
    t.stmts("edge", "auipc 0 hai lan cach nhau 3 lenh: hieu = 12",
            [("auipc %0,0\\n\\tnop\\n\\tnop\\n\\tauipc t0,0\\n\\tsub %0,t0,%0", [], 12, "pc+12")])
    return t


BR = {
    "beq": (lambda a, b: a == b, "nhay neu rs1 == rs2"), "bne": (lambda a, b: a != b, "nhay neu rs1 != rs2"),
    "blt": (lambda a, b: s32(a) < s32(b), "nhay neu rs1 < rs2 (co dau)"),
    "bge": (lambda a, b: s32(a) >= s32(b), "nhay neu rs1 >= rs2 (co dau)"),
    "bltu": (lambda a, b: a < b, "nhay neu rs1 < rs2 (khong dau)"),
    "bgeu": (lambda a, b: a >= b, "nhay neu rs1 >= rs2 (khong dau)"),
}
BXS = [0x00000000, 0x00000001, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000, 0x80000001, 0x12345678, 0xFFFFFFFE]


def gen_branch(name):
    fn, sem = BR[name]
    t = Test(name, "rv32i", "RV32I re nhanh co dieu kien (B-type)", "%s rs1, rs2, offset" % name, sem, zlib.crc32(name.encode()))
    pairs = [(a, b) for a in BXS for b in BXS]
    g = lambda v: (int(fn(v[0], v[1])),)
    lab = lambda v: "rs1=%08x rs2=%08x" % v
    t.loop("normal", "nhay toi (+8): 64 cap gia tri bien (co dau / khong dau khac nhau), kq 1 = nhay",
           "li %%0,1\\n\\t%s %%1,%%2,1f\\n\\tli %%0,0\\n1:" % name, pairs, g, lab)
    t.loop("normal", "nhay lui (offset am): kq 1 = nhay",
           "li %%0,0\\n\\tj 2f\\n1:\\tli %%0,1\\n\\tj 3f\\n2:\\t%s %%1,%%2,1b\\n3:" % name, pairs, g, lab)
    t.loop("normal", "32 cap ngau nhien (nua bang nhau)", "li %%0,1\\n\\t%s %%1,%%2,1f\\n\\tli %%0,0\\n1:" % name,
           [(a, a if i % 2 else b) for i, (a, b) in enumerate(zip(xrand(t, 32), xrand(t, 32)))], g, lab)
    t.loop("edge", "offset lon (~2.8 KB, bit 11 cua imm): 700 lenh 'li %0,0' o giua",
           "li %%0,1\\n\\t%s %%1,%%2,1f\\n\\t.fill 700,4,0x00000013\\n\\tli %%0,0\\n1:" % name,
           pairs[::9], g, lab)
    t.loop("edge", "rs1 = rs2 cung thanh ghi", "li %%0,1\\n\\t%s %%1,%%1,1f\\n\\tli %%0,0\\n1:" % name,
           [(a,) for a in BXS], lambda v: (int(fn(v[0], v[0])),), lambda v: "rs1=rs2=%08x" % v[0])
    return t


def gen_jal():
    t = Test("jal", "rv32i", "RV32I nhay vo dieu kien (J-type)", "jal rd, offset", "rd = pc + 4; pc = pc + offset", 21)
    t.stmts("normal", "jal toi: link - pc(auipc truoc do) = 8, lenh bi nhay qua khong chay",
            [("auipc t0,0\\n\\tjal %0,1f\\n\\tli t0,0\\n1:\\tsub %0,%0,t0", [], 8, "jal +8")])
    t.stmts("normal", "jal lui (offset am)",
            [("auipc t0,0\\n\\tj 2f\\n1:\\tsub %0,%0,t0\\n\\tj 3f\\n2:\\tjal %0,1b\\n3:", [], 20, "jal lui")])
    t.stmts("edge", "offset lon +4004 byte (bit 11, 12 cua imm), 1000 lenh 'li t0,0' o giua",
            [("auipc t0,0\\n\\tjal %0,1f\\n\\t.fill 1000,4,0x00000293\\n1:\\tsub %0,%0,t0", [], 8, "jal +4004")])
    t.stmts("edge", "jal x0 (j): khong ghi link",
            [("li %0,7\\n\\tjal zero,1f\\n\\tli %0,0\\n1:", [], 7, "jal x0")])
    t.stmts("edge", "dung link ngay sau jal (phu thuoc WB->EX)",
            [("auipc t0,0\\n\\tjal t1,1f\\n1:\\tsub %0,t1,t0", [], 8, "link dung ngay")])
    return t


def gen_jalr():
    t = Test("jalr", "rv32i", "RV32I nhay gian tiep (I-type)", "jalr rd, imm(rs1)",
             "rd = pc + 4; pc = (rs1 + sext(imm)) & ~1", 22)
    items = []
    for imm in (0, 12, -16, 2047, -2048):
        items.append(("la t1,1f%+d\\n\\tauipc t0,0\\n\\tjalr %%0,%d(t1)\\n\\tli t0,0\\n1:\\tsub %%0,%%0,t0"
                      % (-imm, imm), [], 8, "imm=%d" % imm))
    t.stmts("normal", "dich = rs1 + imm voi imm 0, 12, -16, 2047, -2048; link - pc(auipc) = 8", items)
    t.stmts("edge", "dich le (rs1 + imm co bit 0 = 1): bit 0 bi xoa",
            [("la t1,1f\\n\\taddi t1,t1,1\\n\\tauipc t0,0\\n\\tjalr %0,0(t1)\\n\\tli t0,0\\n1:\\tsub %0,%0,t0",
              [], 8, "rs1 le"),
             ("la t1,1f\\n\\tauipc t0,0\\n\\tjalr %0,1(t1)\\n\\tli t0,0\\n1:\\tsub %0,%0,t0", [], 8, "imm le")])
    t.stmts("edge", "rd = rs1: dich tinh tu rs1 CU",
            [("la t1,1f\\n\\tauipc t0,0\\n\\tjalr t1,0(t1)\\n\\tli t0,0\\n1:\\tsub %0,t1,t0", [], 8, "rd=rs1")])
    t.stmts("edge", "jalr x0 (ret): khong ghi link",
            [("li %0,5\\n\\tla t1,1f\\n\\tjalr zero,0(t1)\\n\\tli %0,0\\n1:", [], 5, "jalr x0")])
    t.stmts("edge", "rs1 vua tinh o lenh truoc (forwarding vao dich nhay)",
            [("auipc t0,0\\n\\taddi t1,t0,16\\n\\tjalr %0,0(t1)\\n\\tli t0,0\\n\\tsub %0,%0,t0", [], 12, "rs1 forwarding")])
    return t


LD_WORDS = [0x80FF7F01, 0x7FFF8000, 0x12345678, 0xFEDCBA98, 0x00000000, 0xFFFFFFFF, 0x8000007F, 0x01800180]
LD_IMMS = [0, 1, -1, 2, -2, 3, 5, -6, 2047, -2048, 100, -100]


def ld_bytes():
    b = bytearray()
    for w in LD_WORDS:
        b += w.to_bytes(4, "little")
    return b


def gen_load(name):
    size = {"lb": 1, "lbu": 1, "lh": 2, "lhu": 2, "lw": 4}[name]
    signed = name in ("lb", "lh", "lw")
    t = Test(name, "rv32i", "RV32I nap tu bo nho", "%s rd, imm(rs1)" % name,
             "rd = %s(mem[rs1 + sext(imm)], %d byte)" % ("sext" if signed else "zext", size), zlib.crc32(name.encode()))
    t.decls.append("static const uint32_t ld_buf[%d] __attribute__((aligned(16))) = {%s};"
                   % (len(LD_WORDS), ", ".join("0x%08Xu" % w for w in LD_WORDS)))
    mem = ld_bytes()

    def val(off):
        v = int.from_bytes(mem[off:off + size], "little")
        if signed and v >> (8 * size - 1):
            v -= 1 << (8 * size)
        return v

    items = []
    offs = list(range(0, len(mem), size))
    for i, off in enumerate(offs):
        imm = LD_IMMS[i % len(LD_IMMS)]
        items.append(("%s %%0,%d(%%1)" % (name, imm), ["(uint32_t)(uintptr_t)ld_buf + %d - (%d)" % (off, imm)],
                      val(off), "off=%d imm=%d" % (off, imm)))
    t.stmts("normal", "moi vi tri %d byte trong 32 byte mau (bit dau 0/1 o moi byte), imm thay doi (ca 2047, -2048)"
            % size, items)
    t.stmts("edge", "rd = x0: khong ghi",
            [("%s zero,0(%%1)\\n\\tmv %%0,zero" % name, ["(uint32_t)(uintptr_t)ld_buf"], 0, "x0")])
    t.stmts("edge", "dung ket qua ngay lenh sau (load-use: stall + forwarding)",
            [("%s t0,0(%%1)\\n\\taddi %%0,t0,1" % name, ["(uint32_t)(uintptr_t)ld_buf"], val(0) + 1, "load-use +1"),
             ("%s t0,%d(%%1)\\n\\tadd %%0,t0,t0" % (name, size), ["(uint32_t)(uintptr_t)ld_buf"], 2 * val(size),
              "load-use x2")])
    t.stmts("edge", "rs1 = rd (ghi de chinh thanh ghi dia chi)",
            [("mv t0,%%1\\n\\t%s t0,4(t0)\\n\\tmv %%0,t0" % name, ["(uint32_t)(uintptr_t)ld_buf"], val(4), "rd=rs1")])
    return t


ST_VALS = [0x8C7B6A59, 0x01234567, 0xFFFFFFFF, 0x00000000, 0x7FFF8001, 0xDEADBEEF, 0x00000080, 0xA55A5AA5]
ST_IMMS = [0, 1, -1, 2, -3, 2047, -2048, 7]


def gen_store(name):
    size = {"sb": 1, "sh": 2, "sw": 4}[name]
    t = Test(name, "rv32i", "RV32I ghi bo nho", "%s rs2, imm(rs1)" % name,
             "mem[rs1 + sext(imm)] = rs2[%d:0]; cac byte khac khong doi" % (8 * size - 1), zlib.crc32(name.encode()))
    t.decls.append("static volatile uint32_t st_buf[4] __attribute__((aligned(16)));")
    t.helpers.append("static void __attribute__((noinline)) st_fill(void)\n{\n    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;\n}\n"
                     "static void __attribute__((noinline)) st_dump(uint32_t *o)\n{\n    for (int i = 0; i < 4; i++) o[i] = st_buf[i];\n}\n")

    def run(desc, kind, stores, extra_check=None):
        """stores: list (off, val, imm); moi store -> dump 4 word."""
        lines, checks = [], []
        for off, v, imm in stores:
            base = t.out(4)
            lines.append("    st_fill();\n    __asm__ volatile(\"%s %%0,%d(%%1)\" :: \"r\"(0x%08Xu), \"r\"((uint32_t)(uintptr_t)st_buf + %d - (%d)) : \"memory\");\n    st_dump(&ct_out[%d]);"
                         % (name, imm, v, off, imm, base))
            mem = bytearray(b"\xA5" * 16)
            mem[off:off + size] = (v & ((1 << (8 * size)) - 1)).to_bytes(size, "little")
            for w in range(4):
                checks.append([base + w, int.from_bytes(mem[4 * w:4 * w + 4], "little"), ALL,
                               "off=%d val=%08x imm=%d word%d" % (off, v, imm, w)])
        t.case(kind, desc, "\n".join(lines), checks)

    offs = list(range(0, 16, size))
    run("ghi vao moi vi tri trong 16 byte (nen 0xA5), kiem tra ca 16 byte: dung byte, khong lan sang byte khac",
        "normal", [(o, ST_VALS[i % len(ST_VALS)], ST_IMMS[i % len(ST_IMMS)]) for i, o in enumerate(offs)])
    # store roi load ngay
    base = t.out(3)
    lines = ["    st_fill();",
             "    { uint32_t r; __asm__ volatile(\"%s %%1,0(%%2)\\n\\tlw %%0,0(%%2)\" : \"=&r\"(r) : \"r\"(0x8C7B6A59u), \"r\"((uint32_t)(uintptr_t)st_buf) : \"memory\"); ct_out[%d] = r; }" % (name, base),
             "    { uint32_t r; __asm__ volatile(\"%s %%1,4(%%2)\\n\\t%s %%1,5(%%2)\\n\\tlw %%0,4(%%2)\" : \"=&r\"(r) : \"r\"(0x00000011u), \"r\"((uint32_t)(uintptr_t)st_buf) : \"memory\"); ct_out[%d] = r; }"
             % (name, "sb", base + 1),
             "    { uint32_t r; __asm__ volatile(\"%s zero,8(%%1)\\n\\tlw %%0,8(%%1)\" : \"=&r\"(r) : \"r\"((uint32_t)(uintptr_t)st_buf) : \"memory\"); ct_out[%d] = r; }"
             % (name, base + 2)]
    m0 = bytearray(b"\xA5" * 4); m0[0:size] = (0x8C7B6A59 & ((1 << (8 * size)) - 1)).to_bytes(size, "little")
    m1 = bytearray(b"\xA5" * 4); m1[0:size] = (0x11).to_bytes(size, "little"); m1[1] = 0x11
    m2 = bytearray(b"\xA5" * 4); m2[0:size] = bytes(size)
    t.case("edge", "ghi roi doc ngay (lw sau store cung dia chi), 2 store lien tiep chong nhau, ghi x0",
           "\n".join(lines),
           [[base, int.from_bytes(m0, "little"), ALL, "store->lw"],
            [base + 1, int.from_bytes(m1, "little"), ALL, "%s+sb chong nhau ->lw" % name],
            [base + 2, int.from_bytes(m2, "little"), ALL, "ghi x0 ->lw"]])
    return t


# =============================================================================
# RV32F
# =============================================================================
FS = [0x00000000, 0x80000000, 0x00000001, 0x80000001, 0x007FFFFF, 0x00800000, 0x80800000, 0x3F800000,
      0xBF800000, 0x3FC00000, 0xC0490FDB, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x7FC00000,
      0xFFC12345, 0x7F800001, 0xFFA00001]
FS_NAMES = {0x00000000: "+0", 0x80000000: "-0", 0x00000001: "+minsub", 0x80000001: "-minsub",
            0x007FFFFF: "+maxsub", 0x00800000: "+minnorm", 0x80800000: "-minnorm", 0x3F800000: "1",
            0xBF800000: "-1", 0x3FC00000: "1.5", 0xC0490FDB: "-pi", 0x7F7FFFFF: "+max", 0xFF7FFFFF: "-max",
            0x7F800000: "+inf", 0xFF800000: "-inf", 0x7FC00000: "qNaN", 0xFFC12345: "-qNaN(payload)",
            0x7F800001: "sNaN", 0xFFA00001: "-sNaN"}
FMA_S = [0x00000000, 0x80000000, 0x00000001, 0x3F800000, 0xBF800000, 0x7F7FFFFF, 0x7F800000, 0xFF800000,
         0x7FC00000, 0x7F800001]


def fname(x):
    return FS_NAMES.get(x, "%08x" % x)


def frand(r, exps=None):
    """So FP ngau nhien: 20% mu dac biet (0 = subnormal, 1, 254, quanh 127), con lai mu bat ky 1..254."""
    s = r.getrandbits(1)
    u = r.random()
    if exps:
        e = r.choice(exps)
    elif u < 0.08:
        e = 0
    elif u < 0.12:
        e = 1
    elif u < 0.16:
        e = 254
    elif u < 0.3:
        e = 127 + r.randint(-3, 3)
    else:
        e = r.randint(1, 254)
    m = r.getrandbits(23)
    if r.random() < 0.15:
        m &= ~((1 << r.randint(8, 22)) - 1) & 0x7FFFFF     # it bit thap -> de ra ket qua dung / tie
    if e == 0 and m == 0:
        m = 1
    return (s << 31) | (e << 23) | m


def fpair_targets(r, insn, n):
    """Cap toan hang co chu dich: triet tieu (a ~ -b), tran so, ket qua rat nho, ngau nhien rong."""
    out = []
    for i in range(n):
        k = i % 4
        a = frand(r)
        if k == 0 and insn in ("fadd.s", "fsub.s"):               # triet tieu
            b = a ^ (0x80000000 if insn == "fadd.s" else 0)
            b = (b & ~0x7) | r.getrandbits(3)
        elif k == 1:                                               # gan tran so
            a = frand(r, [252, 253, 254])
            b = frand(r, [127, 128, 200, 252, 254]) if insn != "fdiv.s" else frand(r, [1, 60, 126])
        elif k == 2:                                               # ket qua nho / subnormal
            a = frand(r, [0, 1, 2, 20, 100])
            b = frand(r, [0, 1, 26, 60]) if insn != "fdiv.s" else frand(r, [140, 200, 254])
        else:
            b = frand(r)
        out.append((a, b))
    return out


def fp_asm(insn, srcs, dst, rm):
    """srcs: 'f'/'x' moi toan hang; dst 'f'/'x'. %0 = ket qua, %1 = fflags, %2.. = toan hang."""
    lines, ops = [], []
    for j, s in enumerate(srcs):
        if s == "f":
            lines.append("fmv.w.x ft%d,%%%d" % (j, 2 + j))
            ops.append("ft%d" % j)
        else:
            ops.append("%%%d" % (2 + j))
    lines.append("csrw fflags,zero")
    d = "ft3" if dst == "f" else "%0"
    lines.append("%s %s,%s%s" % (insn, d, ",".join(ops), ("," + rm) if rm else ""))
    if dst == "f":
        lines.append("fmv.x.w %0,ft3")
    lines.append("frflags %1")
    return "\\n\\t".join(lines)


def fp_case(t, kind, desc, insn, vecs, srcs, dst, rm=None, frm=None):
    """rm: ten rm tinh (None: khong co truong rm trong cu phap hoac dyn). frm: gia tri frm khi dyn."""
    mode = RM.index(rm) if rm else (frm if frm is not None else 0)
    pre = post = ""
    if frm is not None:
        pre = "        __asm__ volatile(\"fsrm %%0\" :: \"r\"(%d));\n" % frm
        post = "        __asm__ volatile(\"fsrm zero\");\n"

    def golden(v):
        r = F.execute(insn, list(v), mode)
        return (r.bits, r.flags)

    def label(v):
        txt = ",".join(("%08x" % x) if s == "x" else fname(x) for x, s in zip(v, srcs))
        return "%s %s" % (rm or ("dyn frm=%s" % RM[frm] if frm is not None else ""), txt)
    t.loop(kind, desc, fp_asm(insn, srcs, dst, rm), vecs, golden, label, nres=2,
           clob=("ft0", "ft1", "ft2", "ft3"), pre=pre, post=post)


FP_ROUNDED_2 = {"fadd.s": "fd = fs1 + fs2", "fsub.s": "fd = fs1 - fs2", "fmul.s": "fd = fs1 * fs2",
                "fdiv.s": "fd = fs1 / fs2"}
FP_FMA = {"fmadd.s": "fd = fs1*fs2 + fs3", "fmsub.s": "fd = fs1*fs2 - fs3",
          "fnmsub.s": "fd = -(fs1*fs2) + fs3", "fnmadd.s": "fd = -(fs1*fs2) - fs3"}


def gen_fp_rounded2(name):
    t = Test(name, "rv32f", "RV32F tinh toan co lam tron", "%s fd, fs1, fs2, rm" % name,
             FP_ROUNDED_2[name] + ", lam tron theo rm (tinh) hoac frm (dyn); fflags NV/DZ/OF/UF/NX", zlib.crc32(name.encode()))
    sp = [(a, b) for a in FS for b in FS]
    rnd = fpair_targets(t.rng, name, 96)
    for rm in RM:
        fp_case(t, "edge", "%s: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload)" % rm,
                name, sp, "ff", "f", rm)
    for rm in RM:
        fp_case(t, "normal", "%s: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien" % rm,
                name, rnd, "ff", "f", rm)
    for frm in range(5):
        fp_case(t, "normal", "rm = dyn, frm = %s: 24 cap ngau nhien" % RM[frm], name, rnd[:24], "ff", "f", None, frm)
    return t


def gen_fma(name):
    t = Test(name, "rv32f", "RV32F nhan-cong hop nhat (R4-type)", "%s fd, fs1, fs2, fs3, rm" % name,
             FP_FMA[name] + ", lam tron 1 lan; fflags (0*inf -> NV ke ca khi fs3 la qNaN)", zlib.crc32(name.encode()))
    sp = [(a, b, c) for a in FMA_S for b in FMA_S for c in FMA_S]
    fp_case(t, "edge", "rne: moi bo 3 trong 10 gia tri dac biet (1000 bo)", name, sp, "fff", "f", "rne")
    r = t.rng
    rnd = []
    for i in range(80):
        a, b = frand(r), frand(r)
        if i % 3 == 0:                                         # c ~ -(a*b): triet tieu
            p = F.fmul(a, b, F.RNE).bits
            c = (p ^ 0x80000000) if name in ("fmadd.s", "fnmadd.s") else p
            c = (c & ~0xF) | r.getrandbits(4)
        else:
            c = frand(r)
        rnd.append((a, b, c))
    for rm in RM:
        fp_case(t, "normal", "%s: 80 bo ngau nhien, 1/3 co fs3 gan -(fs1*fs2) (triet tieu)" % rm, name, rnd, "fff", "f", rm)
    for frm in range(5):
        fp_case(t, "normal", "rm = dyn, frm = %s: 20 bo" % RM[frm], name, rnd[:20], "fff", "f", None, frm)
    return t


def gen_fsqrt():
    t = Test("fsqrt.s", "rv32f", "RV32F can bac hai", "fsqrt.s fd, fs1, rm",
             "fd = sqrt(fs1); fs1 < 0 -> qNaN chuan + NV; sqrt(-0) = -0", 31)
    r = t.rng
    vecs = [(x,) for x in FS]
    vecs += [(0x40800000,), (0x40100000,), (0x3E800000,), (0x00000004,), (0x00400000,)]    # 4, 2.25, 0.25, sub
    vecs += [(frand(r) & 0x7FFFFFFF,) for _ in range(56)] + [(frand(r) | 0x80000000,) for _ in range(4)]
    for rm in RM:
        fp_case(t, "normal" if rm == "rne" else "edge", "%s: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am)" % rm,
                "fsqrt.s", vecs, "f", "f", rm)
    for frm in range(5):
        fp_case(t, "normal", "rm = dyn, frm = %s" % RM[frm], "fsqrt.s", vecs[19:43], "f", "f", None, frm)
    return t


def gen_fcvt_w(name):
    t = Test(name, "rv32f", "RV32F doi so thuc -> so nguyen", "%s rd, fs1, rm" % name,
             "rd = %s(round(fs1)); NaN/vuot -> %s + NV; khong dung -> NX" % (
                 "int32" if name == "fcvt.w.s" else "uint32",
                 "2^31-1 / -2^31" if name == "fcvt.w.s" else "2^32-1 / 0"), zlib.crc32(name.encode()))
    r = t.rng
    edge = [0x4F000000, 0x4EFFFFFF, 0xCF000000, 0xCF000001, 0x4F800000, 0x4F7FFFFF, 0x3F000000, 0xBF000000,
            0x3FC00000, 0xBFC00000, 0x40200000, 0xC0200000, 0x3EFFFFFF, 0xBF800000, 0x3F7FFFFF, 0xBF7FFFFF]
    vecs = [(x,) for x in FS + edge]
    vecs += [(frand(r, [126, 127, 128, 135, 150, 157, 158, 159]),) for _ in range(40)]
    for rm in RM:
        fp_case(t, "normal" if rm == "rne" else "edge",
                "%s: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31" % rm,
                name, vecs, "f", "x", rm)
    for frm in range(5):
        fp_case(t, "normal", "rm = dyn, frm = %s" % RM[frm], name, vecs[19:45], "f", "x", None, frm)
    return t


def gen_fcvt_s(name):
    t = Test(name, "rv32f", "RV32F doi so nguyen -> so thuc", "%s fd, rs1, rm" % name,
             "fd = float(%s rs1), lam tron khi |rs1| > 2^24; khong dung -> NX" %
             ("int32" if name == "fcvt.s.w" else "uint32"), zlib.crc32(name.encode()))
    r = t.rng
    vecs = [(x,) for x in (0, 1, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000, 0x80000001, 0x01000000, 0x01000001,
                           0x01000003, 0x00FFFFFF, 0xFF000001, 0x7FFFFFC0, 0x7FFFFFBF, 0xFFFFFF80, 16, 0xFFFFFFF0)]
    vecs += [(r.getrandbits(32) >> r.randint(0, 20),) for _ in range(48)]
    for rm in RM:
        fp_case(t, "normal" if rm == "rne" else "edge", "%s: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien" % rm,
                name, vecs, "x", "f", rm)
    for frm in range(5):
        fp_case(t, "normal", "rm = dyn, frm = %s" % RM[frm], name, vecs[:24], "x", "f", None, frm)
    return t


def gen_fp_norm(name, group, syntax, sem, srcs="ff", dst="f", extra=0):
    t = Test(name, "rv32f", group, syntax, sem, zlib.crc32(name.encode()))
    if len(srcs) == 2:
        sp = [(a, b) for a in FS for b in FS]
        fp_case(t, "edge", "moi cap trong 19 gia tri dac biet (+-0, subnormal, inf, qNaN, sNaN, payload)", name, sp, srcs, dst)
        rnd = [(frand(t.rng), frand(t.rng)) for _ in range(64)]
        rnd += [(a, a) for a, _ in rnd[:8]] + [(a, a ^ 0x80000000) for a, _ in rnd[8:16]]
        fp_case(t, "normal", "64 cap ngau nhien + 8 cap bang nhau + 8 cap trai dau", name, rnd, srcs, dst)
    else:
        vecs = [(x,) for x in FS] + [(frand(t.rng),) for _ in range(64)]
        fp_case(t, "normal", "19 gia tri dac biet + 64 ngau nhien (moi lop)", name, vecs, srcs, dst)
    return t


def gen_fmv(name):
    if name == "fmv.x.w":
        t = Test(name, "rv32f", "RV32F chuyen bit F -> X", "fmv.x.w rd, fs1", "rd = bit cua fs1 (giu nguyen ca NaN payload)", 41)
        vecs = [(x,) for x in FS] + [(frand(t.rng),) for _ in range(32)]
        arr = t.array([v[0] for v in vecs])
        base = t.out(2 * len(vecs))
        code = ("    {\n        const uint32_t *p = %s; uint32_t *o = &ct_out[%d];\n"
                "        for (int i = 0; i < %d; i++, p++, o += 2) {\n            uint32_t r0, r1;\n"
                "            __asm__ volatile(\"flw ft0,0(%%2)\\n\\tcsrw fflags,zero\\n\\tfmv.x.w %%0,ft0\\n\\tfrflags %%1\" : \"=&r\"(r0), \"=&r\"(r1) : \"r\"(p) : \"ft0\", \"memory\");\n"
                "            o[0] = r0; o[1] = r1;\n        }\n    }" % (arr, base, len(vecs)))
        checks = []
        for i, (x,) in enumerate(vecs):
            checks += [[base + 2 * i, x, ALL, fname(x) + " kq"], [base + 2 * i + 1, 0, ALL, fname(x) + " fflags"]]
        t.case("normal", "nap bang flw roi fmv.x.w: 19 dac biet (NaN giu payload, khong chuan hoa) + 32 ngau nhien; fflags = 0",
               code, checks)
        return t
    t = Test(name, "rv32f", "RV32F chuyen bit X -> F", "fmv.w.x fd, rs1", "fd = bit cua rs1 (giu nguyen ca NaN payload)", 42)
    vecs = FS + [frand(t.rng) for _ in range(32)]
    arr = t.array(vecs)
    base = t.out(2 * len(vecs))
    t.decls.append("static volatile uint32_t fb[1];")
    code = ("    {\n        const uint32_t *p = %s; uint32_t *o = &ct_out[%d];\n"
            "        for (int i = 0; i < %d; i++, p++, o += 2) {\n            uint32_t r1;\n"
            "            __asm__ volatile(\"csrw fflags,zero\\n\\tfmv.w.x ft0,%%1\\n\\tfsw ft0,0(%%2)\\n\\tfrflags %%0\" : \"=&r\"(r1) : \"r\"(*p), \"r\"(fb) : \"ft0\", \"memory\");\n"
            "            o[0] = fb[0]; o[1] = r1;\n        }\n    }" % (arr, base, len(vecs)))
    checks = []
    for i, x in enumerate(vecs):
        checks += [[base + 2 * i, x, ALL, fname(x) + " kq"], [base + 2 * i + 1, 0, ALL, fname(x) + " fflags"]]
    t.case("normal", "fmv.w.x roi fsw, doc lai bang lw: 19 dac biet + 32 ngau nhien; fflags = 0", code, checks)
    return t


FL_WORDS = [0x7FC00000, 0x7F800001, 0xFFC12345, 0x80000000, 0x00000001, 0x3F800000, 0xFF7FFFFF, 0x12345678]


def gen_flw():
    t = Test("flw", "rv32f", "RV32F nap so thuc", "flw fd, imm(rs1)", "fd = mem[rs1 + sext(imm)] (32 bit, giu NaN payload)", 51)
    t.decls.append("static const uint32_t fl_buf[%d] __attribute__((aligned(16))) = {%s};"
                   % (len(FL_WORDS), ", ".join("0x%08Xu" % w for w in FL_WORDS)))
    items = []
    for i, w in enumerate(FL_WORDS):
        imm = [0, 4, -4, 2047 - 3, -2048, 8, -8, 100][i]
        items.append(("flw ft0,%d(%%1)\\n\\tfmv.x.w %%0,ft0" % imm, ["(uint32_t)(uintptr_t)fl_buf + %d - (%d)" % (4 * i, imm)],
                      w, "word%d imm=%d" % (i, imm)))
    t.stmts("normal", "8 word (NaN, sNaN, payload, -0, subnormal, ...) voi imm 0, +-4, 2044, -2048, ...", items, clob=("ft0",))
    t.stmts("edge", "dung ngay sau flw (fadd.s phu thuoc): 1.0 + 1.0 = 2.0",
            [("flw ft0,20(%1)\\n\\tfadd.s ft1,ft0,ft0\\n\\tfmv.x.w %0,ft1", ["(uint32_t)(uintptr_t)fl_buf"], 0x40000000, "flw-use")],
            clob=("ft0", "ft1"))
    return t


def gen_fsw():
    t = Test("fsw", "rv32f", "RV32F ghi so thuc", "fsw fs2, imm(rs1)", "mem[rs1 + sext(imm)] = fs2 (32 bit, giu NaN payload)", 52)
    t.decls.append("static volatile uint32_t st_buf[4] __attribute__((aligned(16)));")
    lines, checks = [], []
    for i, w in enumerate(FL_WORDS[:6]):
        off = 4 * (i % 4)
        imm = [0, 4, -4, 2047 - 3, -2048, 12][i]
        base = t.out(4)
        lines.append("    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;\n"
                     "    __asm__ volatile(\"fmv.w.x ft0,%%0\\n\\tfsw ft0,%d(%%1)\" :: \"r\"(0x%08Xu), \"r\"((uint32_t)(uintptr_t)st_buf + %d - (%d)) : \"ft0\", \"memory\");\n"
                     "    for (int i = 0; i < 4; i++) ct_out[%d + i] = st_buf[i];" % (imm, w, off, imm, base))
        for k in range(4):
            checks.append([base + k, w if k == off // 4 else 0xA5A5A5A5, ALL, "%s off=%d imm=%d word%d" % (fname(w), off, imm, k)])
    t.case("normal", "6 gia tri (NaN payload, sNaN, -0, subnormal) vao 4 vi tri, nen 0xA5: chi word dich doi", "\n".join(lines), checks)
    base = t.out(1)
    t.case("edge", "fsw roi lw ngay (cung dia chi)",
           "    { uint32_t r; __asm__ volatile(\"fmv.w.x ft0,%%1\\n\\tfsw ft0,0(%%2)\\n\\tlw %%0,0(%%2)\" : \"=&r\"(r) : \"r\"(0x7F800001u), \"r\"((uint32_t)(uintptr_t)st_buf) : \"ft0\", \"memory\"); ct_out[%d] = r; }" % base,
           [[base, 0x7F800001, ALL, "fsw->lw sNaN"]])
    return t


def gen_csr():
    """CSR fflags (0x001), frm (0x002), fcsr (0x003): 6 lenh Zicsr + cong don co."""
    t = Test("fcsr", "rv32f", "RV32F thanh ghi trang thai (Zicsr tren fflags / frm / fcsr)",
             "csrrw/csrrs/csrrc/csrrwi/csrrsi/csrrci rd, fflags|frm|fcsr, rs1|uimm",
             "rd = CSR cu; CSR = rs1 / CSR|rs1 / CSR&~rs1 (rs1 = x0 hoac uimm = 0: khong ghi). fcsr = {frm, fflags}", 61)
    st = {"v": 0}
    CS = {"fflags": (0, 0x1F), "frm": (5, 0x7), "fcsr": (0, 0xFF)}

    def rd(c):
        sh, m = CS[c]
        return (st["v"] >> sh) & m

    def wr(c, x):
        sh, m = CS[c]
        st["v"] = (st["v"] & ~(m << sh)) | ((x & m) << sh)

    items = []
    first = [True]                            # gia tri fcsr luc reset khong kiem tra

    def op(kind, c, val=None, imm=None, rs1_zero=False):
        old = rd(c)
        src = imm if imm is not None else (0 if rs1_zero else val)
        do_write = not ((kind in ("csrrs", "csrrc", "csrrsi", "csrrci")) and (src == 0))
        if do_write:
            if kind.startswith("csrrw"):
                wr(c, src)
            elif kind.startswith("csrrs"):
                wr(c, old | src)
            else:
                wr(c, old & ~src)
        if imm is not None:
            asm = "%s %%0,%s,%d" % (kind, c, imm)
        elif rs1_zero:
            asm = "%s %%0,%s,zero" % (kind, c)
        else:
            asm = "li t0,0x%x\\n\\t%s %%0,%s,t0" % (val, kind, c)
        items.append((asm, [], None if first[0] else old, "%s %s %s -> cu" % (kind, c, "imm=%d" % imm if imm is not None else
                                                       ("x0" if rs1_zero else "0x%x" % val))))
        first[0] = False
        for cc in ("fcsr", "fflags", "frm"):
            items.append(("csrr %%0,%s" % cc, [], rd(cc), "  sau do doc %s" % cc))

    op("csrrw", "fcsr", 0)
    op("csrrw", "fcsr", 0xFFFFFFFF)          # bit > 7 bi bo
    op("csrrc", "fflags", 0x0A)
    op("csrrs", "fflags", 0, rs1_zero=True)   # chi doc
    op("csrrw", "frm", 0xFFFFFFFC)            # chi 3 bit thap: 4 (rmm)
    op("csrrs", "frm", 0x1)
    op("csrrc", "fcsr", 0xE0)
    op("csrrwi", "fflags", imm=21)
    op("csrrsi", "frm", imm=2)
    op("csrrci", "fflags", imm=0x11)
    op("csrrci", "fcsr", imm=0)                   # uimm = 0: khong ghi
    op("csrrsi", "fcsr", imm=0)
    op("csrrw", "fflags", 0x3F)               # bit 5 bi bo
    op("csrrc", "fcsr", 0xFF)
    t.stmts("normal", "chuoi 14 lenh CSR (ca 6 dang, 3 CSR, gia tri ngoai mask, rs1 = x0 / uimm = 0 khong ghi), "
            "sau moi lenh doc lai fcsr, fflags, frm", items)
    # cong don co: fflags la OR cua moi lenh
    acc = []
    st_flags = 0
    seq = [("fdiv.s", (0x3F800000, 0x00000000)), ("fadd.s", (0x3F800000, 0x33800001)),
           ("fsqrt.s", (0xBF800000,)), ("fmul.s", (0x7F7FFFFF, 0x7F7FFFFF)), ("fmul.s", (0x00800000, 0x3F000001))]
    lines = ["csrw fflags,zero"]
    for i, (insn, ops) in enumerate(seq):
        regs = []
        for j, x in enumerate(ops):
            lines.append("li t0,0x%x\\n\\tfmv.w.x ft%d,t0" % (x, j))
            regs.append("ft%d" % j)
        lines.append("%s ft3,%s" % (insn, ",".join(regs)))
        st_flags |= F.execute(insn, list(ops), F.RNE).flags
        acc.append(("\\n\\t".join(lines) + "\\n\\tfrflags %0", [], st_flags,
                    "sau %d lenh (%s)" % (i + 1, insn)))
        lines = []
    t.stmts("normal", "fflags cong don (OR) qua nhieu lenh: 1/0 (DZ), 1+2^-24 (NX), sqrt(-1) (NV), max*max (OF|NX), "
            "ket qua subnormal (UF|NX)", acc, clob=("t0", "ft0", "ft1", "ft3"))
    # frm anh huong lenh dyn, rm tinh thang frm
    one_third = (0x3F800000, 0x40400000)
    items = []
    for frm in range(5):
        r = F.execute("fdiv.s", list(one_third), frm)
        items.append(("li t0,%d\\n\\tfsrm t0\\n\\tli t0,0x3f800000\\n\\tfmv.w.x ft0,t0\\n\\tli t0,0x40400000\\n\\t"
                      "fmv.w.x ft1,t0\\n\\tfdiv.s ft2,ft0,ft1\\n\\tfmv.x.w %%0,ft2" % frm, [], r.bits, "1/3 dyn frm=%s" % RM[frm]))
    r_rne = F.execute("fdiv.s", list(one_third), F.RNE)
    items.append(("li t0,3\\n\\tfsrm t0\\n\\tli t0,0x3f800000\\n\\tfmv.w.x ft0,t0\\n\\tli t0,0x40400000\\n\\t"
                  "fmv.w.x ft1,t0\\n\\tfdiv.s ft2,ft0,ft1,rne\\n\\tfmv.x.w %0,ft2\\n\\tfsrm zero", [], r_rne.bits,
                  "1/3 rm=rne tinh, frm=rup: rm tinh thang"))
    t.stmts("edge", "frm quyet dinh lam tron khi rm = dyn; rm tinh khong bi frm anh huong (1/3)", items,
            clob=("t0", "t1", "ft0", "ft1", "ft2"))
    return t


# =============================================================================
TESTS_RV32I = (list(R_OPS) + list(I_OPS) + ["lui", "auipc"] + list(BR) + ["jal", "jalr"]
               + ["lb", "lh", "lw", "lbu", "lhu", "sb", "sh", "sw"])
TESTS_RV32F = (["flw", "fsw"] + list(FP_FMA) + list(FP_ROUNDED_2) + ["fsqrt.s", "fsgnj.s", "fsgnjn.s", "fsgnjx.s",
               "fmin.s", "fmax.s", "fcvt.w.s", "fcvt.wu.s", "fmv.x.w", "feq.s", "flt.s", "fle.s", "fclass.s",
               "fcvt.s.w", "fcvt.s.wu", "fmv.w.x", "fcsr"])


def build(name):
    if name in R_OPS:
        return gen_r(name)
    if name in I_OPS:
        return gen_i(name)
    if name in ("lui", "auipc"):
        return gen_lui_auipc(name)
    if name in BR:
        return gen_branch(name)
    if name == "jal":
        return gen_jal()
    if name == "jalr":
        return gen_jalr()
    if name in ("lb", "lh", "lw", "lbu", "lhu"):
        return gen_load(name)
    if name in ("sb", "sh", "sw"):
        return gen_store(name)
    if name in FP_ROUNDED_2:
        return gen_fp_rounded2(name)
    if name in FP_FMA:
        return gen_fma(name)
    if name == "fsqrt.s":
        return gen_fsqrt()
    if name in ("fcvt.w.s", "fcvt.wu.s"):
        return gen_fcvt_w(name)
    if name in ("fcvt.s.w", "fcvt.s.wu"):
        return gen_fcvt_s(name)
    if name in ("fmv.x.w", "fmv.w.x"):
        return gen_fmv(name)
    if name == "flw":
        return gen_flw()
    if name == "fsw":
        return gen_fsw()
    if name == "fcsr":
        return gen_csr()
    if name in ("fsgnj.s", "fsgnjn.s", "fsgnjx.s"):
        return gen_fp_norm(name, "RV32F chen dau", "%s fd, fs1, fs2" % name,
                           "fd = |fs1| voi dau lay tu fs2 (%s); khong doi NaN, khong dat co" %
                           {"fsgnj.s": "giu", "fsgnjn.s": "dao", "fsgnjx.s": "xor"}[name])
    if name in ("fmin.s", "fmax.s"):
        return gen_fp_norm(name, "RV32F min / max", "%s fd, fs1, fs2" % name,
                           "-0 < +0; 1 NaN -> so con lai; 2 NaN -> qNaN chuan; sNaN -> NV")
    if name in ("feq.s", "flt.s", "fle.s"):
        return gen_fp_norm(name, "RV32F so sanh", "%s rd, fs1, fs2" % name,
                           "rd = 0/1; NaN -> 0 va NV (%s)" % ("chi sNaN" if name == "feq.s" else "moi NaN"), dst="x")
    if name == "fclass.s":
        return gen_fp_norm(name, "RV32F phan loai", "fclass.s rd, fs1", "rd = 1 bit trong 10 lop (-inf .. qNaN)",
                           srcs="f", dst="x")
    raise KeyError(name)


def main():
    names = sys.argv[1:] or (TESTS_RV32I + TESTS_RV32F)
    os.makedirs(TESTS, exist_ok=True)
    tot_c = tot_k = 0
    for n in names:
        t = build(n)
        nc, nk = t.write()
        tot_c += nc
        tot_k += nk
        print("%-10s %-6s %3d case %6d diem kiem tra  ct_out %5d word" % (n, t.kind, nc, nk, t.nout))
    if not sys.argv[1:]:
        with open(os.path.join(TESTS, "test_list.txt"), "w", newline="\n") as f:
            f.write("\n".join(TESTS_RV32I + TESTS_RV32F) + "\n")
    print("TONG: %d test, %d case, %d diem kiem tra" % (len(names), tot_c, tot_k))


if __name__ == "__main__":
    main()
