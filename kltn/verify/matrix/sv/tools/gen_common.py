# Helpers shared by the testbench generators (sinh lai tb_*.sv trong Verify/matrix/sv/<lenh>/).
# Chay: python tools/gen_all.py   (GHI DE cac file tb_*.sv da sinh truoc do)
import struct, os

VERIFY = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))   # Verify/matrix/sv

def u32(v):
    return v & 0xFFFFFFFF

def s32(v):
    v = u32(v)
    return v - (1 << 32) if v & 0x80000000 else v

def h(v):
    v = u32(v)
    return "32'h%04X_%04X" % (v >> 16, v & 0xFFFF)

def fbits(x):
    return struct.unpack(">I", struct.pack(">f", x))[0]

def fval(b):
    return struct.unpack(">f", struct.pack(">I", u32(b)))[0]

NAMED_INT = {
    0x7FFFFFFF: "INT32_MAX", 0x80000000: "INT32_MIN", 0xFFFFFFFF: "-1 / UINT32_MAX",
    0x00000000: "0",
}

def int_note(v):
    v = u32(v)
    if v in NAMED_INT:
        return NAMED_INT[v]
    sv = s32(v)
    if -100000000 < sv < 100000000:
        return "%d" % sv
    return "%d (signed)" % sv

def fp_note(b):
    b = u32(b)
    e = (b >> 23) & 0xFF
    f = b & 0x7FFFFF
    s = "-" if b >> 31 else "+"
    if e == 0xFF:
        if f == 0:
            return s + "inf"
        return ("qNaN" if f & 0x400000 else "sNaN") + (" (neg)" if b >> 31 else "")
    if e == 0 and f == 0:
        return s + "0.0"
    named = {0x7F7FFFFF: "FLT_MAX", 0x00800000: "FLT_MIN (2^-126)", 0x00000001: "min subnormal 2^-149",
             0x007FFFFF: "max subnormal"}
    if (b & 0x7FFFFFFF) in named:
        return s + named[b & 0x7FFFFFFF]
    v = fval(b)
    tag = " (subnormal)" if e == 0 else ""
    if v == int(v) and abs(v) < 1e7:
        return "%s%s" % (repr(float(v)), tag)
    return "%.9g%s" % (v, tag)

REGN = {0: "TR0", 1: "TR1", 2: "TR2", 3: "TR3", 4: "ACC0", 5: "ACC1", 6: "ACC2", 7: "ACC3"}
REGA = {0: "tr0", 1: "tr1", 2: "tr2", 3: "tr3", 4: "acc0", 5: "acc1", 6: "acc2", 7: "acc3"}

def mod_name(instr):
    return "tb_" + instr.replace(".", "_")

def write_tb(instr, text):
    d = os.path.join(VERIFY, instr)
    os.makedirs(d, exist_ok=True)
    p = os.path.join(d, mod_name(instr) + ".sv")
    with open(p, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    return p


class TB:
    """Accumulates SV source for one testbench."""

    def __init__(self, instr, group, syntax, semantics, encoding, extra_header=None):
        self.instr = instr
        self.group = group
        self.syntax = syntax
        self.semantics = semantics
        self.encoding = encoding
        self.extra_header = extra_header or []
        self.decls = []
        self.helpers = []
        self.body = []
        self.cases = []   # (id, kind, desc)
        self.seed = 0x1234_5678 ^ (sum(ord(c) * 131 ** i for i, c in enumerate(instr)) & 0xFFFFFFFF)

    def L(self, s=""):
        self.body.append(s)

    def C(self, s):
        self.body.append("        // " + s)

    def S(self, s, comment=None):
        if comment:
            self.body.append("        %-60s // %s" % (s, comment))
        else:
            self.body.append("        " + s)

    def begin_case(self, cid, kind, desc):
        self.cases.append((cid, kind, desc))
        self.L("")
        self.L("        // " + "-" * 70)
        self.L("        // CASE %s (%s): %s" % (cid, kind, desc))
        self.L("        // " + "-" * 70)
        self.S('case_begin("%s", "%s: %s");' % (cid, kind, desc.replace('"', "'")))

    def end_case(self):
        self.S("case_end();")

    def set_reg(self, reg, row, beat, v, note):
        self.S("rf_set(%s, %d, %d, %s);" % (REGN[reg], row, beat, h(v)),
               "%s[%d][%d] = %s" % (REGA[reg], row, beat, note))

    def set_matrix(self, reg, vals, kind="int", label=None):
        """vals: 4x4 list of 32-bit values"""
        lab = label or REGA[reg]
        self.C("nap %s (%s):" % (REGA[reg], lab))
        for i in range(4):
            for j in range(4):
                v = vals[i][j]
                note = int_note(v) if kind == "int" else (fp_note(v) if kind == "fp" else kind(v))
                self.set_reg(reg, i, j, v, note)

    def render(self):
        out = []
        out.append("`timescale 1ns / 1ps")
        out.append("// " + "=" * 77)
        out.append("// Testbench lenh : %s" % self.instr)
        out.append("// Nhom lenh      : %s" % self.group)
        out.append("// Cu phap        : %s" % self.syntax)
        for i, s in enumerate(self.semantics):
            out.append("// %s %s" % ("Ngu nghia      :" if i == 0 else "                ", s))
        for i, s in enumerate(self.encoding):
            out.append("// %s %s" % ("Encoding       :" if i == 0 else "                ", s))
        out.append("// DUT            : matrix_core_v2 (IP ma tran). TB dong vai CPU: dat lenh len")
        out.append("//                  matrix_valid/insn/rs1/rs2 va giu cho toi khi matrix_done.")
        for s in self.extra_header:
            out.append("// " + s)
        out.append("// Danh sach case :")
        for cid, kind, desc in self.cases:
            out.append("//   %s [%-6s] %s" % (cid, kind, desc))
        out.append("// Ket qua        : %s.log  -> PASS/FAIL tung lenh, du lieu sai, tong ket" % self.instr)
        out.append("//                  dut_trace.txt -> trang thai DUT sau moi lenh (de doi chieu rvme)")
        out.append("// " + "=" * 77)
        out.append("module %s;" % mod_name(self.instr))
        out.append("`include \"ip_harness.svh\"")
        out.append("")
        out.append("    logic [31:0] seed;   // seed cho bo sinh du lieu gia ngau nhien (co dinh -> lap lai duoc)")
        for d in self.decls:
            out.append("    " + d)
        if self.helpers:
            out.append("")
            out.extend(self.helpers)
        out.append("")
        out.append("    initial begin")
        out.append('        tb_begin("%s", "%s.log");' % (self.instr, self.instr))
        out.append("        reset_dut();                                                 // reset DUT, xoa regfile/bo nho")
        out.append("        seed = %s;" % h(self.seed))
        out.extend(self.body)
        out.append("")
        out.append("        tb_finish();                                                 // in tong ket PASS/FAIL")
        out.append("    end")
        out.append("endmodule")
        out.append("")
        return "\n".join(out)
