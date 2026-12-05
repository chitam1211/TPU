#!/usr/bin/env python3
"""gen_random: scenario random - chuong trinh NGAU NHIEN (lenh + du lieu ngau nhien) cho RV32IF + core ma tran.

Chuong trinh chia thanh 7 NHOM theo trong tam (PROFILES); ten = <nhom>_<so thu tu>, vd. hazard_03. Moi nhom
dung cung bo sinh nhung nhan trong so cua vai nhom lenh (va vai tham so rieng), nen van tron du moi loai lenh:
  mix       trong so goc (mix_00..mix_19 trung voi r000..r019 cua ban truoc)
  int8_mac  mmacc* int8 + load / store tile 8 bit       fp32_mac  mfmacc.s + tile 32 bit + lenh FPU scalar
  ew        element-wise int / FP, mmov, slide, mdupw    tile_cfg  msettile vuot gioi han / = 0, mrelease
  hazard    cap lenh ke nhau qua bo nho / GPR            branch    nhanh / jal nhay qua lenh ma tran

Moi chuong trinh sinh tu 1 seed (tai tao duoc):
  mo dau   x25 = stride tile (16 / 32 / 64), x26 / x27 / x28 = 3 vung tile (DMEM 0x000 / 0x100 / 0x200),
           x30 = vung scalar (0x300), cac GPR con lai = gia tri ngau nhien, f0..f31 = flw tu 0x300..0x37F,
           8 thanh ghi ma tran nap day du (tile 4x4x4) tu 3 vung tile
  than     N lenh ngau nhien: RV32I (ALU, lui / auipc, load / store byte / half / word, nhanh / jal nhay toi),
           RV32F (flw / fsw, cong / tru / nhan / chia / sqrt / fma, min / max, so sanh, chuyen doi, fsgnj, fclass,
           fmv; rm ngau nhien), 58 lenh ma tran (msettile* imm / thanh ghi - ca tile vuot gioi han, load / store
           tile 8 / 32 bit, mmacc* / mfmacc.s, 22 lenh EW int + 5 EW FP, mzero / mmov / mmovw / mdupw / 4 slide,
           mrelease); them cap lenh ke nhau de lo hazard: store ma tran -> load scalar cung vung, store scalar ->
           load ma tran cung vung, mmovw.x.m -> lenh dung ngay rd
  du lieu  DMEM 0x000-0x3FF ngau nhien: so 32 bit, so nho, byte int8, FP32 thuong / dac biet (+-0, +-inf, NaN,
           subnormal)
Rang buoc: dia chi load / store luon trong 0x000-0x3FF (thanh ghi co so x25..x30 khong bi ghi de), nhanh chi
nhay toi (chuong trinh luon ket thuc), lop thanh ghi ma tran dung nhu test tung lenh (EW: acc; mmacc: acc <- tr;
slide: cung lop). Golden = ISS cua gen_system.py; chuong trinh ma nhanh / lenh ma tran doc GPR phu thuoc phan tu
agnostic (gia tri dac ta khong quy dinh) bi loai va sinh lai (seed, lan thu k) de golden luon xac dinh.
"""
import random

import gen_system as S

M32 = S.M32
G = S.G
TR = [0, 1, 2, 3]
ACC = [4, 5, 6, 7]
RN = S.RN
STRIDE, BASES, SCR, TMP = 25, (26, 27, 28), 30, 29
BASE_AD = {26: 0x000, 27: 0x100, 28: 0x200, 30: 0x300}
RESERVED = {25, 26, 27, 28, 29, 30}
FREE = [r for r in range(1, 32) if r not in RESERVED]
F_FULL = list(range(32))

ALU_RR = [("add", 0, 0), ("sub", 0, 0x20), ("sll", 1, 0), ("slt", 2, 0), ("sltu", 3, 0), ("xor", 4, 0),
          ("srl", 5, 0), ("sra", 5, 0x20), ("or", 6, 0), ("and", 7, 0)]
ALU_RI = [("addi", 0), ("slti", 2), ("sltiu", 3), ("xori", 4), ("ori", 6), ("andi", 7)]
SHIFT_I = [("slli", 1, 0), ("srli", 5, 0), ("srai", 5, 0x20)]
LOADS = [("lb", 0, 1), ("lh", 1, 2), ("lw", 2, 4), ("lbu", 4, 1), ("lhu", 5, 2)]
STORES = [("sb", 0, 1), ("sh", 1, 2), ("sw", 2, 4)]
BRANCH = [("beq", 0), ("bne", 1), ("blt", 4), ("bge", 5), ("bltu", 6), ("bgeu", 7)]
FP2 = [("fadd.s", 0x00, None), ("fsub.s", 0x04, None), ("fmul.s", 0x08, None), ("fdiv.s", 0x0C, None),
       ("fsgnj.s", 0x10, 0), ("fsgnjn.s", 0x10, 1), ("fsgnjx.s", 0x10, 2), ("fmin.s", 0x14, 0), ("fmax.s", 0x14, 1)]
FCMP = [("feq.s", 2), ("flt.s", 1), ("fle.s", 0)]
FR4 = [("fmadd.s", 0x43), ("fmsub.s", 0x47), ("fnmsub.s", 0x4B), ("fnmadd.s", 0x4F)]
RMS = [0, 1, 2, 3, 4, 7]
EW_INT = ["madd", "msub", "mmul", "mmulh", "mmax", "mumax", "mmin", "mumin", "msrl", "msll", "msra"]
EW_FP = ["mfadd", "mfsub", "mfmul", "mfmax", "mfmin"]
MLD = [("mlae8", 0, 0), ("mlae32", 0, 2), ("mlbe8", 1, 0), ("mlbe32", 1, 2), ("mlce32", 2, 2)]
MST = [("msae8", 0, 0), ("msae32", 0, 2), ("msbe8", 1, 0), ("msbe32", 1, 2), ("msce32", 2, 2)]
SLIDE = [("mrslidedown", 5, 0), ("mrslideup", 6, 0), ("mcslidedown.w", 7, 2), ("mcslideup.w", 8, 2)]
MMAC = ["mmaccu.w.b", "mmaccus.w.b", "mmaccsu.w.b", "mmacc.w.b"]

# trong so cac nhom lenh trong than chuong trinh
WEIGHTS = [("alu_rr", 9), ("alu_ri", 7), ("shift_i", 3), ("lui", 2), ("load", 6), ("store", 6), ("branch", 4),
           ("jal", 1), ("fp2", 7), ("fsqrt", 1), ("fr4", 3), ("fcmp", 2), ("fcvt", 3), ("fmv", 2), ("flw", 3),
           ("fsw", 3), ("cfg", 5), ("cfg_reg", 2), ("mrelease", 1), ("mld", 6), ("mst", 5), ("mmac", 4),
           ("mfmacc", 3), ("ew_int", 7), ("ew_fp", 4), ("mzero", 1), ("mmov", 2), ("mmovw_x_m", 2),
           ("mmovw_m_x", 2), ("mdupw", 2), ("slide", 3)]

# Nhom trong tam: (ten, so chuong trinh trong bo 100, mo ta, he so nhan trong so WEIGHTS, tham so rieng).
# Tham so rieng: mld_w / mst_w = trong so chon trong MLD / MST; k_w = trong so gia tri K (tile_val);
# tile_wild = tile M / N / K vuot gioi han / = 0 thuong xuyen hon; p_hazard = xac suat chen cap lenh hazard.
PROFILES = [
    ("mix", 20, "tron deu moi nhom lenh (trong so goc)", {}, {}),
    ("int8_mac", 14, "mmacc* int8 + load / store tile 8 bit, K toi 16",
     {"mmac": 5, "mld": 2, "mst": 1.5, "cfg": 1.5}, {"mld_w": [3, 1, 3, 1, 2], "mst_w": [3, 1, 3, 1, 2]}),
    ("fp32_mac", 14, "mfmacc.s + load / store tile 32 bit + lenh FPU scalar (FPU <-> core ma tran)",
     {"mfmacc": 5, "mld": 2, "ew_fp": 1.5, "fp2": 1.5, "fr4": 2, "flw": 1.5, "fsw": 1.5},
     {"mld_w": [1, 3, 1, 3, 2], "mst_w": [1, 3, 1, 3, 2], "k_w": [15, 15, 15, 45, 3, 2, 3, 1, 1, 1]}),
    ("ew", 14, "element-wise int / FP (.mm, .mv.i), mmov, slide, mdupw, mzero, mmovw.m.x",
     {"ew_int": 3, "ew_fp": 3, "mmov": 2, "slide": 3, "mdupw": 2, "mzero": 2, "mmovw_m_x": 2}, {}),
    ("tile_cfg", 12, "msettile vuot gioi han / = 0 / gia tri la, mrelease: lenh illegal khong ghi",
     {"cfg": 3, "cfg_reg": 4, "mrelease": 4}, {"tile_wild": True}),
    ("hazard", 14, "store ma tran -> lw / flw, store -> load ma tran, mmovw.x.m -> dung ngay rd",
     {"store": 2, "fsw": 2, "mst": 2, "mmovw_x_m": 3}, {"p_hazard": 0.9}),
    ("branch", 12, "nhanh / jal nhay qua lenh ma tran va lenh FPU",
     {"branch": 4, "jal": 4}, {}),
]
PROFILE = {p[0]: p for p in PROFILES}


def plan(count=100):
    """-> [(ten, nhom, chi so)]: count chuong trinh chia theo ty le PROFILES. Chi so (0..count-1, theo thu tu nhom)
    quyet dinh seed, nen count = 100 luon cho dung bo chuong trinh nay."""
    base = sum(p[1] for p in PROFILES)
    if count < len(PROFILES):
        ns = [1 if i < count else 0 for i in range(len(PROFILES))]
    else:
        ns = [max(1, round(count * p[1] / base)) for p in PROFILES]
        ns[0] += count - sum(ns)                         # sai so lam tron vao nhom mix
    out, idx = [], 0
    for (g, *_), n in zip(PROFILES, ns):
        for j in range(n):
            out.append(("%s_%02d" % (g, j), g, idx))
            idx += 1
    return out


def fp_special(r):
    return r.choice([0x00000000, 0x80000000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x7F800001, 0xFFC12345,
                     0x00000001, 0x807FFFFF, 0x00800000, 0x7F7FFFFF, 0x3F800000, 0xBF800000])


def rand_word(r, kind=None):
    k = kind or r.choices(["u32", "fp", "fps", "small", "i8", "zero"], [30, 20, 10, 15, 15, 10])[0]
    if k == "u32":
        return r.getrandbits(32)
    if k == "fp":
        return S.fp_from_rand(r.getrandbits(32))
    if k == "fps":
        return fp_special(r)
    if k == "small":
        return S.u32(r.randint(-8, 8))
    if k == "i8":
        return r.getrandbits(32) & r.choice([0x7F7F7F7F, 0xFFFFFFFF, 0x80808080 | 0x0F0F0F0F])
    return 0


class Gen:
    def __init__(self, name, seed, length, group="mix"):
        self.r = random.Random(seed)
        self.seed, self.length = seed, length
        self.p = S.Prog(name, "", "", "")
        self.n = 0                                  # so lenh than da sinh
        _, _, _, mult, opt = PROFILE[group]
        self.kinds = [k for k, _ in WEIGHTS]
        self.weights = [w * mult[k] if k in mult else w for k, w in WEIGHTS]
        self.opt = opt
        self.p_hazard = opt.get("p_hazard")         # None: xac suat goc cua tung cap (0.4 / 0.4 / 0.5)

    def chance(self, base):
        """True voi xac suat base (hoac p_hazard cua nhom)."""
        return self.r.random() < (self.p_hazard if self.p_hazard is not None else base)

    def pick(self, lst, key):
        """Chon 1 phan tu cua lst: deu (nhu ban goc) hoac theo trong so opt[key] cua nhom."""
        w = self.opt.get(key)
        return self.r.choices(lst, w)[0] if w else self.r.choice(lst)

    def put(self, w, asm):
        self.p.put(w, asm)

    def li(self, rd, v):
        self.p.li(rd, v)

    # ---------------- mo dau ----------------
    def prologue(self):
        r, p = self.r, self.p
        for a in range(0x000, 0x300, 4):
            p.dmem[a] = rand_word(r)
        for a in range(0x300, 0x380, 4):                     # gia tri dau cua f0..f31
            p.dmem[a] = rand_word(r, r.choice(["fp", "fp", "fps", "u32"]))
        for a in range(0x380, 0x400, 4):
            p.dmem[a] = rand_word(r)
        for rd in BASES + (SCR,):
            self.li(rd, BASE_AD[rd])
        self.li(STRIDE, r.choice([16, 16, 32, 64]))
        for rd in FREE:
            self.li(rd, rand_word(r, r.choice(["u32", "small", "small", "fp"])))
        for f in range(32):
            self.put(S.e_flw(f, SCR, 4 * f), "flw  f%d, %d(x30)" % (f, 4 * f))
        self.put(S.m_setm(4), "msettilemi 4"); self.put(S.m_setn(4), "msettileni 4"); self.put(S.m_setk(4), "msettileki 4")
        for md, (f4, b) in zip(range(8), [(0, 26), (1, 27), (0, 28), (1, 26), (2, 27), (2, 28), (2, 26), (2, 27)]):
            name = {0: "mlae32", 1: "mlbe32", 2: "mlce32"}[f4]
            self.put(G.enc_ls(f4, 0, STRIDE, b, 2, md), "%s %s, (x%d), x25" % (name, RN[md], b))

    # ---------------- 1 lenh ngau nhien ----------------
    def src(self):
        return self.r.randrange(32)

    def dst(self):
        return self.r.choice(FREE + [0]) if self.r.random() < 0.03 else self.r.choice(FREE)

    def mem_off(self, size):
        return self.r.randrange(0, 256 - size + 1, size)

    def one(self):
        kind = self.r.choices(self.kinds, self.weights)[0]
        getattr(self, "g_" + kind)()

    def g_alu_rr(self):
        nm, f3, f7 = self.r.choice(ALU_RR)
        rd, a, b = self.dst(), self.src(), self.src()
        self.put(S.r_t(f7, b, a, f3, rd, 0x33), "%-5s x%d, x%d, x%d" % (nm, rd, a, b))

    def g_alu_ri(self):
        nm, f3 = self.r.choice(ALU_RI)
        rd, a, imm = self.dst(), self.src(), self.r.randint(-2048, 2047)
        self.put(S.i_t(imm, a, f3, rd, 0x13), "%-5s x%d, x%d, %d" % (nm, rd, a, imm))

    def g_shift_i(self):
        nm, f3, f7 = self.r.choice(SHIFT_I)
        rd, a, sh = self.dst(), self.src(), self.r.randrange(32)
        self.put(S.i_t((f7 << 5) | sh, a, f3, rd, 0x13), "%-5s x%d, x%d, %d" % (nm, rd, a, sh))

    def g_lui(self):
        rd, imm = self.dst(), self.r.getrandbits(20)
        if self.r.random() < 0.5:
            self.put(S.e_lui(rd, imm), "lui   x%d, 0x%05x" % (rd, imm))
        else:
            self.put(S.u32((imm << 12) | (rd << 7) | 0x17), "auipc x%d, 0x%05x" % (rd, imm))

    def g_load(self, base=None):
        nm, f3, n = self.r.choice(LOADS)
        base = base if base is not None else self.r.choice(BASES + (SCR,))
        rd, off = self.dst(), self.mem_off(n) if base != -1 else 0
        self.put(S.i_t(off, base, f3, rd, 0x03), "%-5s x%d, %d(x%d)" % (nm, rd, off, base))
        return rd

    def g_store(self):
        nm, f3, n = self.r.choice(STORES)
        base, src, off = self.r.choice(BASES + (SCR,)), self.src(), self.mem_off(n)
        self.put(S.s_t(off, src, base, f3, 0x23), "%-5s x%d, %d(x%d)" % (nm, src, off, base))
        self.after_scalar_store(base)

    def after_scalar_store(self, base):
        if base in BASES and self.chance(0.4):               # hazard: store scalar -> load ma tran cung vung
            self.g_mld(base)

    def g_branch(self):
        left = self.length - self.n
        if left < 3:
            return self.g_alu_rr()
        nm, f3 = self.r.choice(BRANCH)
        a, b, k = self.src(), self.src(), self.r.randint(1, min(3, left - 1))
        self.put(S.b_t(4 * (k + 1), b, a, f3), "%-5s x%d, x%d, +%d   # bo qua %d lenh neu nhay" % (nm, a, b, 4 * (k + 1), k))

    def g_jal(self):
        left = self.length - self.n
        if left < 3:
            return self.g_alu_ri()
        rd, k = self.dst(), self.r.randint(1, min(3, left - 1))
        self.put(S.j_t(4 * (k + 1), rd), "jal   x%d, +%d   # bo qua %d lenh" % (rd, 4 * (k + 1), k))

    def rm(self):
        return self.r.choice(RMS)

    def g_fp2(self):
        nm, f7, fix = self.r.choice(FP2)
        fd, a, b = self.r.randrange(32), self.r.randrange(32), self.r.randrange(32)
        rm = self.rm() if fix is None else fix
        self.put(S.e_fop(f7, fd, a, b, rm), "%-8s f%d, f%d, f%d%s" % (nm, fd, a, b, "" if fix is not None else ", rm=%d" % rm))

    def g_fsqrt(self):
        fd, a, rm = self.r.randrange(32), self.r.randrange(32), self.rm()
        self.put(S.e_fop(0x2C, fd, a, 0, rm), "fsqrt.s  f%d, f%d, rm=%d" % (fd, a, rm))

    def g_fr4(self):
        nm, op = self.r.choice(FR4)
        fd, a, b, c, rm = (self.r.randrange(32) for _ in range(4)) + (self.rm(),) if False else \
            (self.r.randrange(32), self.r.randrange(32), self.r.randrange(32), self.r.randrange(32), self.rm())
        self.put(S.e_r4(op, fd, a, b, c, rm), "%-8s f%d, f%d, f%d, f%d, rm=%d" % (nm, fd, a, b, c, rm))

    def g_fcmp(self):
        nm, f3 = self.r.choice(FCMP)
        rd, a, b = self.dst(), self.r.randrange(32), self.r.randrange(32)
        self.put(S.e_fop(0x50, rd, a, b, f3), "%-8s x%d, f%d, f%d" % (nm, rd, a, b))

    def g_fcvt(self):
        r = self.r
        rm = self.rm()
        if r.random() < 0.5:
            u = r.randrange(2)
            rd, a = self.dst(), r.randrange(32)
            self.put(S.e_fop(0x60, rd, a, u, rm), "fcvt.w%s.s x%d, f%d, rm=%d" % ("u" if u else "", rd, a, rm))
        else:
            u = r.randrange(2)
            fd, a = r.randrange(32), self.src()
            self.put(S.e_fop(0x68, fd, a, u, rm), "fcvt.s.w%s f%d, x%d, rm=%d" % ("u" if u else "", fd, a, rm))

    def g_fmv(self):
        r = self.r
        c = r.randrange(3)
        if c == 0:
            rd, a = self.dst(), r.randrange(32)
            self.put(S.e_fop(0x70, rd, a, 0, 0), "fmv.x.w  x%d, f%d" % (rd, a))
        elif c == 1:
            fd, a = r.randrange(32), self.src()
            self.put(S.e_fop(0x78, fd, a, 0, 0), "fmv.w.x  f%d, x%d" % (fd, a))
        else:
            rd, a = self.dst(), r.randrange(32)
            self.put(S.e_fop(0x70, rd, a, 0, 1), "fclass.s x%d, f%d" % (rd, a))

    def g_flw(self, base=None):
        base = base if base is not None else self.r.choice(BASES + (SCR,))
        fd, off = self.r.randrange(32), self.mem_off(4)
        self.put(S.e_flw(fd, base, off), "flw   f%d, %d(x%d)" % (fd, off, base))

    def g_fsw(self):
        base, fs, off = self.r.choice(BASES + (SCR,)), self.r.randrange(32), self.mem_off(4)
        self.put(S.e_fsw(fs, base, off), "fsw   f%d, %d(x%d)" % (fs, off, base))
        self.after_scalar_store(base)

    # ---- ma tran ----
    def tile_val(self, which):
        r, wild = self.r, self.opt.get("tile_wild")
        if which in "mn":
            return r.choices([1, 2, 3, 4, 0, 5, 7], [10, 10, 10, 25, 15, 15, 15] if wild else [15, 15, 15, 40, 3, 4, 2])[0]
        kw = ([5, 5, 5, 15, 5, 5, 10, 15, 15, 20] if wild else
              self.opt.get("k_w") or [10, 10, 10, 30, 8, 6, 15, 2, 3, 2])
        return r.choices([1, 2, 3, 4, 8, 12, 16, 0, 17, 20], kw)[0]

    def g_cfg(self):
        w = self.r.choice("mnk")
        v = self.tile_val(w)
        f = {"m": S.m_setm, "n": S.m_setn, "k": S.m_setk}[w]
        self.put(f(v), "msettile%si %d" % (w, v))

    def g_cfg_reg(self):
        w = self.r.choice("mnk")
        keep = 0.6 if self.opt.get("tile_wild") else 0.85    # con lai: gia tri thanh ghi la (bit cao != 0)
        v = self.tile_val(w) if self.r.random() < keep else self.r.choice([0x10004, 0xFFFFFFFF, 0x80000004])
        self.li(TMP, v)
        f4 = {"m": 0b0010, "n": 0b0011, "k": 0b0001}[w]
        self.put(S.enc_cfg(f4, 1, 0, TMP), "msettile%s x29          # = 0x%x" % (w, v))

    def g_mrelease(self):
        self.put(S.enc_cfg(0, 0, 0, 0), "mrelease")

    def g_mld(self, base=None):
        nm, f4, ds = self.pick(MLD, "mld_w")
        md = self.r.choice(ACC if f4 == 2 else TR)
        base = base if base is not None else self.r.choice(BASES)
        self.put(G.enc_ls(f4, 0, STRIDE, base, ds, md), "%-6s %s, (x%d), x25" % (nm, RN[md], base))

    def g_mst(self):
        nm, f4, ds = self.pick(MST, "mst_w")
        ms = self.r.choice(ACC if f4 == 2 else TR)
        base = self.r.choice(BASES)
        self.put(G.enc_ls(f4, 1, STRIDE, base, ds, ms), "%-6s %s, (x%d), x25" % (nm, RN[ms], base))
        if self.chance(0.4):                                 # hazard: store ma tran -> load scalar cung vung
            off = self.r.randrange(0, 16, 4)
            if self.r.random() < 0.5:
                rd = self.dst()
                self.put(S.e_lw(rd, base, off), "lw    x%d, %d(x%d)   # doc ngay sau store ma tran" % (rd, off, base))
            else:
                fd = self.r.randrange(32)
                self.put(S.e_flw(fd, base, off), "flw   f%d, %d(x%d)   # doc ngay sau store ma tran" % (fd, off, base))

    def g_mmac(self):
        v = self.r.randrange(4)
        md, a, b = self.r.choice(ACC), self.r.choice(TR), self.r.choice(TR)
        self.put(G.enc_mma(1, v, b, 0, a, 2, md), "%-11s %s, %s, %s" % (MMAC[v], RN[md], RN[b], RN[a]))

    def g_mfmacc(self):
        md, a, b = self.r.choice(ACC), self.r.choice(TR), self.r.choice(TR)
        self.put(G.enc_mma(0, 0, b, 2, a, 2, md), "mfmacc.s %s, %s, %s" % (RN[md], RN[b], RN[a]))

    def g_ew_int(self):
        f4 = self.r.randrange(11)
        md, ms2, ms1 = (self.r.choice(ACC) for _ in range(3))
        if self.r.random() < 0.5:
            self.put(S.enc_ew(f4, 1, 7, ms2, ms1, md), "%s.w.mm %s, %s, %s" % (EW_INT[f4], RN[md], RN[ms2], RN[ms1]))
        else:
            # imm3 = 7 la ma cua dang .mm (ctrl = 7) -> ghi dung ten .mm; van rut 0..7 de giu nguyen chuoi ngau nhien
            row = self.r.randrange(8)
            if row == 7:
                asm = "%s.w.mm %s, %s, %s" % (EW_INT[f4], RN[md], RN[ms2], RN[ms1])
            else:
                asm = "%s.w.mv.i %s, %s, %s[%d]" % (EW_INT[f4], RN[md], RN[ms2], RN[ms1], row)
            self.put(S.enc_ew(f4, 1, row, ms2, ms1, md), asm)

    def g_ew_fp(self):
        f4 = self.r.randrange(5)
        md, ms2, ms1 = (self.r.choice(ACC) for _ in range(3))
        self.put(S.enc_ew(f4, 2, 7, ms2, ms1, md), "%s.s.mm %s, %s, %s" % (EW_FP[f4], RN[md], RN[ms2], RN[ms1]))

    def g_mzero(self):
        md = self.r.randrange(8)
        self.put(G.enc_raw(0, 3, 0, 0, 0, 0, 0, 0, md), "mzero %s" % RN[md])

    def g_mmov(self):
        md, ms1 = self.r.randrange(8), self.r.randrange(8)
        self.put(G.enc_raw(1, 3, 0, 0, 0, ms1, 0, 0, md), "mmov.mm %s, %s" % (RN[md], RN[ms1]))

    def g_mmovw_x_m(self):
        rd, ms2, idx = self.dst(), self.r.randrange(8), self.src()
        self.put(G.enc_mmovw_x_m(rd, ms2, idx), "mmovw.x.m x%d, %s, x%d" % (rd, RN[ms2], idx))
        if rd and self.chance(0.5):                          # hazard: dung ngay rd
            rd2, b = self.dst(), self.src()
            self.put(S.e_add(rd2, rd, b), "add   x%d, x%d, x%d   # dung ngay ket qua mmovw.x.m" % (rd2, rd, b))

    def g_mmovw_m_x(self):
        md, val, idx = self.r.randrange(8), self.src(), self.src()
        self.put(G.enc_mmovw_m_x(md, val, idx), "mmovw.m.x %s, x%d, x%d" % (RN[md], val, idx))

    def g_mdupw(self):
        md, val = self.r.randrange(8), self.src()
        self.put(G.enc_mdupw(md, val), "mdupw.m.x %s, x%d" % (RN[md], val))

    def g_slide(self):
        nm, f4, ss = self.r.choice(SLIDE)
        cls = self.r.choice([TR, ACC])
        md, ms1, imm = self.r.choice(cls), self.r.choice(cls), self.r.randrange(8)
        self.put(G.enc_raw(f4, 3, imm, 0, ss, ms1, 0, ss, md), "%s %s, %s, %d" % (nm, RN[md], RN[ms1], imm))

    def build(self):
        self.prologue()
        while self.n < self.length:
            before = self.p.here()
            self.one()
            self.n += 1
            if self.p.here() == before:
                self.n -= 1
        return self.p


def make_program(name, group, index, base_seed, length, tries=64):
    """-> Prog dau tien (seed theo chi so, lan thu k) ma golden xac dinh (khong co nhanh / lenh ma tran doc GPR
    agnostic). p.group, p.seed duoc gan."""
    desc = PROFILE[group][2]
    for k in range(tries):
        seed = (base_seed * 1000003 + index * 1009 + k) & 0xFFFFFFFF
        p = Gen(name, seed, length, group).build()
        iss = S.ISS(p.dmem)                                  # than + jal x0,0 (doan ket thuc them sau, trong make)
        iss.run({i: w for i, w in enumerate(p.words + [S.JAL_SELF])})
        if not iss.unsafe:
            p.title = "Ngau nhien nhom %s, %d lenh (seed 0x%08x): %s" % (group, length, seed, desc)
            p.source = "Verify/fpga/tools/gen_random.py (nhom %s, seed 0x%08x, golden ISS gen_system.py)" % (group, seed)
            p.desc = ("nhom %s - %s; lenh RV32I / RV32F / ma tran + du lieu ngau nhien; %d lenh ma tran da chay, "
                      "%d lenh da chay" % (group, desc, iss.n_matrix, iss.steps))
            p.seed, p.group = seed, group
            return p
    raise RuntimeError("%s: %d lan sinh deu co nhanh / lenh ma tran phu thuoc gia tri agnostic" % (name, tries))


def programs(count, length, base_seed):
    return [make_program(n, g, i, base_seed, length) for n, g, i in plan(count)]


if __name__ == "__main__":
    import sys
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 100
    for p in programs(n, 200, 0x5EED4):
        exp, imem, dmem = S.make(p)
        print("%-12s seed 0x%08x  %4d word  %3d lenh ma tran  %5d diem kiem tra" % (
            p.name, p.seed, len(imem), exp["end"]["mdone"], sum(len(c["checks"]) for c in exp["cases"])))
