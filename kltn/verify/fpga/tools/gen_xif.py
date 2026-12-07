#!/usr/bin/env python3
r"""gen_xif: chuong trinh scenario xif (giao dien CV-X-IF giua CPU RV32IF va core ma tran) cho FPGA.

Cac scenario khac kiem ket qua lenh ma tran; scenario nay nham vao chinh giao dien CV-X-IF
(kltn/rtl/core_if_xif/Core.v <-> matrix_xif_adapter.sv), moi chuong trinh don vao 1 duong cua bus:
  x01_issue_reject   issue: coprocessor tu choi ma 0x2B reserved (moi nhom lenh), lenh bi tu choi khong ghi
                     GPR / thanh ghi ma tran / bo nho / CSR, ke ca ngay sau 1 lenh co ket qua (mmovw.x.m)
  x02_register_fwd   register: rs1 / rs2 gui sang coprocessor qua moi duong forward (EX, MEM, WB, load-use,
                     jal / auipc / lui, FPU -> GPR, ket qua XIF truoc do), du 32 bit (msettile*, mdupw)
  x03_result_wb      result: mmovw.x.m ghi GPR, lenh scalar dung ngay (ALU, nhanh, dia chi, du lieu store,
                     jalr, fmv), rd = x0, rd = rs1, WAW; lenh ma tran khong ghi GPR khong dung toi rd
  x04_mem_if         memory: tile load / store qua cong bo nho cua CPU xen load / store scalar cung vung,
                     ghi tung byte (wstrb), cuoi DMEM, bit cao dia chi, lenh illegal khong gui request
  x05_back_to_back   lenh offload lien tiep (id 3 bit quay vong nhieu lan), vong lap quanh lenh ma tran
  x06_branch_flush   lenh 0x2B nam sau nhanh / jal / jalr da nhay khong duoc offload; nhanh khong nhay thi co
Golden: ISS cua gen_system.py (RV32IF + ctgen.MxState) + quy tac accept / reject chep tu
kltn/rtl/matrix_if/matrix_dispatch.sv (supported() duoi day): lenh bi tu choi = NOP, khong tinh MDONE_CNT.
Kiem tra (board + mo phong): GPR, FPR da ghi, DMEM (0x000-0x3FF + vung rieng), 8 thanh ghi ma tran, CSR tile,
MDONE_CNT (= so lenh duoc nhan). Chi mo phong (case XIF_BUS, tren board SKIP): so issue / accept / result /
result ghi GPR dem tren bus = golden, mem_req = mem_result, kltn/tb/xif/xif_checker.sv khong bao vi pham.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_system as S     # noqa: E402

G = S.G
M32 = S.M32
RN = S.RN
TR0, TR1, TR2, TR3, ACC0, ACC1, ACC2, ACC3 = range(8)
NOP = S.NOP


# =============================================================================
# 1. Coprocessor nhan / tu choi (chep tu kltn/rtl/matrix_if/matrix_dispatch.sv, matrix_supported)
# =============================================================================
def supported(w):
    if w & 0x7F != 0x2B:
        return False
    f4, uop, ctrl3, bit25 = w >> 28, (w >> 26) & 3, (w >> 23) & 7, (w >> 25) & 1
    xm, ss, f3, ds = (w >> 23) & 3, (w >> 18) & 3, (w >> 12) & 7, (w >> 10) & 3
    rd, md, ms1, ms2f = (w >> 7) & 31, (w >> 7) & 7, (w >> 15) & 7, (w >> 20) & 7
    if f3 == 0 and uop == 0:                                   # cau hinh: rd = 0
        if rd:
            return False
        if f4 == 0:
            return (w >> 15) & 0x7FF == 0                      # mrelease: [25:15] = 0
        if f4 in (1, 2, 3):
            return not bit25 or (w >> 20) & 31 == 0            # dang thanh ghi: [24:20] = 0
        return False
    if f3 == 0 and uop == 1:                                   # load / store tile
        if f4 in (0, 1):
            return ds in (0, 2)
        return f4 == 2 and ds == 2
    if f3 == 0 and uop == 2:                                   # nhan ma tran
        if f4 == 1:
            return ss == 0 and ds == 2 and ctrl3 <= 3
        return f4 == 0 and ss == 2 and ds == 2 and ctrl3 == 0
    if f3 == 0 and uop == 3:                                   # misc
        if f4 == 0:
            return ctrl3 == 0 and (w >> 15) & 0xFF == 0 and ds == 0
        if f4 == 1:
            return (w >> 18) & 0xFF == 0 and ds == 0
        if f4 == 2:
            return not bit25 and xm == 2
        if f4 == 3:
            return ds == 2 and (bit25 or (w >> 15) & 31 == 0)
        if f4 in (5, 6):
            return ss == 0 and ds == 0 and ms2f == 0 and md >> 2 == ms1 >> 2
        if f4 in (7, 8):
            return ss == 2 and ds == 2 and ms2f == 0 and md >> 2 == ms1 >> 2
        return False
    if f3 == 1 and uop == 1:                                   # element-wise int
        return ss == 2 and ds == 2 and f4 <= 10
    if f3 == 1 and uop == 2:                                   # element-wise FP32: chi .mm
        return ss == 2 and ds == 2 and ctrl3 == 7 and f4 <= 4
    return False


def writes_gpr(w):
    """issue_resp.writeback cua adapter (khi accept): mmovw.x.m voi rd != 0."""
    return (w >> 12) & 7 == 0 and (w >> 26) & 3 == 3 and w >> 28 == 2 and (w >> 7) & 31 != 0


class XifISS(S.ISS):
    """ISS he thong + CV-X-IF: lenh 0x2B bi coprocessor tu choi la NOP (khong ghi gi, khong tinh MDONE_CNT)."""

    def __init__(self, dmem):
        super().__init__(dmem)
        self.n_issue = self.n_accept = self.n_wb = 0

    def matrix(self, w):
        self.n_issue += 1
        if not supported(w):
            return
        self.n_accept += 1
        self.n_wb += writes_gpr(w)
        super().matrix(w)


# =============================================================================
# 2. Ma hoa lenh them (RV32I) + chuong trinh co nhan
# =============================================================================
r_t, i_t, s_t = S.r_t, S.i_t, S.s_t
e_addi, e_add, e_lw, e_sw, e_lui, e_flw, e_fsw, e_fop = S.e_addi, S.e_add, S.e_lw, S.e_sw, S.e_lui, S.e_flw, S.e_fsw, S.e_fop
def e_sub(rd, a, b): return r_t(0x20, b, a, 0, rd, 0x33)
def e_xor(rd, a, b): return r_t(0, b, a, 4, rd, 0x33)
def e_lb(rd, a, imm): return i_t(imm, a, 0, rd, 0x03)
def e_lh(rd, a, imm): return i_t(imm, a, 1, rd, 0x03)
def e_lbu(rd, a, imm): return i_t(imm, a, 4, rd, 0x03)
def e_lhu(rd, a, imm): return i_t(imm, a, 5, rd, 0x03)
def e_sb(src, a, imm): return s_t(imm, src, a, 0, 0x23)
def e_sh(src, a, imm): return s_t(imm, src, a, 1, 0x23)
def e_jalr(rd, a, imm): return i_t(imm, a, 0, rd, 0x67)
def e_auipc(rd, imm20): return S.u32(((imm20 & 0xFFFFF) << 12) | (rd << 7) | 0x17)


BR = {"beq": 0, "bne": 1, "blt": 4, "bge": 5, "bltu": 6, "bgeu": 7}
LSN = {0: "a", 1: "b", 2: "c"}
EWI = ["madd", "msub", "mmul", "mmulh", "mmax", "mumax", "mmin", "mumin", "msrl", "msll", "msra"]
EWF = ["mfadd", "mfsub", "mfmul", "mfmax", "mfmin"]
MMA = ["mmaccu.w.b", "mmaccus.w.b", "mmaccsu.w.b", "mmacc.w.b"]


class XProg(S.Prog):
    def __init__(self, name, title, focus, desc):
        super().__init__(name, title, "Verify/fpga/tools/gen_xif.py (golden ISS + matrix_dispatch accept/reject)", desc)
        self.focus = focus
        self.labels, self.fix = {}, []
        self.extra = []                         # vung DMEM kiem them: [(lo, so word, nhan)]

    # ---- nhan / nhanh ----
    def label(self, n):
        self.labels[n] = self.here()

    def br(self, op, a, b, lab, note=""):
        self.fix.append((self.here(), "b", BR[op], a, b, lab))
        self.put(0, "%-5s x%d, x%d, %s%s" % (op, a, b, lab, note))

    def jal(self, rd, lab, note=""):
        self.fix.append((self.here(), "j", rd, lab))
        self.put(0, "jal  x%d, %s%s" % (rd, lab, note))

    def la(self, rd, lab):
        """li rd, <dia chi nhan> (2 lenh lui + addi)."""
        self.fix.append((self.here(), "la", rd, lab))
        self.put(0, "lui  x%d, %%hi(%s)" % (rd, lab))
        self.put(0, "addi x%d, x%d, %%lo(%s)   # x%d = dia chi %s" % (rd, rd, lab, rd, lab))

    def resolve(self):
        for f in self.fix:
            i, kind = f[0], f[1]
            if kind == "b":
                self.words[i] = S.b_t((self.labels[f[5]] - i) * 4, f[4], f[3], f[2])
            elif kind == "j":
                self.words[i] = S.j_t((self.labels[f[3]] - i) * 4, f[2])
            else:
                v = 4 * self.labels[f[3]]
                self.words[i] = e_lui(f[2], ((v + 0x800) >> 12) & 0xFFFFF)
                self.words[i + 1] = e_addi(f[2], f[2], S.s12(v))
        for n, i in self.labels.items():
            self.asm[i] += "   <%s: 0x%x>" % (n, 4 * i)
        self.fix = []

    # ---- lenh ----
    def x(self, w, asm):
        self.put(w, asm)

    def nop(self, n=1):
        for _ in range(n):
            self.put(NOP, "nop")

    def tile(self, m, n, k):
        self.put(S.m_setm(m), "msettilemi %d" % m)
        self.put(S.m_setn(n), "msettileni %d" % n)
        self.put(S.m_setk(k), "msettileki %d" % k)

    def cfg_x(self, f4, rs1, note=""):
        self.put(S.enc_cfg(f4, 1, 0, rs1), "msettile%s x%d%s" % ({1: "k", 2: "m", 3: "n"}[f4], rs1, note))

    def ls(self, f4, st, ds, md, rs1, rs2, note=""):
        name = ("ms" if st else "ml") + LSN[f4] + "e" + ("8" if ds == 0 else "32")
        self.put(G.enc_ls(f4, st, rs2, rs1, ds, md), "%-6s %s, (x%d), x%d%s" % (name, RN[md], rs1, rs2, note))

    def mmovw_x_m(self, rd, ms2, rs1, note=""):
        self.put(G.enc_mmovw_x_m(rd, ms2, rs1), "mmovw.x.m x%d, %s, x%d%s" % (rd, RN[ms2], rs1, note))

    def mmovw_m_x(self, md, rs2, rs1, note=""):
        self.put(G.enc_mmovw_m_x(md, rs2, rs1), "mmovw.m.x %s, x%d, x%d%s" % (RN[md], rs2, rs1, note))

    def mdupw(self, md, rs2, note=""):
        self.put(G.enc_mdupw(md, rs2), "mdupw.m.x %s, x%d%s" % (RN[md], rs2, note))

    def mzero(self, md, note=""):
        self.put(S.m_zero(md), "mzero %s%s" % (RN[md], note))

    def mmov(self, md, ms1, note=""):
        self.put(G.enc_raw(1, 3, 0, 0, 0, ms1, 0, 0, md), "mmov.mm %s, %s%s" % (RN[md], RN[ms1], note))

    def ew(self, f4, md, ms2, ms1, row=7, fp=False, note=""):
        name = (EWF[f4] + ".s") if fp else (EWI[f4] + ".w")
        self.put(S.enc_ew(f4, 2 if fp else 1, row, ms2, ms1, md),
                 "%s.%s %s, %s, %s%s%s" % (name, "mm" if row == 7 else "mv.i", RN[md], RN[ms2], RN[ms1],
                                           "" if row == 7 else "[%d]" % row, note))

    def mmacc(self, md, ms2, ms1, var=3, note=""):
        self.put(G.enc_mma(1, var, ms2, 0, ms1, 2, md), "%s %s, %s, %s%s" % (MMA[var], RN[md], RN[ms2], RN[ms1], note))

    def mfmacc(self, md, ms2, ms1, note=""):
        self.put(S.m_mfmacc(md, ms2, ms1), "mfmacc.s %s, %s, %s%s" % (RN[md], RN[ms2], RN[ms1], note))

    def slide(self, f4, md, ms1, imm, note=""):
        nm = {5: "mrslidedown", 6: "mrslideup", 7: "mcslidedown.w", 8: "mcslideup.w"}[f4]
        sz = 0 if f4 in (5, 6) else 2
        self.put(G.enc_raw(f4, 3, imm, 0, sz, ms1, 0, sz, md), "%s %s, %s, %d%s" % (nm, RN[md], RN[ms1], imm, note))

    def rej(self, w, asm):
        assert w & 0x7F == 0x2B and not supported(w), "%08x (%s) khong phai ma bi tu choi" % (w, asm)
        self.put(w, "%-40s # reserved -> coprocessor tu choi" % asm)


def lcg_fill(p, lo, hi, seed, fn=None):
    r = seed
    for a in range(lo, hi, 4):
        r = S.lcg_next(r)
        p.dmem[a] = fn(r) if fn else r
    return r


def sent(r):
    """gia tri canh gac cua GPR xr (doi phai giu nguyen)."""
    return (0x5E000000 | (r << 16) | (r * 0x0101)) & M32


def load8(p, base_reg=1, stride_reg=2):
    """Nap 8 thanh ghi ma tran tu DMEM 0x000-0x1FF (64 byte / thanh ghi): tr0/tr2 = mlae32, tr1/tr3 = mlbe32,
    acc = mlce32. Can tile 4x4x4 va x<stride_reg> = 16."""
    for reg in range(8):
        p.x(e_addi(base_reg, 0, 64 * reg), "addi x%d, x0, 0x%03x" % (base_reg, 64 * reg))
        p.ls(2 if reg >= 4 else reg & 1, 0, 2, reg, base_reg, stride_reg)


# ---- cac ma 0x2B reserved, moi nhom lenh (rd / md tro vao GPR canh gac) ----
def mmovw_x_m_size(rd, ms2, rs1, size):
    return S.u32((2 << 28) | (3 << 26) | (size << 23) | (ms2 << 20) | (rs1 << 15) | (rd << 7) | 0x2B)


def reserved_set():
    """-> {nhom: [(word, mo ta)]}"""
    return {
        "cfg": [
            (G.enc_cfg_imm(0, 0) | (5 << 7), "mrelease voi rd = x5"),
            (G.enc_cfg_imm(2, 7) | (6 << 7), "msettilemi 7 voi rd = x6"),
            (G.enc_cfg_rs1(1, 9) | (3 << 20), "msettilek x9 voi [24:20] = 3"),
            (G.enc_cfg_imm(4, 5), "cau hinh func4 = 4"),
            (G.enc_cfg_imm(0, 1), "mrelease voi [25:15] != 0"),
        ],
        "ls": [
            (G.enc_ls(0, 0, 2, 1, 1, TR2), "mlae16 tr2 (d_size = 01)"),
            (G.enc_ls(2, 0, 2, 1, 0, ACC1), "mlce8 acc1 (d_size = 00)"),
            (G.enc_ls(2, 1, 2, 30, 0, ACC0), "msce8 acc0, (x30) (d_size = 00)"),
            (G.enc_ls(0, 1, 2, 30, 3, TR0), "msae tr0, (x30) (d_size = 11)"),
            (G.enc_ls(3, 0, 2, 1, 2, TR2), "load tile func4 = 3"),
            (G.enc_ls(3, 1, 2, 30, 2, TR2), "store tile func4 = 3"),
        ],
        "matmul": [
            (G.enc_mma(1, 0b100, TR1, 0, TR0, 2, ACC1), "mmacc int4 (size_sup = 100)"),
            (G.enc_mma(1, 0b011, TR1, 2, TR0, 2, ACC1), "mmacc.w.b voi s_size = 10"),
            (G.enc_mma(1, 0b011, TR1, 0, TR0, 0, ACC1), "mmacc.w.b voi d_size = 00"),
            (G.enc_mma(0, 0b001, TR1, 2, TR0, 2, ACC1), "mfmacc voi size_sup = 001"),
            (G.enc_mma(2, 0, TR1, 2, TR0, 2, ACC1), "nhan ma tran func4 = 2"),
        ],
        "misc": [
            (G.enc_raw(0, 3, 0, 0, 0, 1, 0, 0, ACC2), "mzero acc2 voi ms1 = 1"),
            (G.enc_raw(1, 3, 0, 0, 0, ACC1, 0, 1, TR3), "mmov.mm tr3, acc1 voi d_size = 01"),
            (mmovw_x_m_size(7, ACC0, 3, 1), "mmovw.x.m x7, acc0, x3 voi size = 01"),
            (G.enc_mdupw(TR3, 9) | (1 << 15), "mdupw.m.x tr3, x9 voi rs1 = x1"),
            (G.enc_raw(5, 3, 1, 0, 0, ACC1, 0, 0, TR3), "mrslidedown tr3, acc1 (khac bank)"),
            (G.enc_raw(7, 3, 1, 0, 2, TR1, 0, 2, ACC3), "mcslidedown.w acc3, tr1 (khac bank)"),
            (G.enc_raw(4, 3, 0, 0, 0, 0, 0, 0, ACC2), "misc func4 = 4"),
        ],
        "ew": [
            (G.enc_raw(0, 3, 0, ACC0, 2, ACC1, 1, 2, ACC2), "element-wise uop = 11"),
            (G.enc_raw(0, 0, 7, ACC0, 2, ACC1, 1, 2, ACC2), "element-wise uop = 00"),
            (G.enc_raw(0, 1, 7, ACC0, 0, ACC1, 1, 2, ACC2), "madd.w.mm voi s_size = 00"),
            (S.enc_ew(11, 1, 7, ACC0, ACC1, ACC2), "element-wise int func4 = 11"),
            (S.enc_ew(0, 2, 0, ACC0, ACC1, ACC2), "mfadd.s.mv.i (FP chi co .mm)"),
            (S.enc_ew(5, 2, 7, ACC0, ACC1, ACC2), "element-wise FP func4 = 5"),
        ],
        "func3": [
            (G.enc_raw(0, 1, 7, ACC0, 2, ACC1, 2, 1, 0), "func3 = 2 (rd = x8)"),
            (G.enc_raw(0, 0, 0, 0, 0, 0, 7, 1, 1), "func3 = 7 (rd = x9)"),
            (G.enc_raw(3, 2, 5, 3, 1, 2, 4, 1, 2), "func3 = 4 (rd = x10)"),
        ],
    }


# =============================================================================
# 3. Cac chuong trinh
# =============================================================================
def p_x01():
    p = XProg("x01_issue_reject", "Issue: coprocessor tu choi ma 0x2B reserved, lenh bi tu choi khong ghi gi",
              "issue / accept", "32 ma reserved (cau hinh, load/store, nhan, misc, element-wise, func3) xen lenh hop le; "
              "tu choi ngay sau mmovw.x.m (khong ghi rd bang ket qua cu), 12 lenh tu choi lien tiep (id quay vong), "
              "tu choi xen load/store scalar va giua 2 lenh ma tran phu thuoc; msettilemi 7 bi tu choi khong doi M")
    lcg_fill(p, 0x000, 0x200, 0x5EED0101)
    for a in range(0x300, 0x400, 4):
        p.dmem[a] = 0xA5A5A5A5                 # vung cac store bi tu choi tro toi (x30)
    p.x(e_addi(2, 0, 16), "addi x2, x0, 16          # stride")
    p.tile(4, 4, 4)
    load8(p)
    p.x(e_addi(3, 0, 5), "addi x3, x0, 5           # chi so phan tu")
    p.x(e_addi(4, 0, 10), "addi x4, x0, 10")
    p.x(e_addi(30, 0, 0x300), "addi x30, x0, 0x300      # dia chi cua store bi tu choi")
    for r in range(5, 30):
        p.li(r, sent(r))
    R = reserved_set()
    # 1. moi nhom: ma reserved + lenh hop le xen giua
    for w, a in R["cfg"]:
        p.rej(w, a)
    p.x(S.m_setn(4), "msettileni 4             # hop le ngay sau lenh bi tu choi")
    for w, a in R["ls"]:
        p.rej(w, a)
    p.ew(0, ACC3, ACC0, ACC1, note="   # hop le")
    for w, a in R["matmul"]:
        p.rej(w, a)
    p.mmacc(ACC1, TR1, TR0, note="   # hop le: M = 4 (msettilemi 7 bi tu choi)")
    for w, a in R["misc"]:
        p.rej(w, a)
    p.slide(5, TR3, TR2, 1, note="   # hop le (cung bank)")
    for w, a in R["ew"] + R["func3"]:
        p.rej(w, a)
    # 2. tu choi ngay sau 1 lenh co ket qua: rd cua lenh bi tu choi giu gia tri cu
    p.mmovw_x_m(10, ACC0, 3, "   # x10 = acc0[5]")
    p.rej(mmovw_x_m_size(12, ACC0, 3, 1), "mmovw.x.m x12, acc0, x3 (size = 01)")
    p.rej(G.enc_raw(0, 0, 0, 0, 0, 0, 7, 1, 5), "func3 = 7 (rd = x13)")
    p.x(e_add(14, 12, 13), "add  x14, x12, x13       # x12, x13 khong doi")
    # 3. tu choi roi nhan ngay
    p.rej(G.enc_cfg_imm(1, 3) | (15 << 7), "msettileki 3 voi rd = x15")
    p.mmovw_x_m(15, ACC1, 4, "   # x15 = acc1[10]")
    p.x(e_add(16, 15, 15), "add  x16, x15, x15")
    # 4. 12 lenh tu choi lien tiep (id 3 bit quay vong) roi lenh nhan
    allr = [x for g in R.values() for x in g]
    for k in range(12):
        w, a = allr[(5 * k + 3) % len(allr)]
        p.rej(w, a + " [chuoi %d]" % k)
    p.mmovw_x_m(17, ACC2, 4, "   # sau chuoi tu choi")
    # 5. tu choi xen load / store scalar
    p.x(e_sw(17, 0, 0x200), "sw   x17, 0x200(x0)")
    p.rej(R["ls"][2][0], R["ls"][2][1])
    p.x(e_lw(18, 0, 0x200), "lw   x18, 0x200(x0)      # ngay sau lenh bi tu choi")
    p.rej(R["misc"][2][0], R["misc"][2][1])
    p.x(e_add(19, 18, 0), "add  x19, x18, x0")
    # 6. tu choi giua 2 lenh ma tran phu thuoc
    p.ew(0, ACC2, ACC0, ACC0)
    p.rej(R["ew"][0][0], R["ew"][0][1])
    p.ew(0, ACC2, ACC2, ACC0, note="   # dung acc2 vua tinh")
    # 7. msettilemi 7 bi tu choi ngay truoc mmacc: M van = 4 -> mmacc tinh du 4x4
    p.rej(R["cfg"][1][0], R["cfg"][1][1])
    p.mmacc(ACC1, TR3, TR2)
    p.x(e_addi(20, 0, 0x240), "addi x20, x0, 0x240")
    p.ls(2, 1, 2, ACC1, 20, 2)
    return p


def p_x02():
    p = XProg("x02_register_fwd", "Register: rs1 / rs2 gui sang coprocessor qua moi duong forward, du 32 bit",
              "register (rs1 / rs2)", "base / stride / chi so / gia tri tu lenh ngay truoc (EX), cach 2 (MEM), cach 3 "
              "(WB), load-use, jal / auipc / lui, fcvt / fmv (FPU -> GPR), ket qua mmovw.x.m truoc do; msettilek 0x00010004 "
              "-> mmacc illegal (can du 32 bit), MTILEN / MTILEM cuoi = 0xFFFFFFFC / 0x80000003")
    lcg_fill(p, 0x000, 0x100, 0x5EED0202)
    for i, v in enumerate([3, 0x00010004, 0xDEADBEEF, 0x0BADF00D, 0x40200000, 0xC0E00000]):
        p.dmem[0x100 + 4 * i] = v
    p.tile(4, 4, 4)
    p.x(e_addi(10, 0, 0x000), "addi x10, x0, 0x000")
    p.x(e_addi(11, 0, 16), "addi x11, x0, 16")
    p.ls(0, 0, 2, TR0, 10, 11, "   # stride cach 1 (EX), base cach 2 (MEM)")
    p.x(e_addi(12, 0, 0x040), "addi x12, x0, 0x040")
    p.nop(2)
    p.ls(1, 0, 2, TR1, 12, 11, "   # base cach 3 (WB)")
    p.x(e_addi(13, 0, 0x080), "addi x13, x0, 0x080")
    p.ls(2, 0, 2, ACC0, 13, 11)
    p.x(e_addi(13, 0, 0x0C0), "addi x13, x0, 0x0C0")
    p.ls(2, 0, 2, ACC3, 13, 11, "   # cung rd, cach 1")
    # load-use vao rs1
    p.x(e_lw(14, 0, 0x100), "lw   x14, 0x100(x0)      # 3")
    p.cfg_x(2, 14, "   # load-use: M = 3")
    p.ew(0, ACC2, ACC0, ACC0, note="   # tile 3x4")
    p.x(S.m_setm(4), "msettilemi 4")
    p.x(e_lw(15, 0, 0x104), "lw   x15, 0x104(x0)      # 0x00010004")
    p.cfg_x(1, 15, "   # K = 65540")
    p.mmacc(ACC3, TR1, TR0, note="   # K > 16 -> illegal, acc3 giu nguyen (rs1 cat 16 bit thi K = 4 va acc3 doi)")
    p.x(S.m_setk(4), "msettileki 4")
    # mmovw.m.x: rs1 cach 1, rs2 load cach 2; roi rs2 load-use
    p.x(e_lw(16, 0, 0x108), "lw   x16, 0x108(x0)")
    p.x(e_addi(17, 0, 6), "addi x17, x0, 6")
    p.mmovw_m_x(TR2, 16, 17, "   # tr2[6]")
    p.x(e_addi(17, 0, 9), "addi x17, x0, 9")
    p.x(e_lw(16, 0, 0x10C), "lw   x16, 0x10C(x0)")
    p.mmovw_m_x(TR2, 16, 17, "   # load-use rs2: tr2[9]")
    # jal: link vao rs2, lenh ma tran bi nhay qua
    p.jal(18, "L_jal")
    p.mzero(TR3, "   # bi nhay qua")
    p.label("L_jal")
    p.mdupw(TR3, 18, "   # tr3 = dia chi tra ve cua jal")
    p.x(e_auipc(19, 0x12345), "auipc x19, 0x12345")
    p.mdupw(ACC1, 19, "   # acc1 = pc + 0x12345000")
    p.x(e_lui(20, 0xABCDE), "lui  x20, 0xABCDE")
    p.x(e_addi(20, 20, 0x123), "addi x20, x20, 0x123")
    p.mmovw_m_x(ACC1, 20, 0, "   # chi so x0 = 0")
    p.mmovw_m_x(ACC1, 0, 17, "   # gia tri x0: acc1[9] = 0")
    # ket qua XIF -> rs cua lenh XIF sau
    p.li(21, 0x200)
    p.mmovw_m_x(TR2, 21, 0, "   # tr2[0] = 0x200")
    p.x(e_addi(22, 0, 1), "addi x22, x0, 1")
    p.x(e_addi(23, 0, 32), "addi x23, x0, 32")
    p.mmovw_m_x(TR2, 23, 22, "   # tr2[1] = 32")
    p.mmovw_x_m(24, TR2, 0, "   # x24 = 0x200")
    p.mmovw_x_m(25, TR2, 22, "   # x25 = 32")
    p.ls(2, 1, 2, ACC0, 24, 25, "   # base / stride = ket qua 2 lenh XIF ngay truoc")
    # FPU -> GPR -> XIF
    p.x(e_flw(1, 0, 0x110), "flw  f1, 0x110(x0)       # 2.5")
    p.x(e_fop(0x60, 26, 1, 0, 1), "fcvt.w.s x26, f1, rtz   # 2")
    p.x(e_addi(27, 26, 10), "addi x27, x26, 10        # 12")
    p.mmovw_m_x(TR2, 26, 27, "   # tr2[12] = 2")
    p.x(e_flw(2, 0, 0x114), "flw  f2, 0x114(x0)       # -7.0")
    p.x(e_fop(0x70, 28, 2, 0, 0), "fmv.x.w x28, f2")
    p.mmovw_m_x(TR2, 28, 26, "   # tr2[2] = 0xC0E00000")
    p.x(e_fop(0x60, 29, 2, 0, 1), "fcvt.w.s x29, f2, rtz   # -7")
    p.mmovw_m_x(ACC2, 29, 27, "   # rs2 ngay sau fcvt.w.s: acc2[12] = -7")
    # cuoi: CSR tile du 32 bit
    p.li(30, 0xFFFFFFFC)
    p.cfg_x(3, 30, "   # MTILEN = 0xFFFFFFFC")
    p.li(31, 0x80000003)
    p.cfg_x(2, 31, "   # MTILEM = 0x80000003")
    return p


def p_x03():
    p = XProg("x03_result_wb", "Result: mmovw.x.m ghi GPR, lenh scalar dung ngay; lenh ma tran khac khong dung rd",
              "result (writeback)", "ket qua dung cach 1 / 2 / 3 lenh, lam dieu kien nhanh, dia chi load, du lieu "
              "sw / sh / sb, dich jalr, fmv.w.x; WAW, rd = x0, rd = rs1, chuoi XIF -> XIF; cac lenh ma tran co truong "
              "[11:7] trung GPR canh gac (mlae32 -> x16, msce32 -> x20, mzero acc1 -> x5, ...) khong ghi GPR")
    lcg_fill(p, 0x000, 0x200, 0x5EED0303)
    acc0 = {0: 0x1234ABCD, 1: 0x00000777, 2: 0x1234ABCD, 3: 0x140, 4: 0x89ABCDEF, 5: 0x7FFFFFFF, 6: 0x40490FDB,
            7: 0xCAFEF00D, 8: 0x0BADBEEF, 9: 0x00000005}
    for e, v in acc0.items():
        p.dmem[0x080 + 4 * e] = v
    lcg_fill(p, 0x200, 0x300, 0x5EED0333)
    p.x(e_addi(2, 0, 16), "addi x2, x0, 16")
    p.tile(4, 4, 4)
    p.x(e_addi(1, 0, 0x080), "addi x1, x0, 0x080")
    p.ls(2, 0, 2, ACC0, 1, 2)
    p.x(e_addi(1, 0, 0x000), "addi x1, x0, 0x000")
    p.ls(0, 0, 2, TR0, 1, 2)
    p.x(e_addi(1, 0, 0x040), "addi x1, x0, 0x040")
    p.ls(1, 0, 2, TR1, 1, 2)
    # a, b: khoang cach 1 / 2 / 3
    p.x(e_addi(1, 0, 0), "addi x1, x0, 0")
    p.mmovw_x_m(5, ACC0, 1)
    p.x(e_add(6, 5, 5), "add  x6, x5, x5          # cach 1")
    p.x(e_addi(1, 0, 1), "addi x1, x0, 1")
    p.mmovw_x_m(7, ACC0, 1)
    p.nop()
    p.x(e_sub(8, 7, 5), "sub  x8, x7, x5          # cach 2")
    p.x(e_addi(1, 0, 4), "addi x1, x0, 4")
    p.mmovw_x_m(9, ACC0, 1)
    p.nop(2)
    p.x(e_xor(10, 9, 7), "xor  x10, x9, x7         # cach 3")
    # c: dieu kien nhanh
    p.x(e_addi(1, 0, 2), "addi x1, x0, 2")
    p.mmovw_x_m(11, ACC0, 1, "   # = acc0[0]")
    p.br("beq", 11, 5, "L_c1", "   # nhay (dung ngay ket qua)")
    p.ls(2, 1, 2, ACC0, 0, 2, "   # bi nhay qua")
    p.x(e_addi(12, 0, 1), "addi x12, x0, 1          # bi nhay qua")
    p.label("L_c1")
    p.x(e_addi(12, 0, 2), "addi x12, x0, 2")
    p.mmovw_x_m(11, ACC0, 1)
    p.br("bne", 11, 5, "L_c2", "   # khong nhay")
    p.x(e_addi(12, 12, 5), "addi x12, x12, 5")
    p.label("L_c2")
    # d: du lieu store
    p.x(e_addi(1, 0, 4), "addi x1, x0, 4")
    p.mmovw_x_m(13, ACC0, 1)
    p.x(e_sw(13, 0, 0x200), "sw   x13, 0x200(x0)      # du lieu = ket qua ngay truoc")
    p.x(e_sh(13, 0, 0x206), "sh   x13, 0x206(x0)")
    p.x(e_sb(13, 0, 0x20B), "sb   x13, 0x20B(x0)")
    # e: dia chi load
    p.x(e_addi(1, 0, 3), "addi x1, x0, 3")
    p.mmovw_x_m(14, ACC0, 1, "   # = 0x140")
    p.x(e_lw(15, 14, 0), "lw   x15, 0(x14)         # dia chi = ket qua ngay truoc")
    p.x(e_lw(16, 14, 4), "lw   x16, 4(x14)")
    # f: GPR -> FPR
    p.x(e_addi(1, 0, 6), "addi x1, x0, 6")
    p.mmovw_x_m(17, ACC0, 1, "   # 0x40490FDB (pi)")
    p.x(e_fop(0x78, 3, 17, 0, 0), "fmv.w.x f3, x17")
    p.x(e_fsw(3, 0, 0x210), "fsw  f3, 0x210(x0)")
    p.x(e_fop(0x00, 4, 3, 3, 0), "fadd.s f4, f3, f3")
    p.x(e_fsw(4, 0, 0x214), "fsw  f4, 0x214(x0)")
    # g: WAW
    p.x(e_addi(20, 0, 7), "addi x20, x0, 7")
    p.x(e_addi(21, 0, 8), "addi x21, x0, 8")
    p.mmovw_x_m(18, ACC0, 20)
    p.mmovw_x_m(18, ACC0, 21, "   # ghi de x18 ngay")
    p.x(e_add(19, 18, 0), "add  x19, x18, x0        # = acc0[8]")
    # h: rd = x0
    p.mmovw_x_m(0, ACC0, 20, "   # rd = x0: writeback = 0")
    p.x(e_add(23, 0, 21), "add  x23, x0, x21        # x0 van = 0")
    p.x(e_sw(0, 0, 0x218), "sw   x0, 0x218(x0)")
    # i: rd = rs1
    p.x(e_addi(24, 0, 9), "addi x24, x0, 9")
    p.mmovw_x_m(24, ACC0, 24, "   # rd = rs1")
    p.x(e_addi(25, 24, 1), "addi x25, x24, 1")
    # j: XIF -> XIF -> XIF
    p.mmovw_x_m(26, ACC0, 20)
    p.mmovw_m_x(TR1, 26, 21, "   # rs2 = ket qua ngay truoc")
    p.mmovw_x_m(27, TR1, 21)
    p.x(e_add(28, 27, 26), "add  x28, x27, x26")
    # k: dich jalr tu ket qua XIF
    p.la(29, "L_k")
    p.mmovw_m_x(TR2, 29, 0, "   # tr2[0] = dia chi L_k")
    p.mmovw_x_m(30, TR2, 0)
    p.x(e_jalr(31, 30, 0), "jalr x31, 0(x30)         # dich = ket qua ngay truoc")
    p.ls(2, 1, 2, ACC0, 0, 2, "   # bi nhay qua")
    p.x(e_addi(28, 0, 0), "addi x28, x0, 0          # bi nhay qua")
    p.mzero(ACC0, "   # bi nhay qua")
    p.label("L_k")
    p.x(e_add(4, 31, 0), "add  x4, x31, x0         # x31 = dia chi tra ve")
    # l: lenh ma tran khong ghi GPR, truong [11:7] trung GPR canh gac
    for r in (3, 5, 16, 20, 21, 22):
        p.li(r, sent(r))
    p.x(e_addi(1, 0, 0x300), "addi x1, x0, 0x300")
    p.ls(0, 0, 2, TR0, 0, 2, "   # [11:7] = 16 -> x16 giu nguyen")
    p.ls(2, 1, 2, ACC0, 1, 2, "   # [11:7] = 20 -> x20")
    p.mzero(ACC1, "   # [11:7] = 5 -> x5")
    p.ew(0, ACC1, ACC0, ACC0, note="   # [11:7] = 21 -> x21")
    p.mmov(TR3, ACC1, "   # [11:7] = 3 -> x3")
    p.mmacc(ACC2, TR1, TR0, note="   # [11:7] = 22 -> x22")
    p.x(e_add(6, 16, 20), "add  x6, x16, x20        # dung ngay GPR canh gac")
    return p


def p_x04():
    p = XProg("x04_mem_if", "Memory: tile load / store qua cong bo nho cua CPU xen load / store scalar",
              "memory request / result", "sw ngay truoc mlae32 cung vung, sb / sh roi mlae8; msce32 roi lw / lb / lbu / "
              "lh / lhu ngay sau; msae8 / msbe8 K = 6 / 7 (wstrb tung byte, byte ben canh giu nguyen); thu tu ghi sw <-> "
              "msce32 cung word; load / store ma tran lien tiep; fsw -> mlbe32, msce32 -> flw; cuoi DMEM 0xFFC0-0xFFFF, "
              "dia chi co bit cao (0x1234FF80); tile illegal khong gui request")
    lcg_fill(p, 0x000, 0x0C0, 0x5EED0404)
    lcg_fill(p, 0x0C0, 0x100, 0x5EED0444, S.fp_from_rand)
    for a in range(0x100, 0x200, 4):
        p.dmem[a] = 0xA5A5A5A5
    lcg_fill(p, 0x200, 0x300, 0x5EED0455)
    lcg_fill(p, 0xFF00, 0x10000, 0x5EED04FF)
    p.extra.append((0xFF00, 64, "DMEM 0xFF00-0xFFFF (cuoi DMEM)"))
    p.x(e_addi(2, 0, 16), "addi x2, x0, 16")
    p.tile(4, 4, 4)
    # A: store scalar ngay truoc load ma tran cung vung
    p.li(10, 0x55AA1234)
    p.x(e_sw(10, 0, 0x004), "sw   x10, 0x004(x0)")
    p.ls(0, 0, 2, TR0, 0, 2, "   # ngay sau sw cung hang")
    p.li(11, 0x0F1E2D3C)
    p.x(e_sw(11, 0, 0x074), "sw   x11, 0x074(x0)")
    p.x(e_addi(12, 0, 0x040), "addi x12, x0, 0x040")
    p.ls(1, 0, 2, TR1, 12, 2, "   # hang 3 chua word 0x074 vua sw (cach 2)")
    # B: sb / sh roi mlae8 (K = 16)
    p.li(13, 0xC3B2A190)
    p.x(e_sb(13, 0, 0x201), "sb   x13, 0x201(x0)")
    p.x(e_sh(13, 0, 0x206), "sh   x13, 0x206(x0)")
    p.x(e_sb(13, 0, 0x20B), "sb   x13, 0x20B(x0)")
    p.x(e_addi(14, 0, 0x200), "addi x14, x0, 0x200")
    p.x(S.m_setk(16), "msettileki 16")
    p.ls(0, 0, 0, TR2, 14, 2, "   # doc lai cac byte vua ghi")
    p.x(S.m_setk(4), "msettileki 4")
    # C: msce32 roi load scalar ngay sau
    p.ls(2, 0, 2, ACC0, 0, 2)
    p.x(e_addi(15, 0, 0x300), "addi x15, x0, 0x300")
    p.ls(2, 1, 2, ACC0, 15, 2)
    p.x(e_lw(16, 0, 0x300), "lw   x16, 0x300(x0)      # ngay sau msce32")
    p.x(e_lb(17, 0, 0x305), "lb   x17, 0x305(x0)")
    p.x(e_lbu(18, 0, 0x307), "lbu  x18, 0x307(x0)")
    p.x(e_lh(19, 0, 0x30A), "lh   x19, 0x30A(x0)")
    p.x(e_lhu(20, 0, 0x30E), "lhu  x20, 0x30E(x0)")
    p.x(e_lw(21, 0, 0x33C), "lw   x21, 0x33C(x0)      # word cuoi cua hang cuoi")
    # D: store 8 bit, so byte khong chia het cho 4 -> wstrb tung phan
    p.x(S.m_setk(6), "msettileki 6")
    p.x(e_addi(22, 0, 0x100), "addi x22, x0, 0x100")
    p.ls(0, 1, 0, TR2, 22, 2, "   # 4 hang x 6 byte, byte 6..15 giu 0xA5")
    p.tile(4, 3, 7)
    p.x(e_addi(24, 0, 0x140), "addi x24, x0, 0x140")
    p.ls(1, 1, 0, TR1, 24, 2, "   # 3 hang x 7 byte")
    p.x(e_lb(25, 0, 0x146), "lb   x25, 0x146(x0)      # byte 6 hang 0 (vua ghi)")
    p.x(e_lbu(26, 0, 0x147), "lbu  x26, 0x147(x0)      # byte 7 (giu 0xA5)")
    p.tile(4, 4, 4)
    # E: thu tu ghi scalar / ma tran cung word
    p.x(e_sw(10, 0, 0x3C4), "sw   x10, 0x3C4(x0)")
    p.x(e_addi(27, 0, 0x3C0), "addi x27, x0, 0x3C0")
    p.ls(2, 1, 2, ACC0, 27, 2, "   # ghi de word 0x3C4 vua sw")
    p.x(e_addi(28, 0, 0x380), "addi x28, x0, 0x380")
    p.ls(2, 1, 2, ACC0, 28, 2)
    p.x(e_sw(11, 0, 0x384), "sw   x11, 0x384(x0)      # ngay sau msce32: ghi de word cua ma tran")
    # F: load scalar ngay truoc load ma tran
    p.x(e_lw(29, 0, 0x010), "lw   x29, 0x010(x0)")
    p.ls(2, 0, 2, ACC1, 0, 2, "   # lw dang o tang MEM")
    # G: cuoi DMEM, bit cao cua dia chi
    p.li(30, 0xFFC0)
    p.ls(2, 0, 2, ACC2, 30, 2)
    p.ew(0, ACC3, ACC2, ACC1)
    p.ls(2, 1, 2, ACC3, 30, 2, "   # hang cuoi 0xFFF0-0xFFFF")
    p.li(31, 0x1234FF80)
    p.ls(1, 0, 2, TR3, 31, 2, "   # dia chi 0x1234FF80 -> DMEM 0xFF80 (bit cao bi bo)")
    # H: load / store ma tran lien tiep, store -> load cung vung
    p.x(e_addi(12, 0, 0x240), "addi x12, x0, 0x240")
    p.ls(0, 1, 2, TR0, 12, 2)
    p.ls(1, 1, 2, TR1, 15, 2, "   # 0x300: ghi de vung C")
    p.ls(2, 0, 2, ACC1, 12, 2, "   # doc lai vung vua msae32")
    p.ls(2, 1, 2, ACC1, 14, 2)
    p.ls(0, 0, 2, TR0, 15, 2, "   # doc lai vung vua msbe32")
    # I: FPU <-> ma tran qua bo nho
    p.x(e_flw(1, 0, 0x0C0), "flw  f1, 0x0C0(x0)")
    p.x(e_fop(0x00, 2, 1, 1, 0), "fadd.s f2, f1, f1")
    p.x(e_fsw(2, 0, 0x2C4), "fsw  f2, 0x2C4(x0)")
    p.x(e_addi(13, 0, 0x2C0), "addi x13, x0, 0x2C0")
    p.ls(1, 0, 2, TR3, 13, 2, "   # ngay sau fsw")
    p.ls(2, 1, 2, ACC1, 13, 2)
    p.x(e_flw(3, 0, 0x2C8), "flw  f3, 0x2C8(x0)       # ngay sau msce32")
    # J: tile illegal -> khong co request
    p.x(S.m_setm(5), "msettilemi 5")
    p.x(e_addi(9, 0, 0x340), "addi x9, x0, 0x340")
    p.ls(2, 1, 2, ACC0, 9, 2, "   # illegal: khong ghi")
    p.ls(0, 0, 2, TR2, 9, 2, "   # illegal: tr2 giu nguyen")
    p.x(S.m_setm(4), "msettilemi 4")
    p.x(e_lw(8, 0, 0x340), "lw   x8, 0x340(x0)")
    return p


def p_x05():
    p = XProg("x05_back_to_back", "Lenh offload lien tiep (id quay vong) va vong lap quanh lenh ma tran",
              "issue / result lien tiep", "61 lenh 0x2B lien tiep khong xen lenh scalar (int8 + FP32, misc, slide, "
              "3 lenh tu choi, 4 mmovw.x.m lien tiep); 3 vong lap: lenh ma tran ngay truoc bne, dich cua nhanh la lenh "
              "ma tran, ket qua mmovw.x.m quyet dinh nhanh")
    lcg_fill(p, 0x000, 0x0C0, 0x5EED0505)
    lcg_fill(p, 0x0C0, 0x140, 0x5EED0555, S.fp_from_rand)
    p.x(e_addi(1, 0, 0x000), "addi x1, x0, 0x000")
    p.x(e_addi(2, 0, 16), "addi x2, x0, 16")
    p.x(e_addi(3, 0, 0x040), "addi x3, x0, 0x040")
    p.x(e_addi(4, 0, 0x080), "addi x4, x0, 0x080")
    p.x(e_addi(5, 0, 5), "addi x5, x0, 5")
    p.li(6, 0xCAFEBABE)
    p.x(e_addi(7, 0, -3), "addi x7, x0, -3")
    p.x(e_addi(8, 0, 0x0C0), "addi x8, x0, 0x0C0")
    p.x(e_addi(9, 0, 0x100), "addi x9, x0, 0x100")
    p.x(e_addi(10, 0, 0x200), "addi x10, x0, 0x200")
    p.x(e_addi(11, 0, 12), "addi x11, x0, 12")
    p.x(e_addi(12, 0, 0x280), "addi x12, x0, 0x280")
    R = reserved_set()
    n0 = p.here()
    p.tile(4, 4, 16)
    p.ls(0, 0, 0, TR0, 1, 2)
    p.ls(1, 0, 0, TR1, 3, 2)
    p.ls(2, 0, 2, ACC0, 4, 2)
    p.mmacc(ACC0, TR1, TR0)
    p.mmacc(ACC1, TR1, TR0, var=0)
    p.mzero(ACC2)
    p.mmacc(ACC2, TR1, TR0, var=2)
    p.mmacc(ACC2, TR0, TR1, var=1)
    p.ew(0, ACC3, ACC0, ACC1)
    p.ew(1, ACC3, ACC3, ACC2, row=2)
    p.rej(R["matmul"][0][0], R["matmul"][0][1])
    p.mmovw_m_x(ACC3, 6, 5)
    p.mdupw(TR2, 7)
    p.slide(5, TR3, TR0, 1)
    p.slide(8, ACC1, ACC3, 2)
    p.ew(4, ACC2, ACC1, ACC3)
    p.ew(10, ACC1, ACC2, ACC0, row=1)
    p.rej(R["misc"][4][0], R["misc"][4][1])
    p.rej(R["cfg"][0][0], R["cfg"][0][1])
    p.mmovw_x_m(13, ACC3, 5)
    p.mmovw_x_m(14, ACC0, 11)
    p.mmovw_x_m(15, ACC1, 5)
    p.mmovw_x_m(16, ACC2, 11)
    p.ls(2, 1, 2, ACC0, 10, 2)
    p.ls(2, 1, 2, ACC3, 12, 2)
    p.ls(0, 1, 0, TR3, 10, 2)
    p.x(S.m_setk(4), "msettileki 4")
    p.ls(0, 0, 2, TR2, 8, 2)
    p.ls(1, 0, 2, TR3, 9, 2)
    p.mzero(ACC2)
    p.mfmacc(ACC2, TR3, TR2)
    p.mfmacc(ACC2, TR2, TR3)
    p.ew(0, ACC1, ACC2, ACC2, fp=True)
    p.ew(2, ACC1, ACC1, ACC2, fp=True)
    p.ew(3, ACC2, ACC1, ACC2, fp=True)
    p.slide(6, TR1, TR2, 3)
    p.slide(7, ACC0, ACC1, 1)
    p.mmov(TR0, ACC2)
    p.ew(9, ACC3, ACC3, ACC3, row=0)
    p.ew(6, ACC0, ACC3, ACC0)
    p.mdupw(TR1, 6)
    p.mmovw_m_x(TR1, 7, 11)
    p.x(G.enc_cfg_imm(0, 0), "mrelease")
    p.tile(4, 4, 4)
    p.ew(2, ACC3, ACC0, ACC3)
    p.ew(3, ACC0, ACC3, ACC0, row=3)
    p.ew(5, ACC1, ACC0, ACC3)
    p.ew(7, ACC1, ACC1, ACC0, row=0)
    p.mmacc(ACC0, TR1, TR0, var=1)
    p.mmovw_x_m(17, ACC1, 11)
    p.mmovw_x_m(18, ACC0, 5)
    p.ls(2, 1, 2, ACC1, 12, 2)
    p.rej(R["ew"][4][0], R["ew"][4][1])
    p.ls(0, 1, 2, TR0, 10, 2)
    p.ls(1, 1, 2, TR1, 3, 2)
    p.ls(2, 1, 2, ACC2, 9, 2)
    n_run = p.here() - n0
    assert n_run >= 60, n_run
    p.asm[n0] += "   # ---- dau chuoi %d lenh 0x2B lien tiep ----" % n_run
    p.x(e_add(19, 13, 14), "add  x19, x13, x14")
    p.x(e_add(19, 19, 15), "add  x19, x19, x15")
    p.x(e_add(19, 19, 16), "add  x19, x19, x16")
    # vong 1: lenh ma tran ngay truoc bne
    p.x(e_addi(20, 0, 6), "addi x20, x0, 6")
    p.label("L_v1")
    p.mmacc(ACC3, TR1, TR0)
    p.x(e_addi(20, 20, -1), "addi x20, x20, -1")
    p.ew(0, ACC2, ACC2, ACC3)
    p.br("bne", 20, 0, "L_v1", "   # ngay sau lenh ma tran")
    # vong 2: dich nhanh la lenh ma tran, ngay sau 1 lenh ma tran
    p.x(e_addi(21, 0, 5), "addi x21, x0, 5")
    p.mmovw_m_x(TR2, 21, 0)
    p.label("L_v2")
    p.ew(0, ACC1, ACC1, ACC0, row=1)
    p.x(e_addi(21, 21, -1), "addi x21, x21, -1")
    p.mmovw_m_x(TR2, 21, 21)
    p.br("bne", 21, 0, "L_v2")
    # vong 3: nhanh dung ket qua mmovw.x.m
    p.x(e_addi(22, 0, 4), "addi x22, x0, 4")
    p.mmovw_m_x(TR3, 22, 0, "   # dem vong trong tr3[0]")
    p.x(e_addi(23, 0, -1), "addi x23, x0, -1")
    p.label("L_v3")
    p.ew(0, ACC0, ACC0, ACC0)
    p.mmovw_x_m(22, TR3, 0)
    p.x(e_add(22, 22, 23), "add  x22, x22, x23")
    p.mmovw_m_x(TR3, 22, 0)
    p.mmovw_x_m(24, TR3, 0)
    p.br("bne", 24, 0, "L_v3", "   # dieu kien = ket qua mmovw.x.m ngay truoc")
    return p


def p_x06():
    p = XProg("x06_branch_flush", "Lenh 0x2B sau nhanh / jal / jalr da nhay khong duoc offload",
              "flush (khong issue lenh sai duong)", "sau moi beq / bne / blt / bge / bltu / bgeu / jal / jalr da nhay "
              "la 3 lenh ma tran 'doc' (msce32 vao vung 0x300, mmovw.x.m x5, msettilemi 2 / mzero tr0) phai bi huy; "
              "nhanh khong nhay thi lenh ma tran sau no chay; nhanh dung ngay ket qua mmovw.x.m; vong lap co lenh "
              "ma tran o dich nhanh va ngay sau bne")
    lcg_fill(p, 0x000, 0x200, 0x5EED0606)
    for a in range(0x300, 0x400, 4):
        p.dmem[a] = 0xA5A5A5A5
    p.x(e_addi(2, 0, 16), "addi x2, x0, 16")
    p.tile(4, 4, 4)
    load8(p)
    p.x(e_addi(20, 0, 0x300), "addi x20, x0, 0x300      # dich cua store doc")
    p.li(5, sent(5))
    p.x(e_addi(1, 0, 1), "addi x1, x0, 1")
    p.x(e_addi(3, 0, -1), "addi x3, x0, -1")
    poison_n = [0]

    def poison(kind):
        k = poison_n[0]
        poison_n[0] += 1
        p.ls(2, 1, 2, ACC0, 20, 2, "   # DOC %d: khong duoc chay" % k)
        p.mmovw_x_m(5, ACC1, 0, "   # DOC %d" % k)
        if kind:
            p.x(S.m_setm(2), "msettilemi 2             # DOC %d" % k)
        else:
            p.mzero(TR0, "   # DOC %d" % k)

    for i, (op, a, b) in enumerate([("beq", 0, 0), ("bne", 1, 0), ("blt", 3, 1), ("bge", 1, 3),
                                    ("bltu", 1, 3), ("bgeu", 3, 1)]):
        p.br(op, a, b, "L_b%d" % i, "   # nhay")
        poison(i & 1)
        p.label("L_b%d" % i)
        p.ew(0, ACC2, ACC2, ACC0, row=i % 4, note="   # dich nhanh: chay")
    p.jal(0, "L_j")
    poison(1)
    p.label("L_j")
    p.la(6, "L_r")
    p.x(e_jalr(7, 6, 0), "jalr x7, 0(x6)")
    poison(0)
    p.label("L_r")
    # nhanh khong nhay -> lenh ma tran sau no chay
    p.br("beq", 1, 0, "L_nt", "   # khong nhay")
    p.ew(0, ACC1, ACC1, ACC0, note="   # chay")
    p.mmovw_x_m(8, ACC1, 1, "   # chay")
    p.label("L_nt")
    p.br("bge", 3, 1, "L_nt2", "   # khong nhay (-1 < 1)")
    p.mmovw_m_x(TR2, 8, 1, "   # chay")
    p.label("L_nt2")
    # nhanh dung ngay ket qua mmovw.x.m
    p.mmovw_x_m(9, ACC0, 0)
    p.br("bne", 9, 0, "L_x", "   # acc0[0] != 0 -> nhay")
    poison(0)
    p.label("L_x")
    p.mmovw_x_m(10, ACC0, 0)
    p.br("beq", 10, 9, "L_x2", "   # bang nhau -> nhay")
    poison(1)
    p.label("L_x2")
    # vong lap: dich nhanh la lenh ma tran; lenh ma tran ngay sau bne chi chay 1 lan (khi thoat)
    p.x(e_addi(11, 0, 3), "addi x11, x0, 3")
    p.label("L_loop")
    p.ew(0, ACC3, ACC3, ACC0, note="   # dich nhanh")
    p.x(e_addi(11, 11, -1), "addi x11, x11, -1")
    p.mmacc(ACC3, TR1, TR0)
    p.br("bne", 11, 0, "L_loop")
    p.mmovw_m_x(ACC3, 11, 0, "   # sau bne: chi chay khi thoat vong")
    p.mmovw_x_m(12, ACC3, 1)
    p.x(e_addi(13, 0, 2), "addi x13, x0, 2")
    p.label("L_loop2")
    p.x(e_addi(13, 13, -1), "addi x13, x13, -1")
    p.br("bne", 13, 0, "L_loop2")
    p.mdupw(TR3, 13, "   # sau bne (bi huy 1 lan khi nhay, chay 1 lan khi thoat)")
    return p


def programs():
    return [p_x01(), p_x02(), p_x03(), p_x04(), p_x05(), p_x06()]


# =============================================================================
# 4. Golden + expect.json
# =============================================================================
def make(p):
    p.resolve()
    exp, imem, dmem = S.make(p, iss_cls=XifISS)
    iss = p.iss
    if iss.unsafe:
        raise RuntimeError("%s: %s" % (p.name, iss.unsafe[0]))
    exp.update({"scenario": "xif", "focus": p.focus,
                "xif": {"issue": iss.n_issue, "accept": iss.n_accept, "reject": iss.n_issue - iss.n_accept,
                        "writeback": iss.n_wb}})
    csr = exp["cases"].pop()                   # CSR (+ HOST) giu o cuoi
    for lo, n, lab in p.extra:
        exp["read"]["dmem"].append([lo, n])
        chk = []
        for i in range(n):
            v, c = iss.st.rd_word(lo + 4 * i)
            if c:
                chk.append(["dmem", lo + 4 * i, v, c, "DMEM[0x%04X]" % (lo + 4 * i)])
        exp["cases"].append({"id": "DMEM_HI", "kind": "state", "desc": lab, "checks": chk})
    exp["cases"].append(csr)
    exp["cases"].append({
        "id": "XIF_BUS", "kind": "state", "optional": True,
        "desc": "dem tren bus CV-X-IF (chi mo phong; board SKIP): issue / accept / result = golden, mem_req = "
                "mem_result, xif_checker khong bao vi pham",
        "checks": [["host", "xif_issue", iss.n_issue, M32, "issue (lenh 0x2B toi EX)"],
                   ["host", "xif_accept", iss.n_accept, M32, "accept (coprocessor nhan)"],
                   ["host", "xif_result", iss.n_accept, M32, "result (1 / lenh duoc nhan)"],
                   ["host", "xif_result_we", iss.n_wb, M32, "result ghi GPR (mmovw.x.m, rd != 0)"],
                   ["hostcmp", ["xif_mem_req", "==", "xif_mem_result"], 0, M32, "moi mem_req co dung 1 mem_result"],
                   ["host", "xif_check_errors", 0, M32, "vi pham giao thuc (kltn/tb/xif/xif_checker.sv)"]]})
    return exp, imem, dmem


if __name__ == "__main__":
    import json
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(HERE), "build", "xif_gen")
    for p in programs():
        exp, imem, dmem = make(p)
        d = os.path.join(out, p.name)
        os.makedirs(d, exist_ok=True)
        S.write_hex(os.path.join(d, "imem.hex"), imem)
        S.write_hex(os.path.join(d, "dmem.hex"), dmem)
        with open(os.path.join(d, "prog.lst"), "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(p.listing()) + "\n")
        with open(os.path.join(d, "expect.json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(exp, f, indent=0)
        x = exp["xif"]
        print("%-18s %3d word lenh, issue %3d accept %3d tu choi %2d ghi GPR %2d, %4d diem kiem tra" % (
            p.name, len(imem), x["issue"], x["accept"], x["reject"], x["writeback"],
            sum(len(c["checks"]) for c in exp["cases"])))
