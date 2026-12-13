#!/usr/bin/env python3
r"""gen_system: chuong trinh scenario system (he thong RV32IF + core ma tran qua CV-X-IF) cho FPGA.

Moi chuong trinh la ban chuyen sang SoC rv32if_xif_soc cua mot testbench SV he thong, giu
DUNG chuoi lenh, DUNG du lieu (cung LCG / seed), DUNG dia chi:
  sys58          Verify/system/tb_system/tb_system.sv  (99 lenh: ca 58 lenh ma tran + scalar)
  t05_gemm_int8  Verify/system/tb_top/tb_top.sv T05     GEMM int8 4x4x16, lw ngay sau msce32, mmovw.x.m
  t06_gemm_fp32  tb_top T06                         mfmacc.s 4x4x4 + mfadd.s.mm + lenh F scalar
  t07_tiled_k64  tb_top T07                         K = 64 trong vong lap (4 khoi K = 16) + madd/mdupw/mmovw.m.x
  t08_host_mreg  tb_top T08                         PS ghi tr0/tr1 qua MREG khi chuong trinh dang cho co
  t09_reset      tb_top T09                         PS dua core vao reset giua chung roi chay lai
  t10_illegal    tb_top T10                         tile vuot gioi han (M = 5) + 2 mmacc giong het lien tiep
(tb_top T01-T04 chi co lenh RV32I / RV32F, khong thuoc pham vi nay.)

Khac testbench SV (do chay tren board, PS khong doc duoc GPR / FPR):
  * lenh "jal x0, 0" cuoi chuong trinh duoc thay bang doan ket thuc: sw x1..x31 -> 0x604..0x67C,
    fsw f0..f31 -> 0x680..0x6FC (dia chi tuyet doi qua x0), ghi 1 vao TOHOST (0x3FF0), jal x0, 0.
    Phan than chuong trinh giu nguyen.
  * IMEM va DMEM nap rieng (imem.hex / dmem.hex): du lieu o dung dia chi 0x000.. nhu testbench.
Golden: ISS Python ben duoi (RV32I + flw/fsw/fadd.s/fcvt.w.s + 58 lenh ma tran qua ctgen.MxState,
cung ngu nghia voi system_test/matrix_iss.svh va da khop SoC o 84/84 test C), chay theo dung luong
lenh (co nhanh / vong lap). Kiem tra trang thai cuoi: GPR, FPR da ghi, DMEM 0x000-0x3FF, 8 thanh
ghi ma tran (MREG), CSR tile, MDONE_CNT, EXIT_CODE.
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
VERIFY = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(VERIFY, "matrix", "ctest", "tools"))
import ctgen as G          # noqa: E402
import fp32_ref as F32     # noqa: E402

M32 = 0xFFFFFFFF
TR0, TR1, TR2, TR3, ACC0, ACC1, ACC2, ACC3 = range(8)
RN = G.RNAME
JAL_SELF = 0x0000006F
NOP = 0x00000013
GPR_DUMP, FPR_DUMP, TOHOST = 0x600, 0x680, 0x3FF0
CHECK_LO, CHECK_WORDS = 0x000, 256            # DMEM 1 KB cua testbench SV
REG = {"CTRL": 0x00, "STATUS": 0x04, "CYCLES": 0x08, "PC": 0x0C, "MTILEM": 0x10, "MDONE": 0x1C,
       "MSEL": 0x20, "MDATA": 0x24}


def u32(v):
    return v & M32


def s12(v):
    v &= 0xFFF
    return v - 0x1000 if v & 0x800 else v


# =============================================================================
# 1. Ma hoa lenh (giong Verify/system/tb_top/rv32if_asm.svh, common/tb_matrix_pkg.sv)
# =============================================================================
def r_t(f7, rs2, rs1, f3, rd, op):
    return u32((f7 << 25) | (rs2 << 20) | (rs1 << 15) | (f3 << 12) | (rd << 7) | op)


def i_t(imm, rs1, f3, rd, op):
    return u32(((imm & 0xFFF) << 20) | (rs1 << 15) | (f3 << 12) | (rd << 7) | op)


def s_t(imm, rs2, rs1, f3, op):
    i = imm & 0xFFF
    return u32(((i >> 5) << 25) | (rs2 << 20) | (rs1 << 15) | (f3 << 12) | ((i & 31) << 7) | op)


def b_t(off, rs2, rs1, f3):
    i = off & 0x1FFF
    return u32(((i >> 12) & 1) << 31 | ((i >> 5) & 0x3F) << 25 | rs2 << 20 | rs1 << 15 | f3 << 12
               | ((i >> 1) & 0xF) << 8 | ((i >> 11) & 1) << 7 | 0x63)


def j_t(off, rd):
    i = off & 0x1FFFFF
    return u32(((i >> 20) & 1) << 31 | ((i >> 1) & 0x3FF) << 21 | ((i >> 11) & 1) << 20
               | ((i >> 12) & 0xFF) << 12 | rd << 7 | 0x6F)


def e_addi(rd, a, imm): return i_t(imm, a, 0, rd, 0x13)
def e_xori(rd, a, imm): return i_t(imm, a, 4, rd, 0x13)
def e_lui(rd, imm20): return u32(((imm20 & 0xFFFFF) << 12) | (rd << 7) | 0x37)
def e_add(rd, a, b): return r_t(0, b, a, 0, rd, 0x33)
def e_lw(rd, a, imm): return i_t(imm, a, 2, rd, 0x03)
def e_sw(src, a, imm): return s_t(imm, src, a, 2, 0x23)
def e_flw(fd, a, imm): return i_t(imm, a, 2, fd, 0x07)
def e_fsw(fs, a, imm): return s_t(imm, fs, a, 2, 0x27)
def e_fop(f7, rd, a, b, rm): return r_t(f7, b, a, rm, rd, 0x53)


def enc_cfg(f4, use_rs1, uimm10, rs1):
    return G.enc_cfg_rs1(f4, rs1) if use_rs1 else G.enc_cfg_imm(f4, uimm10)


def m_setm(v): return enc_cfg(0b0010, 0, v, 0)
def m_setn(v): return enc_cfg(0b0011, 0, v, 0)
def m_setk(v): return enc_cfg(0b0001, 0, v, 0)
def m_ld(f4, ds, md, base, stride): return G.enc_ls(f4, 0, stride, base, ds, md)
def m_st(f4, ds, md, base, stride): return G.enc_ls(f4, 1, stride, base, ds, md)
def m_mmacc(md, ms2, ms1): return G.enc_mma(1, 0b011, ms2, 0, ms1, 2, md)
def m_mfmacc(md, ms2, ms1): return G.enc_mma(0, 0, ms2, 2, ms1, 2, md)
def m_zero(md): return G.enc_raw(0, 3, 0, 0, 0, 0, 0, 0, md)
def enc_ew(f4, uop, ctrl3, ms2, ms1, md): return G.enc_ew(f4, uop, ctrl3, ms2, ms1, md)


# =============================================================================
# 2. ISS (golden)
# =============================================================================
# ---- lenh F (RV32F) cho ISS: golden = fp32_ref.py ----
FP_R4 = {0x43: "fmadd.s", 0x47: "fmsub.s", 0x4B: "fnmsub.s", 0x4F: "fnmadd.s"}
FP_TO_X = {"feq.s", "flt.s", "fle.s", "fcvt.w.s", "fcvt.wu.s", "fmv.x.w", "fclass.s"}
FP_FROM_X = {"fcvt.s.w", "fcvt.s.wu", "fmv.w.x"}


def fp_name(f7, f3, rs2):
    simple = {0x00: "fadd.s", 0x04: "fsub.s", 0x08: "fmul.s", 0x0C: "fdiv.s"}
    if f7 in simple:
        return simple[f7]
    if f7 == 0x2C and rs2 == 0:
        return "fsqrt.s"
    if f7 == 0x10:
        return {0: "fsgnj.s", 1: "fsgnjn.s", 2: "fsgnjx.s"}.get(f3)
    if f7 == 0x14:
        return {0: "fmin.s", 1: "fmax.s"}.get(f3)
    if f7 == 0x50:
        return {2: "feq.s", 1: "flt.s", 0: "fle.s"}.get(f3)
    if f7 == 0x60:
        return {0: "fcvt.w.s", 1: "fcvt.wu.s"}.get(rs2)
    if f7 == 0x68:
        return {0: "fcvt.s.w", 1: "fcvt.s.wu"}.get(rs2)
    if f7 == 0x70 and rs2 == 0:
        return {0: "fmv.x.w", 1: "fclass.s"}.get(f3)
    if f7 == 0x78 and rs2 == 0 and f3 == 0:
        return "fmv.w.x"
    return None


def e_r4(op, rd, a, b, c, rm): return u32((c << 27) | (b << 20) | (a << 15) | (rm << 12) | (rd << 7) | op)


class SysState(G.MxState):
    """MxState voi bo nho ban dau da biet (du lieu nap + 0): byte chua ghi doc ra 0, care = 1."""

    def rd_byte(self, a):
        return self.mem.get(a & 0xFFFF, (0, True))

    def wr_byte(self, a, v, known=True):
        self.mem[a & 0xFFFF] = (v & 0xFF, known)


class ISS:
    def __init__(self, dmem):
        self.st = SysState()
        for a, v in dmem.items():
            self.st.wr_word(a, v)
        self.x = [0] * 32
        self.xc = [M32] * 32                  # care cua GPR (0 = phu thuoc phan tu agnostic)
        self.f = [0] * 32
        self.fw = set()                       # FPR da ghi
        self.fc = [M32] * 32                  # care cua FPR (0 = phu thuoc phan tu agnostic)
        self.unsafe = []                      # nhanh / lenh ma tran doc GPR khong xac dinh (random sinh lai)
        self.frm = 0
        self.n_matrix = 0
        self.steps = 0

    def setx(self, rd, v, care=M32):
        if rd:
            self.x[rd] = u32(v)
            self.xc[rd] = care

    def run(self, prog, max_steps=1_000_000, snap_pc=None):
        """snap_pc: dia chi doan ket thuc -> luu GPR / FPR luc toi do (gia tri duoc sw / fsw ra DMEM)."""
        pc = 0
        while self.steps < max_steps:
            w = prog.get(pc >> 2, 0)
            if pc == snap_pc and not hasattr(self, "snap"):
                self.snap = (self.x[:], self.xc[:], self.f[:], self.fc[:])
            if w == JAL_SELF:
                return pc
            self.steps += 1
            pc = self.step(pc, w)
        raise RuntimeError("ISS: qua %d lenh, chuong trinh khong ket thuc" % max_steps)

    def step(self, pc, w):
        op, rd, f3, rs1, rs2, f7 = w & 0x7F, (w >> 7) & 31, (w >> 12) & 7, (w >> 15) & 31, (w >> 20) & 31, w >> 25
        a, b = self.x[rs1], self.x[rs2]
        ca = self.xc[rs1]
        cab = M32 if self.xc[rs1] == M32 and self.xc[rs2] == M32 else 0
        imm_i = s12(w >> 20)
        imm_s = s12(((w >> 25) << 5) | ((w >> 7) & 31))
        sa = a - (1 << 32) if a & 0x80000000 else a
        sb = b - (1 << 32) if b & 0x80000000 else b
        nxt = pc + 4
        if op == 0x37:
            self.setx(rd, w & 0xFFFFF000)
        elif op == 0x17:
            self.setx(rd, pc + (w & 0xFFFFF000))
        elif op == 0x13:
            sh = (w >> 20) & 31
            r = {0: a + imm_i, 2: int(sa < imm_i), 3: int(a < u32(imm_i)), 4: a ^ u32(imm_i), 6: a | u32(imm_i),
                 7: a & u32(imm_i), 1: a << sh, 5: (sa >> sh) if (w >> 30) & 1 else (a >> sh)}[f3]
            self.setx(rd, r, ca)
        elif op == 0x33:
            sh = b & 31
            alt = (w >> 30) & 1
            r = {0: (a - b) if alt else (a + b), 1: a << sh, 2: int(sa < sb), 3: int(a < b), 4: a ^ b,
                 5: (sa >> sh) if alt else (a >> sh), 6: a | b, 7: a & b}[f3]
            self.setx(rd, r, cab)
        elif op == 0x03:
            addr = u32(a + imm_i)
            v, c = self.st.rd_word(addr & ~3)
            sh = 8 * (addr & 3)
            if f3 == 2:
                self.setx(rd, v, c)
            else:
                n = 8 if f3 in (0, 4) else 16
                raw = (v >> sh) & ((1 << n) - 1)
                if f3 in (0, 1) and raw >> (n - 1):
                    raw -= 1 << n
                self.setx(rd, raw, M32 if (c >> sh) & ((1 << n) - 1) == (1 << n) - 1 else 0)
        elif op == 0x23:
            addr = u32(a + imm_s)
            n = {0: 1, 1: 2, 2: 4}[f3]
            for i in range(n):
                self.st.wr_byte(addr + i, (b >> (8 * i)) & 0xFF, (self.xc[rs2] >> (8 * i)) & 0xFF == 0xFF)
        elif op == 0x63:
            if self.xc[rs1] != M32 or self.xc[rs2] != M32:
                self.unsafe.append("nhanh tai PC 0x%x doc GPR khong xac dinh" % pc)
            off = s12(((w >> 31) << 11) | (((w >> 7) & 1) << 10) | (((w >> 25) & 0x3F) << 4) | ((w >> 8) & 0xF)) * 2
            take = {0: a == b, 1: a != b, 4: sa < sb, 5: sa >= sb, 6: a < b, 7: a >= b}[f3]
            if take:
                nxt = u32(pc + off)
        elif op == 0x6F:
            i = (((w >> 31) & 1) << 20) | (((w >> 12) & 0xFF) << 12) | (((w >> 20) & 1) << 11) | (((w >> 21) & 0x3FF) << 1)
            off = i - (1 << 21) if i & (1 << 20) else i
            self.setx(rd, pc + 4)
            nxt = u32(pc + off)
        elif op == 0x67:
            t = u32(a + imm_i) & ~1
            self.setx(rd, pc + 4)
            nxt = t
        elif op == 0x07:
            v, c = self.st.rd_word(u32(a + imm_i))
            self.f[rd], self.fc[rd] = v, (M32 if c == M32 else 0)
            self.fw.add(rd)
        elif op == 0x27:
            addr = u32(a + imm_s)
            for i in range(4):
                self.st.wr_byte(addr + i, (self.f[rs2] >> (8 * i)) & 0xFF, self.fc[rs2] == M32)
        elif op == 0x53:
            rm = self.frm if f3 == 7 else f3
            name = fp_name(f7, f3, rs2)
            if name is None:
                raise NotImplementedError("ISS: lenh F 0x%08x" % w)
            src = [self.x[rs1], 0, 0] if name in FP_FROM_X else [self.f[rs1], self.f[rs2], 0]
            care = (self.xc[rs1] if name in FP_FROM_X else self.fc[rs1] & self.fc[rs2]) == M32
            r = F32.execute(name, src, rm).bits
            if name in FP_TO_X:
                self.setx(rd, r, M32 if care else 0)
            else:
                self.f[rd], self.fc[rd] = r, (M32 if care else 0)
                self.fw.add(rd)
        elif op in FP_R4:                                      # fmadd / fmsub / fnmsub / fnmadd
            rm = self.frm if f3 == 7 else f3
            self.f[rd] = F32.execute(FP_R4[op], [self.f[rs1], self.f[rs2], self.f[w >> 27]], rm).bits
            self.fc[rd] = M32 if self.fc[rs1] & self.fc[rs2] & self.fc[w >> 27] == M32 else 0
            self.fw.add(rd)
        elif op == 0x2B:
            self.matrix(w)
        else:
            raise NotImplementedError("ISS: lenh 0x%08x tai PC 0x%x" % (w, pc))
        return nxt

    def matrix(self, w):
        s = self.st
        f4_, uop_, f3_ = w >> 28, (w >> 26) & 3, (w >> 12) & 7
        used = []
        if f3_ == 0 and uop_ == 0 and (w >> 25) & 1:
            used = [(w >> 15) & 31]                                # msettile* x
        elif f3_ == 0 and uop_ == 1:
            used = [(w >> 15) & 31, (w >> 20) & 31]                # base, stride
        elif f3_ == 0 and uop_ == 3 and f4_ == 2:
            used = [(w >> 15) & 31]                                # mmovw.x.m: chi so
        elif f3_ == 0 and uop_ == 3 and f4_ == 3:
            used = [(w >> 20) & 31] + ([(w >> 15) & 31] if (w >> 25) & 1 else [])
        if any(self.xc[r] != M32 for r in used):
            self.unsafe.append("lenh ma tran 0x%08x doc GPR khong xac dinh" % w)
        f4, uop, ctrl = w >> 28, (w >> 26) & 3, (w >> 23) & 7
        ms2, ms1, f3, ds, md = (w >> 20) & 7, (w >> 15) & 7, (w >> 12) & 7, (w >> 10) & 3, (w >> 7) & 7
        rs1v, rs2v = self.x[(w >> 15) & 31], self.x[(w >> 20) & 31]
        self.n_matrix += 1
        if f3 == 0 and uop == 0:                                   # cau hinh
            v = rs1v if (w >> 25) & 1 else (w >> 15) & 0x3FF
            if f4 in (1, 2, 3):
                setattr(s, {1: "k", 2: "m", 3: "n"}[f4], v)
        elif f3 == 0 and uop == 1:                                 # load / store tile
            esz = 1 if ds == 0 else 4
            if (w >> 25) & 1:
                s.store(f4, esz, md, rs1v, rs2v)
            else:
                s.load(f4, esz, md, rs1v, rs2v)
        elif f3 == 0 and uop == 2:                                 # nhan ma tran
            if f4 == 1:
                s.mac_int(ctrl, 4 + (md & 3), ms1 & 3, ms2 & 3)
            else:
                s.mac_fp(4 + (md & 3), ms1 & 3, ms2 & 3)
        elif f3 == 0 and uop == 3:                                 # misc
            if f4 == 0:
                s.set_reg(md, [0] * 16)
            elif f4 == 1:
                v, c = s.snap(ms1)
                s.rf[md], s.care[md] = v, c
            elif f4 == 2:
                e = rs1v & 15
                self.setx((w >> 7) & 31, s.rf[ms2][e // 4][e % 4], s.care[ms2][e // 4][e % 4])
            elif f4 == 3:
                if (w >> 25) & 1:
                    e = rs1v & 15
                    s.rf[md][e // 4][e % 4], s.care[md][e // 4][e % 4] = rs2v, M32
                else:
                    s.set_reg(md, [rs2v] * 16)
            elif f4 in (5, 6, 7, 8):
                s.slide(f4, md, ms1, ctrl)
        elif f3 == 1:                                              # element-wise
            s.ew(f4, uop, ctrl, md, ms1, ms2)


# =============================================================================
# 3. Bo dung chuong trinh
# =============================================================================
class Prog:
    def __init__(self, name, title, source, desc):
        self.name, self.title, self.source, self.desc = name, title, source, desc
        self.words, self.asm = [], []
        self.dmem = {}                         # dia chi byte -> word ban dau
        self.host = None                       # cac buoc PS (None = run + wait_done)
        self.host_pre = []                     # tac dong cua PS truoc khi chuong trinh doc (cho ISS)
        self.host_checks = []                  # [tag, exp, care, nhan]
        self.info = []                         # tag chi de thong tin (khong PASS/FAIL)

    def put(self, w, asm):
        self.words.append(u32(w))
        self.asm.append(asm)

    def here(self):
        return len(self.words)

    def li(self, rd, v):
        v = u32(v)
        self.put(e_lui(rd, ((v + 0x800) >> 12) & 0xFFFFF), "lui  x%d, 0x%05x" % (rd, ((v + 0x800) >> 12) & 0xFFFFF))
        self.put(e_addi(rd, rd, s12(v)), "addi x%d, x%d, %d      # li x%d, 0x%x" % (rd, rd, s12(v), rd, v))

    def epilogue(self):
        start = self.here()
        for r in range(1, 32):
            self.put(e_sw(r, 0, GPR_DUMP + 4 * r), "sw   x%d, 0x%03x(x0)   # [FPGA] luu GPR" % (r, GPR_DUMP + 4 * r))
        for r in range(32):
            self.put(e_fsw(r, 0, FPR_DUMP + 4 * r), "fsw  f%d, 0x%03x(x0)   # [FPGA] luu FPR" % (r, FPR_DUMP + 4 * r))
        self.put(e_lui(1, 0x4), "lui  x1, 0x4            # [FPGA]")
        self.put(e_addi(1, 1, -16), "addi x1, x1, -16        # [FPGA] x1 = TOHOST 0x3FF0")
        self.put(e_addi(2, 0, 1), "addi x2, x0, 1          # [FPGA]")
        self.put(e_sw(2, 1, 0), "sw   x2, 0(x1)          # [FPGA] EXIT_CODE = 1")
        self.put(JAL_SELF, "jal  x0, 0              # dung (halt_detect cua SoC)")
        return start

    def listing(self):
        return ["0x%04x: %08x  %s" % (4 * i, w, a) for i, (w, a) in enumerate(zip(self.words, self.asm))]


# ---- du lieu testbench ----
def lcg_next(s):
    return u32(s * 1664525 + 1013904223)


def fp_from_rand(r):
    ex = 119 + ((r >> 24) & 7) + ((r >> 27) & 7) + ((r >> 30) & 1)
    return (r & 0x80000000) | (ex << 23) | (r & 0x7FFFFF)


def fp_from_int(v):
    return struct.unpack("<I", struct.pack("<f", float(v)))[0]


class TopData:
    """A8 / B8 / C0 cua tb_top: seed 0x12345678 dung chung, goi theo thu tu T05, T07, T08, T09, T10."""

    def __init__(self):
        self.seed = 0x12345678

    def rnd(self):
        self.seed = lcg_next(self.seed)
        return self.seed

    def gen_int8(self, K):
        A = [[0] * 64 for _ in range(4)]
        B = [[0] * 64 for _ in range(4)]
        for r in range(4):
            for k in range(64):
                A[r][k] = (self.rnd() >> 24) if k < K else 0
                B[r][k] = (self.rnd() >> 24) if k < K else 0
        A[0][0] = B[0][0] = 0x80
        A[1][1], B[1][1] = 0x7F, 0x80
        C = [[self.rnd() >> 8 for _ in range(4)] for _ in range(4)]
        C[3][3] = 0x7FFFFFF0
        return A, B, C


def s8(b):
    return b - 256 if b & 0x80 else b


def put_bytes(p, M, base, stride, K):
    for r in range(4):
        for k in range(K):
            a = base + r * stride + k
            w = p.dmem.get(a & ~3, 0)
            sh = 8 * (a & 3)
            p.dmem[a & ~3] = (w & ~(0xFF << sh)) | (M[r][k] << sh)


def gemm_ref(A, B, C, K):
    return [[u32(C[i][j] + sum(s8(A[i][k]) * s8(B[j][k]) for k in range(K))) for j in range(4)] for i in range(4)]


A_AD, B_AD, C_AD, D_AD = 0x000, 0x040, 0x080, 0x0C0


def build_gemm16(p):
    p.li(10, A_AD); p.li(11, B_AD); p.li(12, C_AD); p.li(13, D_AD)
    p.put(e_addi(14, 0, 16), "addi x14, x0, 16        # stride 16 byte")
    p.put(e_addi(15, 0, 4), "addi x15, x0, 4")
    p.put(enc_cfg(0b0010, 1, 0, 15), "msettilem x15           # dang thanh ghi")
    p.put(m_setn(4), "msettileni 4")
    p.put(m_setk(16), "msettileki 16")
    p.put(m_ld(0, 0, TR0, 10, 14), "mlae8  tr0, (x10), x14")
    p.put(m_ld(1, 0, TR1, 11, 14), "mlbe8  tr1, (x11), x14")
    p.put(m_ld(2, 2, ACC0, 12, 14), "mlce32 acc0, (x12), x14")
    p.put(m_mmacc(ACC0, TR1, TR0), "mmacc.w.b acc0, tr1, tr0")
    p.put(m_st(2, 2, ACC0, 13, 14), "msce32 acc0, (x13), x14")


# =============================================================================
# 4. Cac chuong trinh
# =============================================================================
def p_sys58():
    p = Prog("sys58", "Chuong trinh he thong: ca 58 lenh ma tran + lenh scalar", "Verify/system/tb_system/tb_system.sv",
             "P0 khoi tao GPR, P1 cau hinh tile, P2 load + 4 mmacc* + store, P3 22 lenh element-wise int noi chuoi "
             "qua acc, P4 misc + trao doi GPR, P5 FP32 (mfmacc + 5 EW FP), P6 cau hinh bang thanh ghi + tile chua day "
             "+ K vuot gioi han, P7 CPU doc lai ket qua, P8 2 lenh ma tran giong het lien tiep")
    s = 0x5EED0001
    for a in range(0x000, 0x0C0, 4):
        s = lcg_next(s); p.dmem[a] = s
    for a in range(0x0C0, 0x180, 4):
        s = lcg_next(s); p.dmem[a] = fp_from_rand(s)
    for a in range(0x180, 0x1C0, 4):
        s = lcg_next(s); p.dmem[a] = s
    E = lambda w, t: p.put(w, t)  # noqa: E731
    nops = lambda n: [p.put(NOP, "nop") for _ in range(n)]  # noqa: E731
    for rd, v, t in [(1, 0x000, "base A int8"), (2, 16, "stride 16 byte"), (3, 0x040, "base B int8"),
                     (4, 0x080, "base C int32"), (5, 0x0C0, "base A fp32"), (6, 0x100, "base B fp32"),
                     (7, 0x140, "base C fp32"), (8, 0x180, "vung ghi tile chua day"), (9, 0x200, "out: C int"),
                     (10, 0x240, "out: A int8"), (11, 0x280, "out: B int8"), (12, 0x2C0, "out: element-wise"),
                     (13, 0x300, "out: misc"), (14, 0x380, "out: C fp32"), (15, -7, "gia tri am cho mdupw")]:
        E(e_addi(rd, 0, v), "addi x%d, x0, %d   # %s" % (rd, v, t))
    E(e_lui(17, 0x12345), "lui  x17, 0x12345")
    E(e_addi(17, 17, 0x678), "addi x17, x17, 0x678    # x17 = 0x12345678")
    E(e_addi(16, 0, 3), "addi x16, x0, 3")
    E(e_addi(18, 0, 9), "addi x18, x0, 9         # chi so phan tu [2][1]")
    E(e_addi(19, 0, 2), "addi x19, x0, 2")
    E(e_addi(20, 0, 0x3C0), "addi x20, x0, 0x3C0     # out: B fp32")
    E(e_lui(25, 0xFFFFF), "lui  x25, 0xFFFFF       # x25 = 0xFFFFF000 (K vuot gioi han)")
    nops(3)
    # P1
    E(m_setm(4), "msettilemi 4"); E(m_setn(4), "msettileni 4"); E(m_setk(16), "msettileki 16")
    # P2
    E(G.enc_ls(0, 0, 2, 1, 0, TR0), "mlae8  tr0, (x1), x2")
    E(G.enc_ls(1, 0, 2, 3, 0, TR1), "mlbe8  tr1, (x3), x2")
    E(G.enc_ls(2, 0, 2, 4, 2, ACC0), "mlce32 acc0, (x4), x2")
    E(G.enc_mma(1, 0b011, TR1, 0, TR0, 2, ACC0), "mmacc.w.b   acc0, tr1, tr0")
    E(G.enc_mma(1, 0b000, TR1, 0, TR0, 2, ACC1), "mmaccu.w.b  acc1, tr1, tr0")
    E(G.enc_mma(1, 0b001, TR1, 0, TR0, 2, ACC2), "mmaccus.w.b acc2, tr1, tr0")
    E(G.enc_mma(1, 0b010, TR1, 0, TR0, 2, ACC3), "mmaccsu.w.b acc3, tr1, tr0")
    E(G.enc_ls(2, 1, 2, 9, 2, ACC0), "msce32 acc0, (x9), x2")
    E(G.enc_ls(0, 1, 2, 10, 0, TR0), "msae8  tr0, (x10), x2")
    E(G.enc_ls(1, 1, 2, 11, 0, TR1), "msbe8  tr1, (x11), x2")
    # P3 (tb_system e_ew(f4, uop, row, md, ms2, ms1))
    EWN = ["madd", "msub", "mmul", "mmulh", "mmax", "mumax", "mmin", "mumin", "msrl", "msll", "msra"]
    for f4, md, ms2, ms1 in [(0, ACC1, ACC0, ACC3), (1, ACC2, ACC1, ACC0), (2, ACC3, ACC2, ACC1), (3, ACC1, ACC3, ACC0),
                             (4, ACC2, ACC1, ACC3), (5, ACC3, ACC2, ACC0), (6, ACC1, ACC3, ACC2), (7, ACC2, ACC1, ACC0),
                             (8, ACC3, ACC0, ACC2), (9, ACC1, ACC3, ACC0), (10, ACC2, ACC0, ACC1)]:
        E(enc_ew(f4, 1, 7, ms2, ms1, md), "%s.w.mm %s, %s, %s" % (EWN[f4], RN[md], RN[ms2], RN[ms1]))
    for f4, row, md, ms2, ms1 in [(0, 0, ACC3, ACC2, ACC1), (1, 1, ACC1, ACC3, ACC0), (2, 2, ACC2, ACC1, ACC3),
                                  (3, 3, ACC3, ACC0, ACC2), (4, 0, ACC1, ACC3, ACC2), (5, 1, ACC2, ACC1, ACC0),
                                  (6, 2, ACC3, ACC2, ACC1), (7, 3, ACC1, ACC0, ACC3), (8, 0, ACC2, ACC1, ACC0),
                                  (9, 1, ACC3, ACC2, ACC1), (10, 2, ACC1, ACC3, ACC2)]:
        E(enc_ew(f4, 1, row, ms2, ms1, md), "%s.w.mv.i %s, %s, %s[%d]" % (EWN[f4], RN[md], RN[ms2], RN[ms1], row))
    E(G.enc_ls(2, 1, 2, 12, 2, ACC1), "msce32 acc1, (x12), x2")
    # P4
    E(G.enc_raw(1, 3, 0, 0, 0, ACC1, 0, 0, TR2), "mmov.mm tr2, acc1")
    E(G.enc_mmovw_x_m(21, ACC3, 18), "mmovw.x.m x21, acc3, x18   # x21 = acc3[2][1]")
    E(G.enc_mmovw_m_x(TR2, 17, 16), "mmovw.m.x tr2, x17, x16    # tr2[0][3] = 0x12345678")
    E(G.enc_mdupw(TR3, 15), "mdupw.m.x tr3, x15         # tr3[*][*] = -7")
    E(G.enc_raw(5, 3, 1, 0, 0, TR2, 0, 0, TR3), "mrslidedown tr3, tr2, 1")
    E(G.enc_raw(6, 3, 2, 0, 0, ACC1, 0, 0, ACC0), "mrslideup acc0, acc1, 2")
    E(G.enc_raw(7, 3, 1, 0, 2, ACC3, 0, 2, ACC2), "mcslidedown.w acc2, acc3, 1")
    E(G.enc_raw(8, 3, 3, 0, 2, TR2, 0, 2, TR3), "mcslideup.w tr3, tr2, 3")
    E(G.enc_raw(0, 3, 0, 0, 0, 0, 0, 0, ACC3), "mzero acc3")
    nops(3)
    E(e_sw(21, 0, 0x340), "sw   x21, 0x340(x0)     # luu ket qua mmovw.x.m")
    E(e_add(22, 21, 17), "add  x22, x21, x17")
    E(e_xori(24, 17, -1), "xori x24, x17, -1       # NOT x17")
    nops(3)
    E(e_sw(22, 0, 0x344), "sw   x22, 0x344(x0)")
    E(G.enc_ls(0, 1, 2, 13, 2, TR2), "msae32 tr2, (x13), x2")
    # P5
    E(m_setk(4), "msettileki 4")
    E(G.enc_ls(0, 0, 2, 5, 2, TR0), "mlae32 tr0, (x5), x2")
    E(G.enc_ls(1, 0, 2, 6, 2, TR1), "mlbe32 tr1, (x6), x2")
    E(G.enc_ls(2, 0, 2, 7, 2, ACC0), "mlce32 acc0, (x7), x2")
    E(G.enc_mma(0, 0, TR1, 2, TR0, 2, ACC0), "mfmacc.s acc0, tr1, tr0")
    E(G.enc_ls(2, 0, 2, 5, 2, ACC1), "mlce32 acc1, (x5), x2")
    for f4, md, ms2, ms1, n in [(0, ACC2, ACC0, ACC1, "mfadd"), (1, ACC3, ACC0, ACC1, "mfsub"), (2, ACC1, ACC2, ACC3, "mfmul"),
                                (3, ACC2, ACC1, ACC0, "mfmax"), (4, ACC3, ACC1, ACC0, "mfmin")]:
        E(enc_ew(f4, 2, 7, ms2, ms1, md), "%s.s.mm %s, %s, %s" % (n, RN[md], RN[ms2], RN[ms1]))
    E(G.enc_ls(2, 1, 2, 14, 2, ACC0), "msce32 acc0, (x14), x2")
    E(G.enc_ls(1, 1, 2, 20, 2, TR1), "msbe32 tr1, (x20), x2")
    # P6
    E(enc_cfg(0b0010, 1, 0, 16), "msettilem x16           # M = 3")
    E(enc_cfg(0b0011, 1, 0, 19), "msettilen x19           # N = 2")
    E(enc_cfg(0b0001, 1, 0, 25), "msettilek x25           # mtilek = 0xFFFFF000")
    E(G.enc_mma(1, 0b011, TR1, 0, TR0, 2, ACC3), "mmacc.w.b acc3, tr1, tr0 # K > 16 -> illegal, khong ghi acc3")
    E(enc_ew(0, 1, 7, ACC3, ACC0, ACC2), "madd.w.mm acc2, acc3, acc0 # tile 3x2")
    E(G.enc_ls(2, 1, 2, 8, 2, ACC3), "msce32 acc3, (x8), x2  # 3 hang x 2 word")
    E(enc_cfg(0, 0, 0, 0), "mrelease")
    # P7
    E(e_lw(23, 0, 0x200), "lw   x23, 0x200(x0)     # word dau cua C int")
    nops(3)
    E(e_lw(26, 0, 0x384), "lw   x26, 0x384(x0)     # 1 word cua C fp32")
    E(e_lw(28, 0, 0x2C0), "lw   x28, 0x2C0(x0)     # 1 word ket qua element-wise")
    nops(3)
    E(e_add(27, 23, 26), "add  x27, x23, x26")
    nops(3)
    E(e_sw(27, 0, 0x348), "sw   x27, 0x348(x0)")
    # P8
    E(enc_ew(0, 1, 7, ACC1, ACC0, ACC1), "madd.w.mm acc1, acc1, acc0 # lan 1")
    E(enc_ew(0, 1, 7, ACC1, ACC0, ACC1), "madd.w.mm acc1, acc1, acc0 # lan 2 (giong het)")
    return p


def p_t05(D):
    p = Prog("t05_gemm_int8", "GEMM int8 4x4x16 bang chuong trinh", "Verify/system/tb_top/tb_top.sv T05",
             "mlae8/mlbe8/mlce32/mmacc.w.b/msce32, lw ngay sau msce32, mmovw.x.m -> lenh scalar phu thuoc, "
             "msettilem dang thanh ghi")
    A, B, C0 = D.gen_int8(16)
    put_bytes(p, A, A_AD, 16, 16); put_bytes(p, B, B_AD, 16, 16)
    for i in range(4):
        for j in range(4):
            p.dmem[C_AD + 16 * i + 4 * j] = C0[i][j]
    build_gemm16(p)
    p.put(e_lw(20, 13, 4 * 5), "lw   x20, 20(x13)       # lw ngay sau msce32 -> D[1][1]")
    p.put(e_addi(21, 0, 6), "addi x21, x0, 6")
    p.put(G.enc_mmovw_x_m(22, ACC0, 21), "mmovw.x.m x22, acc0, x21  # acc0[1][2]")
    p.put(e_add(23, 22, 20), "add  x23, x22, x20      # phu thuoc truc tiep vao x22")
    p.put(e_sw(23, 0, 0x200), "sw   x23, 0x200(x0)")
    return p


def p_t06():
    p = Prog("t06_gemm_fp32", "GEMM FP32 4x4x4 (mfmacc.s) + mfadd.s.mm + lenh F", "Verify/system/tb_top/tb_top.sv T06",
             "mlae32/mlbe32/mzero/mfmacc.s/mfadd.s.mm/msce32, ket qua dung tiep bang flw/fadd.s/fsw/fcvt.w.s")
    for i in range(4):
        for k in range(4):
            p.dmem[A_AD + 4 * (4 * i + k)] = fp_from_int(i * 4 + k - 7)
            p.dmem[B_AD + 4 * (4 * i + k)] = fp_from_int(i + k + 1)
    p.li(10, A_AD); p.li(11, B_AD); p.li(13, D_AD)
    p.put(e_addi(14, 0, 16), "addi x14, x0, 16")
    p.put(m_setm(4), "msettilemi 4"); p.put(m_setn(4), "msettileni 4"); p.put(m_setk(4), "msettileki 4")
    p.put(m_ld(0, 2, TR2, 10, 14), "mlae32 tr2, (x10), x14")
    p.put(m_ld(1, 2, TR3, 11, 14), "mlbe32 tr3, (x11), x14")
    p.put(m_zero(ACC1), "mzero acc1")
    p.put(m_mfmacc(ACC1, TR3, TR2), "mfmacc.s acc1, tr3, tr2")
    p.put(enc_ew(0, 2, 7, ACC1, ACC1, ACC2), "mfadd.s.mm acc2, acc1, acc1")
    p.put(m_st(2, 2, ACC1, 13, 14), "msce32 acc1, (x13), x14")
    p.li(15, 0x180)
    p.put(m_st(2, 2, ACC2, 15, 14), "msce32 acc2, (x15), x14")
    p.put(e_flw(1, 13, 0), "flw  f1, 0(x13)         # C[0][0]")
    p.put(e_flw(2, 13, 60), "flw  f2, 60(x13)        # C[3][3]")
    p.put(e_fop(0x00, 3, 1, 2, 0), "fadd.s f3, f1, f2")
    p.put(e_fsw(3, 0, 0x200), "fsw  f3, 0x200(x0)")
    p.put(e_fop(0x60, 16, 3, 0, 1), "fcvt.w.s x16, f3, rtz")
    return p


def p_t07(D):
    p = Prog("t07_tiled_k64", "GEMM int8 K = 64 (4 khoi K = 16 trong vong lap) + madd/mdupw/mmovw.m.x",
             "Verify/system/tb_top/tb_top.sv T07", "nhanh quanh lenh ma tran, mmacc tich luy qua 4 vong, madd.w.mm, "
             "mdupw.m.x, mmovw.m.x")
    A, B, _ = D.gen_int8(64)
    put_bytes(p, A, 0x000, 64, 64); put_bytes(p, B, 0x100, 64, 64)
    p.li(10, 0x000); p.li(11, 0x100); p.li(13, 0x200)
    p.put(e_addi(14, 0, 64), "addi x14, x0, 64        # stride A/B")
    p.put(e_addi(16, 0, 16), "addi x16, x0, 16        # stride C")
    p.put(e_addi(9, 0, 4), "addi x9, x0, 4          # so khoi")
    p.put(m_setm(4), "msettilemi 4"); p.put(m_setn(4), "msettileni 4"); p.put(m_setk(16), "msettileki 16")
    p.put(m_zero(ACC0), "mzero acc0")
    top = p.here()
    p.put(e_add(0, 0, 0), "add  x0, x0, x0         # nop (dau vong lap)")
    p.put(m_ld(0, 0, TR0, 10, 14), "mlae8  tr0, (x10), x14")
    p.put(m_ld(1, 0, TR1, 11, 14), "mlbe8  tr1, (x11), x14")
    p.put(m_mmacc(ACC0, TR1, TR0), "mmacc.w.b acc0, tr1, tr0")
    p.put(e_addi(10, 10, 16), "addi x10, x10, 16")
    p.put(e_addi(11, 11, 16), "addi x11, x11, 16")
    p.put(e_addi(9, 9, -1), "addi x9, x9, -1")
    p.put(b_t((top - p.here()) * 4, 0, 9, 1), "bne  x9, x0, 0x%x" % (4 * top))
    p.put(m_st(2, 2, ACC0, 13, 16), "msce32 acc0, (x13), x16")
    p.put(enc_ew(0, 1, 7, ACC0, ACC0, ACC1), "madd.w.mm acc1, acc0, acc0")
    p.li(17, 0x300)
    p.put(m_st(2, 2, ACC1, 17, 16), "msce32 acc1, (x17), x16")
    p.li(18, 0xDEADBEEF)
    p.put(G.enc_mdupw(ACC2, 18), "mdupw.m.x acc2, x18")
    p.put(e_addi(19, 0, 9), "addi x19, x0, 9")
    p.put(e_addi(20, 0, 77), "addi x20, x0, 77")
    p.put(G.enc_mmovw_m_x(ACC2, 20, 19), "mmovw.m.x acc2, x20, x19  # acc2[2][1] = 77")
    return p


def pack4(row, w):
    return row[4 * w] | row[4 * w + 1] << 8 | row[4 * w + 2] << 16 | row[4 * w + 3] << 24


def msel(reg, row, beat):
    return (beat << 16) | (row << 8) | reg


def p_t08(D):
    p = Prog("t08_host_mreg", "Cong host: PS ghi tr0/tr1 qua MREG, chuong trinh nhan, PS doc acc3",
             "Verify/system/tb_top/tb_top.sv T08", "chuong trinh cho co DMEM[0x3F0] != 0; PS ghi tr0 = A, tr1 = B qua "
             "MREG_SEL / MREG_DATA (RUN = 1), doc lai tr0[3][2], ghi ngoai pham vi (hang 5) bi bo qua, roi bat co")
    A, B, _ = D.gen_int8(16)
    top = p.here()
    p.put(e_lw(1, 0, 0x3F0), "lw   x1, 0x3F0(x0)      # cho co cua PS")
    p.put(b_t((top - p.here()) * 4, 0, 1, 0), "beq  x1, x0, 0x%x" % (4 * top))
    p.put(e_addi(14, 0, 16), "addi x14, x0, 16")
    p.li(13, D_AD)
    p.put(m_setm(4), "msettilemi 4"); p.put(m_setn(4), "msettileni 4"); p.put(m_setk(16), "msettileki 16")
    p.put(m_zero(ACC3), "mzero acc3")
    p.put(m_mmacc(ACC3, TR1, TR0), "mmacc.w.b acc3, tr1, tr0")
    p.put(m_st(2, 2, ACC3, 13, 14), "msce32 acc3, (x13), x14")
    steps = [["run"], ["waitpc", 0, 4 * (top + 3)]]
    for r in range(4):
        for w in range(4):
            steps += [["w", REG["MSEL"], msel(TR0, r, w)], ["w", REG["MDATA"], pack4(A[r], w)],
                      ["w", REG["MSEL"], msel(TR1, r, w)], ["w", REG["MDATA"], pack4(B[r], w)]]
            p.host_pre.append((TR0, r, w, pack4(A[r], w)))
            p.host_pre.append((TR1, r, w, pack4(B[r], w)))
    steps += [["w", REG["MSEL"], msel(TR0, 3, 2)], ["r", REG["MDATA"], "rb_tr0_3_2"],
              ["w", REG["MSEL"], msel(ACC3, 5, 0)], ["w", REG["MDATA"], 0x11111111], ["r", REG["MDATA"], "rb_out_of_range"],
              ["r", REG["PC"], "pc_waiting"], ["dmem", 0x3F0, 1], ["wait_done"]]
    p.host = steps
    p.cycles_check = False                 # chuong trinh cho co PS ghi: CYCLES phu thuoc toc do PS
    p.max_cycles = 20_000_000              # ~40 lan ghi MREG qua JTAG (~0.87 ms / lan) > watchdog mac dinh 2M chu ky
    p.dmem[0x3F0] = 0
    p.host_dmem_after = {0x3F0: 1}
    p.host_checks = [["waitpc_ok", 1, M32, "CPU dang cho co (PC trong vong cho)"],
                     ["rb_tr0_3_2", pack4(A[3], 2), M32, "doc lai tr0[3][2] qua MREG"],
                     ["rb_out_of_range", 0, M32, "MREG ngoai pham vi (acc3 hang 5) doc = 0"]]
    return p


def p_t09(D):
    p = Prog("t09_reset", "Reset trong luc core ma tran dang ban, chay lai tu dau", "Verify/system/tb_top/tb_top.sv T09",
             "PS ha RUN (core + core ma tran vao reset) khi chuong trinh GEMM dang chay, kiem tra trang thai "
             "reset (STATUS running = 0, matrix_busy = 0, MTILEM = 0, PC = 0), xoa vung D, chay lai -> ket qua dung")
    A, B, C0 = D.gen_int8(16)
    put_bytes(p, A, A_AD, 16, 16); put_bytes(p, B, B_AD, 16, 16)
    for i in range(4):
        for j in range(4):
            p.dmem[C_AD + 16 * i + 4 * j] = C0[i][j]
    build_gemm16(p)
    p.host = [["run"], ["waitcyc", None], ["r", REG["STATUS"], "stop_status"], ["r", REG["MDONE"], "stop_mdone"],
              ["w", REG["CTRL"], 0], ["r", REG["STATUS"], "rst_status"], ["r", REG["MTILEM"], "rst_mtilem"],
              ["r", REG["PC"], "rst_pc"]]
    p.host += [["dmem", D_AD + 4 * i, 0] for i in range(16)]
    p.host += [["run"], ["wait_done"]]
    p.host_checks = [["rst_status", 0, 0x5, "trong reset: STATUS running = 0, matrix_busy = 0"],
                     ["rst_mtilem", 0, M32, "trong reset: MTILEM = 0"],
                     ["rst_pc", 0, M32, "trong reset: PC = 0"]]
    p.info = ["stop_status", "stop_mdone"]
    return p


def p_t10(D):
    p = Prog("t10_illegal", "Tile vuot gioi han (M = 5) + 2 mmacc giong het lien tiep", "Verify/system/tb_top/tb_top.sv T10",
             "2 mmacc.w.b giong het -> acc0 = 2 A.B^T; M = 5: mmacc va msce32 illegal, khong ghi; CPU chay tiep")
    A, B, _ = D.gen_int8(16)
    put_bytes(p, A, A_AD, 16, 16); put_bytes(p, B, B_AD, 16, 16)
    p.li(10, A_AD); p.li(11, B_AD); p.li(13, D_AD); p.li(15, 0x180)
    p.put(e_addi(14, 0, 16), "addi x14, x0, 16")
    p.put(m_setm(4), "msettilemi 4"); p.put(m_setn(4), "msettileni 4"); p.put(m_setk(16), "msettileki 16")
    p.put(m_ld(0, 0, TR0, 10, 14), "mlae8  tr0, (x10), x14")
    p.put(m_ld(1, 0, TR1, 11, 14), "mlbe8  tr1, (x11), x14")
    p.put(m_zero(ACC0), "mzero acc0")
    p.put(m_mmacc(ACC0, TR1, TR0), "mmacc.w.b acc0, tr1, tr0")
    p.put(m_mmacc(ACC0, TR1, TR0), "mmacc.w.b acc0, tr1, tr0  # giong het")
    p.put(m_st(2, 2, ACC0, 13, 14), "msce32 acc0, (x13), x14")
    p.put(m_setm(5), "msettilemi 5             # vuot gioi han")
    p.put(m_mmacc(ACC0, TR1, TR0), "mmacc.w.b acc0, tr1, tr0  # illegal -> khong ghi")
    p.put(m_st(2, 2, ACC0, 15, 14), "msce32 acc0, (x15), x14   # illegal -> khong ghi bo nho")
    p.put(m_setm(4), "msettilemi 4")
    p.put(e_addi(20, 0, 123), "addi x20, x0, 123       # CPU van chay tiep")
    return p


def p_t11():
    """FPU scalar <-> core ma tran qua CV-X-IF, 3 kieu tuong tac ma cac chuong trinh system khac chua co:
    1. FPU ghi -> ma tran nap: A = X * s (fmul.s + fsw), B = Y + s (fadd.s + fsw), mlae32 / mlbe32 ngay sau fsw cuoi;
    2. lenh FPU nhieu chu ky (fdiv.s, fsqrt.s, fmadd.s) ngay truoc / sau lenh ma tran, gia tri f20..f30 giu qua
       cac lenh ma tran;
    3. ma tran ghi -> FPU doc: flw C ngay sau msce32, fmadd.s / fadd.s / fcvt.w.s / fcvt.s.w tren ket qua.
    Du lieu: LCG rieng (seed 0x5EED1234), khong doi chuoi so cua T05..T10."""
    p = Prog("t11_fpu_matrix", "FPU scalar <-> core ma tran: FPU ghi -> mlae32, fdiv / fsqrt / fmadd xen lenh ma tran, "
             "msce32 -> flw", "Verify/fpga/tools/gen_system.py (golden ISS + fp32_ref)",
             "A = X*s, B = Y+s tinh bang FPU roi nap tile ngay; 2 mfmacc.s + mfadd.s.mm xen fdiv / fsqrt / fmadd / "
             "fmin / fmax / flt / fsgnjx; C ghi ra roi FPU doc lai ngay (fmadd C*s+bias, fcvt)")
    X_AD, Y_AD, C2, D2, J_AD, S_AD = 0x100, 0x140, 0x0C0, 0x180, 0x1E0, 0x1F0
    r = 0x5EED1234
    for base in (X_AD, Y_AD):
        for e in range(16):
            r = lcg_next(r)
            p.dmem[base + 4 * e] = fp_from_rand(r)
    for k in range(4):
        r = lcg_next(r)
        v = fp_from_rand(r)
        p.dmem[J_AD + 4 * k] = v & 0x7FFFFFFF if k == 2 else v       # J2 > 0 (fsqrt)
    p.dmem[S_AD], p.dmem[S_AD + 4] = 0x3FC00000, 0x3E800000                  # s = 1.5, bias = 0.25
    p.li(10, A_AD); p.li(11, B_AD); p.li(12, X_AD); p.li(13, Y_AD); p.li(15, C2)
    p.put(e_addi(14, 0, 16), "addi x14, x0, 16")
    p.put(e_flw(10, 0, S_AD), "flw  f10, 0x%03x(x0)      # s" % S_AD)
    p.put(e_flw(11, 0, S_AD + 4), "flw  f11, 0x%03x(x0)      # bias" % (S_AD + 4))
    for e in range(16):
        p.put(e_flw(1, 12, 4 * e), "flw  f1, %d(x12)" % (4 * e))
        p.put(e_fop(0x08, 2, 1, 10, 0), "fmul.s f2, f1, f10       # A = X * s")
        p.put(e_fsw(2, 10, 4 * e), "fsw  f2, %d(x10)" % (4 * e))
    for e in range(16):
        p.put(e_flw(1, 13, 4 * e), "flw  f1, %d(x13)" % (4 * e))
        p.put(e_fop(0x00, 2, 1, 10, 0), "fadd.s f2, f1, f10       # B = Y + s")
        p.put(e_fsw(2, 11, 4 * e), "fsw  f2, %d(x11)" % (4 * e))
    p.put(m_setm(4), "msettilemi 4"); p.put(m_setn(4), "msettileni 4"); p.put(m_setk(4), "msettileki 4")
    p.put(m_ld(0, 2, TR0, 10, 14), "mlae32 tr0, (x10), x14    # A vua duoc FPU ghi")
    p.put(m_ld(1, 2, TR1, 11, 14), "mlbe32 tr1, (x11), x14    # B vua duoc FPU ghi")
    for k in range(4):
        p.put(e_flw(20 + k, 0, J_AD + 4 * k), "flw  f%d, 0x%03x(x0)" % (20 + k, J_AD + 4 * k))
    p.put(e_fop(0x0C, 24, 20, 21, 0), "fdiv.s f24, f20, f21     # FPU nhieu chu ky ngay truoc lenh ma tran")
    p.put(m_zero(ACC0), "mzero acc0")
    p.put(e_fop(0x2C, 25, 22, 0, 0), "fsqrt.s f25, f22")
    p.put(m_mfmacc(ACC0, TR1, TR0), "mfmacc.s acc0, tr1, tr0")
    p.put(e_r4(0x43, 26, 20, 21, 22, 0), "fmadd.s f26, f20, f21, f22   # ngay sau lenh ma tran")
    p.put(m_mfmacc(ACC0, TR1, TR0), "mfmacc.s acc0, tr1, tr0   # cong don lan 2")
    p.put(e_fop(0x14, 27, 20, 23, 0), "fmin.s f27, f20, f23")
    p.put(e_fop(0x14, 28, 20, 23, 1), "fmax.s f28, f20, f23")
    p.put(e_fop(0x50, 20, 20, 23, 1), "flt.s x20, f20, f23")
    p.put(e_fop(0x10, 29, 22, 23, 2), "fsgnjx.s f29, f22, f23")
    p.put(enc_ew(0, 2, 7, ACC0, ACC0, ACC1), "mfadd.s.mm acc1, acc0, acc0")
    p.put(e_fop(0x0C, 30, 24, 25, 0), "fdiv.s f30, f24, f25     # dung f24 / f25 tinh truoc cac lenh ma tran")
    p.put(m_st(2, 2, ACC0, 15, 14), "msce32 acc0, (x15), x14")
    p.put(e_flw(3, 15, 0), "flw  f3, 0(x15)          # C[0][0] ngay sau msce32")
    p.put(e_flw(4, 15, 60), "flw  f4, 60(x15)         # C[3][3]")
    p.put(e_flw(5, 15, 24), "flw  f5, 24(x15)         # C[1][2]")
    p.put(e_r4(0x43, 6, 3, 10, 11, 0), "fmadd.s f6, f3, f10, f11  # C*s + bias")
    p.put(e_fop(0x00, 7, 4, 5, 0), "fadd.s f7, f4, f5")
    p.put(e_fsw(6, 0, 0x200), "fsw  f6, 0x200(x0)")
    p.put(e_fsw(7, 0, 0x204), "fsw  f7, 0x204(x0)")
    p.put(e_fop(0x60, 21, 6, 0, 1), "fcvt.w.s x21, f6, rtz")
    p.put(e_fop(0x68, 8, 21, 0, 0), "fcvt.s.w f8, x21")
    p.put(e_fsw(8, 0, 0x208), "fsw  f8, 0x208(x0)")
    p.li(16, D2)
    p.put(m_st(2, 2, ACC1, 16, 14), "msce32 acc1, (x16), x14")
    p.put(e_fop(0x70, 22, 30, 0, 0), "fmv.x.w x22, f30")
    return p


def programs():
    """Theo thu tu tb_top (seed dung chung T05 -> T07 -> T08 -> T09 -> T10); t11 dung LCG rieng."""
    D = TopData()
    t05 = p_t05(D)
    t06 = p_t06()
    t07 = p_t07(D)
    t08 = p_t08(D)
    t09 = p_t09(D)
    t10 = p_t10(D)
    return [p_sys58(), t05, t06, t07, t08, t09, t10, p_t11()]


# =============================================================================
# 5. Golden + expect.json
# =============================================================================
def golden(p, snap_pc=None, iss_cls=None):
    """Chay ISS tren chuong trinh da co doan ket thuc (iss_cls: lop ISS khac, vd. gen_xif.XifISS)."""
    iss = (iss_cls or ISS)(p.dmem)
    for reg, r, w, v in p.host_pre:
        iss.st.rf[reg][r][w], iss.st.care[reg][r][w] = v, M32
    for a, v in getattr(p, "host_dmem_after", {}).items():
        iss.st.wr_word(a, v)
    iss.run({i: w for i, w in enumerate(p.words)}, snap_pc=snap_pc)
    return iss


def make(p, max_cycles=2_000_000, iss_cls=None):
    max_cycles = getattr(p, "max_cycles", max_cycles)       # chuong trinh co the nang watchdog (vd. t08: PS qua JTAG cham)
    """Them doan ket thuc, chay golden, tra ve (expect dict, imem words, dmem dict); ISS da chay o p.iss."""
    body_end = p.here()
    epi = p.epilogue()
    iss = golden(p, 4 * epi, iss_cls)
    p.iss = iss
    st = iss.st
    gx, gxc, gf, gfc = iss.snap                # GPR / FPR luc doan ket thuc luu ra DMEM
    cases = []
    chk = []
    for r in range(1, 32):
        if gxc[r]:
            chk.append(["dmem", GPR_DUMP + 4 * r, gx[r], gxc[r], "x%d" % r])
    cases.append({"id": "GPR", "kind": "state", "desc": "GPR x1..x31 (luu ra 0x604.. o cuoi chuong trinh)", "checks": chk})
    chk = [["dmem", FPR_DUMP + 4 * r, gf[r], gfc[r], "f%d" % r] for r in sorted(iss.fw) if gfc[r]]
    if chk:
        cases.append({"id": "FPR", "kind": "state", "desc": "FPR chuong trinh da ghi (luu ra 0x680..)", "checks": chk})
    chk = []
    for i in range(CHECK_WORDS):
        a = CHECK_LO + 4 * i
        v, c = st.rd_word(a)
        if c:
            chk.append(["dmem", a, v, c, "DMEM[0x%03X]" % a])
    cases.append({"id": "DMEM", "kind": "state", "desc": "DMEM 0x000-0x3FF (vung du lieu cua testbench SV)",
                  "checks": chk})
    chk = []
    for r in range(8):
        for i in range(4):
            for j in range(4):
                if st.care[r][i][j]:
                    chk.append(["mreg", [r, i, j], st.rf[r][i][j], st.care[r][i][j], "%s[%d][%d]" % (RN[r], i, j)])
    cases.append({"id": "MREG", "kind": "state", "desc": "8 thanh ghi ma tran (doc qua MREG_SEL / MREG_DATA)",
                  "checks": chk})
    chk = [["reg", "MTILEM", u32(st.m), M32, "MTILEM"], ["reg", "MTILEN", u32(st.n), M32, "MTILEN"],
           ["reg", "MTILEK", u32(st.k), M32, "MTILEK"], ["reg", "MDONE", iss.n_matrix, M32, "MDONE_CNT (so lenh ma tran)"]]
    cases.append({"id": "CSR", "kind": "state", "desc": "CSR tile + so lenh ma tran da xong", "checks": chk})
    if p.host_checks:
        cases.append({"id": "HOST", "kind": "host", "desc": "thao tac cua PS trong luc chay",
                      "checks": [["host", t, v, c, lab] for t, v, c, lab in p.host_checks]})
    dmax = max(list(p.dmem) + [CHECK_LO + 4 * CHECK_WORDS - 4])
    dmem_words = [p.dmem.get(4 * i, 0) for i in range(dmax // 4 + 1)]
    exp = {
        "name": p.name, "scenario": "system", "title": p.title, "source": p.source, "desc": p.desc,
        "files": {"imem": "imem.hex", "dmem": "dmem.hex"},
        "max_cycles": max_cycles,
        "steps": p.host or [["run"], ["wait_done"]],
        "read": {"dmem": [[CHECK_LO, CHECK_WORDS], [GPR_DUMP, 64]], "mreg": True},
        "end": {"exit_code": 1, "mdone": iss.n_matrix},
        "progress": None,
        "info": p.info,
        "cycles_check": getattr(p, "cycles_check", True),
        "body_words": body_end,
        "listing": {"%x" % (4 * i): a for i, a in enumerate(p.asm)},
        "cases": cases,
    }
    return exp, p.words, dmem_words


def write_hex(path, words):
    with open(path, "w", newline="\n") as f:
        for w in words:
            f.write("%08x\n" % w)


if __name__ == "__main__":
    import json
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(VERIFY, "fpga", "build", "system_gen")
    for p in programs():
        exp, imem, dmem = make(p)
        d = os.path.join(out, p.name)
        os.makedirs(d, exist_ok=True)
        write_hex(os.path.join(d, "imem.hex"), imem)
        write_hex(os.path.join(d, "dmem.hex"), dmem)
        with open(os.path.join(d, "prog.lst"), "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(p.listing()) + "\n")
        with open(os.path.join(d, "expect.json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(exp, f, indent=0)
        print("%-15s %3d word lenh, %3d lenh ma tran (dong), %4d diem kiem tra" % (
            p.name, len(imem), exp["end"]["mdone"], sum(len(c["checks"]) for c in exp["cases"])))
