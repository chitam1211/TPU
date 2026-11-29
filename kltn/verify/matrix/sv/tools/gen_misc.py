# Generators: misc (9 lenh) + config (7 lenh)
from gen_common import *

def misc_tb(name, syntax, sem, enc, extra=None):
    return TB(name, "MISC (thao tac du lieu thanh ghi ma tran)", syntax, sem, enc,
              (extra or []) + ["Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi)."])

def finish(t, legal=True, wb=None):
    if legal:
        t.S("expect_accept(1);", "lenh phai duoc chap nhan + hoan thanh")
    else:
        t.S("expect_accept(0);", "encoding khong ho tro -> phai bi tu choi")
    t.S("check_all_regs();", "so sanh 8 thanh ghi")
    if wb is not None:
        we, rd, data = wb
        t.S("check_wb(1'b%d, 5'd%d, %s);" % (we, rd, data), "kiem tra ghi nguoc GPR")


# ---------------------------------------------------------------------------
def gen_mzero():
    t = misc_tb("mzero", "mzero md", ["md[i][j] = 0 voi moi i, j (ca thanh ghi, tile hoac acc)"],
                ["func4=0000 | uop=11 | imm3=000 | 000 | 00 | 000 | func3=000 | d_size=00 | md | 0101011"])
    t.helpers.append("""    // Ket qua mong doi: toan bo 16 word cua md = 0
    task automatic expect_zero(input logic [2:0] md);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) exp_rf[md][i][j] = 32'h0;
    endtask""")
    E = lambda md, imm=0: "enc_raw(4'b0000, 2'b11, 3'd%d, 3'd0, 2'b00, 3'd0, 3'b000, 2'b00, %s)" % (imm, REGN[md])

    def run(md, legal=True, imm=0):
        t.S('run_insn("mzero%s %s", %s, 0, 0);' % ("" if imm == 0 else "2r", REGA[md], E(md, imm)), "phat lenh")
        if legal:
            t.S("expect_zero(%s);" % REGN[md], "md = 0")
        finish(t, legal)

    def fill_all():
        for r in range(8):
            t.S("rf_fill_rand(%s, seed);" % REGN[r], "%s ngau nhien" % REGA[r])

    t.begin_case("01", "normal", "xoa tile register tr1 (cac thanh ghi khac ngau nhien, phai giu nguyen)")
    t.S("set_tile(4, 4, 16);", "cau hinh tile day du")
    fill_all(); run(1); t.end_case()
    t.begin_case("02", "normal", "xoa thanh ghi tich luy acc2")
    fill_all(); run(6); t.end_case()
    t.begin_case("03", "normal", "xoa tr0 va acc3 (chi so bien cua 2 bank) - lenh thu nhat: tr0")
    fill_all(); run(0); t.end_case()
    t.begin_case("04", "normal", "xoa acc3")
    run(7); t.end_case()
    t.begin_case("05", "edge", "xoa thanh ghi da bang 0 (acc3) -> van = 0")
    run(7); t.end_case()
    t.begin_case("06", "edge", "tile config nho (M=1 N=1) khong anh huong: van xoa ca 16 word cua tr2")
    t.S("set_tile(1, 1, 1);", "M = N = K = 1")
    t.S("rf_fill(TR2, 32'hFFFF_FFFF);", "tr2 = toan bit 1")
    run(2); t.end_case()
    t.begin_case("07", "edge", "mzero2r (imm3 = 001, xoa 2 thanh ghi) chua ho tro -> phai tu choi")
    fill_all(); run(4, legal=False, imm=1); t.end_case()
    return t


# ---------------------------------------------------------------------------
def gen_mmov_mm():
    t = misc_tb("mmov.mm", "mmov.mm md, ms1", ["md[i][j] = ms1[i][j] (md, ms1 co the la tile hoac acc)"],
                ["func4=0001 | uop=11 | 000 | 000 | 00 | ms1 | func3=000 | d_size=00 | md | 0101011"])
    t.helpers.append("""    // Ket qua mong doi: md = ms1 (16 word, dung gia tri TRUOC lenh)
    task automatic expect_copy(input logic [2:0] md, input logic [2:0] ms1);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) exp_rf[md][i][j] = pre_rf[ms1][i][j];
        dbg_mode = DBG_COPY; dbg_ms1 = ms1; dbg_md = md;
    endtask""")

    def run(md, ms1):
        e = "enc_raw(4'b0001, 2'b11, 3'd0, 3'd0, 2'b00, %s, 3'b000, 2'b00, %s)" % (REGN[ms1], REGN[md])
        t.S('run_insn("mmov.mm %s, %s", %s, 0, 0);' % (REGA[md], REGA[ms1], e), "phat lenh")
        t.S("expect_copy(%s, %s);" % (REGN[md], REGN[ms1]), "md = ms1")
        finish(t)

    def fill_all():
        for r in range(8):
            t.S("rf_fill_rand(%s, seed);" % REGN[r], "%s ngau nhien" % REGA[r])

    t.begin_case("01", "normal", "tile -> tile: tr2 = tr1")
    t.S("set_tile(4, 4, 16);", "cau hinh")
    fill_all(); run(2, 1); t.end_case()
    t.begin_case("02", "normal", "acc -> acc: acc3 = acc0")
    fill_all(); run(7, 4); t.end_case()
    t.begin_case("03", "normal", "tile -> acc: acc1 = tr3")
    fill_all(); run(5, 3); t.end_case()
    t.begin_case("04", "normal", "acc -> tile: tr0 = acc2")
    fill_all(); run(0, 6); t.end_case()
    t.begin_case("05", "edge", "md = ms1 (tr1 = tr1): gia tri khong doi")
    fill_all(); run(1, 1); t.end_case()
    t.begin_case("06", "edge", "gia tri bien 0x00000000 / 0xFFFFFFFF / 0x80000000 xen ke")
    for i in range(4):
        for j in range(4):
            v = [0x00000000, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF][(i + j) % 4]
            t.set_reg(4, i, j, v, int_note(v))
    run(3, 4); t.end_case()
    t.begin_case("07", "edge", "tile config M=1 N=1 khong anh huong: van copy ca 16 word (acc2 = tr0)")
    t.S("set_tile(1, 1, 1);", "M = N = K = 1")
    fill_all(); run(6, 0); t.end_case()
    return t


# ---------------------------------------------------------------------------
def gen_mmovw_x_m():
    t = misc_tb("mmovw.x.m", "mmovw.x.m rd, ms2, rs1",
                ["x[rd] = ms2[idx / 4][idx % 4], idx = rs1 (lay 4 bit thap: TLEN/EEW = 16 phan tu)",
                 "Thanh ghi ma tran khong doi; ket qua di qua cong ghi nguoc GPR (matrix_wb_*)"],
                ["func4=0010 | uop=11 | 0 | size=10 | ms2 | rs1 | func3=000 | rd | 0101011"])
    t.helpers.append("""    // Gia tri mong doi cua x[rd]: phan tu so idx (dem theo hang) cua ms2
    function automatic logic [31:0] elem(input logic [2:0] ms2, input logic [31:0] idx);
        logic [3:0] e;
        e = idx[3:0];                       // dac ta: dung log2(16) = 4 bit thap cua rs1
        return pre_rf[ms2][e / 4][e % 4];
    endfunction""")
    RS1 = 12

    def run(rd, ms2, idx, note=""):
        e = "enc_mmovw_x_m(5'd%d, %s, 5'd%d)" % (rd, REGN[ms2], RS1)
        t.S('run_insn("mmovw.x.m x%d, %s, x%d", %s, 32\'d%d, 0);' % (rd, REGA[ms2], RS1, e, idx),
            "rs1(x%d) = %d -> phan tu [%d][%d]%s" % (RS1, idx, (idx & 15) // 4, (idx & 15) % 4, note))
        finish(t, wb=(1 if rd != 0 else 0, rd, "elem(%s, %d)" % (REGN[ms2], idx) if rd != 0 else "32'h0"))

    def fill_all():
        for r in range(8):
            t.S("rf_fill_rand(%s, seed);" % REGN[r], "%s ngau nhien" % REGA[r])

    t.begin_case("01", "normal", "doc phan tu 0 cua tr0 vao x5")
    t.S("set_tile(4, 4, 16);", "cau hinh"); fill_all(); run(5, 0, 0); t.end_case()
    t.begin_case("02", "normal", "doc phan tu 6 ([1][2]) cua acc1 vao x10")
    run(10, 5, 6); t.end_case()
    t.begin_case("03", "normal", "doc phan tu 9 ([2][1]) cua tr2 vao x7")
    run(7, 2, 9); t.end_case()
    t.begin_case("04", "edge", "phan tu cuoi idx = 15 ([3][3]) cua acc3, rd = x31")
    run(31, 7, 15); t.end_case()
    t.begin_case("05", "edge", "gia tri 0x80000000 (bit dau) -> x8 nhan nguyen 32 bit")
    t.S("rf_set(TR3, 2, 3, 32'h8000_0000);", "tr3[2][3] = INT32_MIN")
    run(8, 3, 11); t.end_case()
    t.begin_case("06", "edge", "rd = x0 -> khong duoc ghi nguoc GPR")
    run(0, 4, 3); t.end_case()
    t.begin_case("07", "edge", "idx = 17 vuot 16 phan tu -> dac ta lay 4 bit thap = 1 ([0][1])")
    run(9, 1, 17, " theo dac ta"); t.end_case()
    return t


def gen_mmovw_m_x():
    t = misc_tb("mmovw.m.x", "mmovw.m.x md, rs2, rs1",
                ["md[idx / 4][idx % 4] = x[rs2], idx = rs1 (4 bit thap: 16 phan tu)",
                 "Cac phan tu khac cua md giu nguyen"],
                ["func4=0011 | uop=11 | 1 | rs2 | rs1 | func3=000 | d_size=10 | md | 0101011"])
    RS1, RS2 = 12, 13

    def run(md, idx, val, note=""):
        e = "enc_mmovw_m_x(%s, 5'd%d, 5'd%d)" % (REGN[md], RS2, RS1)
        t.S('run_insn("mmovw.m.x %s, x%d, x%d", %s, 32\'d%d, %s);' % (REGA[md], RS2, RS1, e, idx, h(val)),
            "rs1 = %d (phan tu [%d][%d]%s), rs2 = 0x%08X" % (idx, (idx & 15) // 4, (idx & 15) % 4, note, val))
        t.S("exp_rf[%s][%d][%d] = %s;" % (REGN[md], (idx & 15) // 4, (idx & 15) % 4, h(val)),
            "chi phan tu idx bi ghi")
        finish(t, wb=(0, 0, "32'h0"))

    def fill_all():
        for r in range(8):
            t.S("rf_fill_rand(%s, seed);" % REGN[r], "%s ngau nhien" % REGA[r])

    t.begin_case("01", "normal", "ghi 0x12345678 vao phan tu 0 cua tr0")
    t.S("set_tile(4, 4, 16);", "cau hinh"); fill_all(); run(0, 0, 0x12345678); t.end_case()
    t.begin_case("02", "normal", "ghi vao phan tu 9 ([2][1]) cua acc2")
    run(6, 9, 0xCAFEBABE); t.end_case()
    t.begin_case("03", "normal", "ghi vao phan tu 6 ([1][2]) cua tr1")
    run(1, 6, 0x00000042); t.end_case()
    t.begin_case("04", "edge", "phan tu cuoi idx = 15 ([3][3]) cua acc3, gia tri 0xFFFFFFFF")
    run(7, 15, 0xFFFFFFFF); t.end_case()
    t.begin_case("05", "edge", "ghi gia tri 0 de xoa 1 phan tu cua tr3")
    run(3, 5, 0x0); t.end_case()
    t.begin_case("06", "edge", "tile config M=1 N=1 khong anh huong: ghi phan tu 14 ([3][2]) cua acc0")
    t.S("set_tile(1, 1, 1);", "M = N = K = 1"); run(4, 14, 0x80000000); t.end_case()
    t.begin_case("07", "edge", "idx = 18 vuot 16 phan tu -> dac ta lay 4 bit thap = 2 ([0][2])")
    run(5, 18, 0x5A5A5A5A, " theo dac ta"); t.end_case()
    return t


def gen_mdupw():
    t = misc_tb("mdupw.m.x", "mdupw.m.x md, rs2", ["md[i][j] = x[rs2] voi moi i, j (nhan ban 1 so 32-bit ra ca thanh ghi)"],
                ["func4=0011 | uop=11 | 0 | rs2 | 00000 | func3=000 | d_size=10 | md | 0101011"])
    RS2 = 14

    def run(md, val, legal=True, raw=None):
        e = raw if raw else "enc_mdupw_m_x(%s, 5'd%d)" % (REGN[md], RS2)
        t.S('run_insn("mdupw.m.x %s, x%d", %s, 0, %s);' % (REGA[md], RS2, e, h(val)), "rs2(x%d) = 0x%08X" % (RS2, val))
        if legal:
            t.S("rf_fill_exp(%s, %s);" % (REGN[md], h(val)), "mong doi: ca 16 word = rs2")
        finish(t, legal, wb=(0, 0, "32'h0") if legal else None)

    t.helpers.append("""    // Dat gia tri mong doi cho ca thanh ghi (chi reference, khong ghi DUT)
    task automatic rf_fill_exp(input logic [2:0] id, input logic [31:0] v);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) exp_rf[id][i][j] = v;
    endtask""")

    def fill_all():
        for r in range(8):
            t.S("rf_fill_rand(%s, seed);" % REGN[r], "%s ngau nhien" % REGA[r])

    t.begin_case("01", "normal", "tr1 = 0x12345678 o moi phan tu")
    t.S("set_tile(4, 4, 16);", "cau hinh"); fill_all(); run(1, 0x12345678); t.end_case()
    t.begin_case("02", "normal", "acc0 = 0xDEADBEEF o moi phan tu")
    run(4, 0xDEADBEEF); t.end_case()
    t.begin_case("03", "edge", "gia tri 0xFFFFFFFF vao acc3")
    run(7, 0xFFFFFFFF); t.end_case()
    t.begin_case("04", "edge", "gia tri 0 vao tr3 (tuong duong mzero)")
    run(3, 0); t.end_case()
    t.begin_case("05", "edge", "tile config M=1 N=1 khong anh huong: van ghi ca 16 word cua tr0")
    t.S("set_tile(1, 1, 1);", "M = N = K = 1"); run(0, 0x80000001); t.end_case()
    t.begin_case("06", "edge", "mdupb.m.x (d_size = 00, ban 8-bit) chua ho tro -> phai tu choi")
    fill_all()
    run(2, 0x000000AB, legal=False,
        raw="{4'b0011, 2'b11, 1'b0, 5'd%d, 5'd0, 3'b000, 2'b00, TR2, OPC_MATRIX}" % RS2)
    t.end_case()
    return t


# ---------------------------------------------------------------------------
def gen_slide(name, func4, is_row, is_down):
    if is_row:
        what = "hang"
        sem = ("md[i][:] = ms1[i+imm][:] neu i+imm < 4, nguoc lai 0" if is_down
               else "md[i][:] = ms1[i-imm][:] neu i >= imm, nguoc lai 0")
        ss = "00"
    else:
        what = "cot (phan tu 32-bit)"
        sem = ("md[:][j] = ms1[:][j+imm] neu j+imm < 4, nguoc lai 0" if is_down
               else "md[:][j] = ms1[:][j-imm] neu j >= imm, nguoc lai 0")
        ss = "10"
    t = misc_tb(name, "%s md, ms1, imm3" % name,
                [sem, "Chi log2(4) = 2 bit thap cua imm3 duoc dung (dac ta); md, ms1 cung loai (tile/acc)"],
                ["func4=%s | uop=11 | imm3 | 000 | s_size=%s | ms1 | func3=000 | d_size=%s | md | 0101011"
                 % (format(func4, "04b"), ss, ss)])
    src = ("pre_rf[ms1][i + s][j]" if is_down else "pre_rf[ms1][i - s][j]") if is_row else \
          ("pre_rf[ms1][i][j + s]" if is_down else "pre_rf[ms1][i][j - s]")
    idx = "i" if is_row else "j"
    cond = ("(%s + s < 4)" % idx) if is_down else ("(%s >= s)" % idx)
    shift = "s" if is_down else "-s"
    isrow = 1 if is_row else 0
    t.helpers.append(f"""    // Ket qua mong doi (dung gia tri TRUOC lenh -> dung ca khi md = ms1)
    task automatic expect_slide(input logic [2:0] md, input logic [2:0] ms1, input int imm);
        int s;
        s = imm % 4;                          // dac ta: chi dung 2 bit thap cua imm3
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                exp_rf[md][i][j] = {cond} ? {src} : 32'h0;
        dbg_mode = DBG_SLIDE; dbg_ms1 = ms1; dbg_md = md;        // in vi tri nguon khi FAIL
        dbg_row = {shift}; dbg_k = {isrow};
    endtask""")

    def run(md, ms1, imm, legal=True, note=""):
        e = "enc_raw(4'b%s, 2'b11, 3'd%d, 3'd0, 2'b%s, %s, 3'b000, 2'b%s, %s)" % (
            format(func4, "04b"), imm, ss, REGN[ms1], ss, REGN[md])
        t.S('run_insn("%s %s, %s, %d", %s, 0, 0);' % (name, REGA[md], REGA[ms1], imm, e), "phat lenh%s" % note)
        if legal:
            t.S("expect_slide(%s, %s, %d);" % (REGN[md], REGN[ms1], imm), "tinh ket qua mong doi")
        finish(t, legal)

    def fill_all():
        for r in range(8):
            t.S("rf_fill_rand(%s, seed);" % REGN[r], "%s ngau nhien" % REGA[r])

    t.begin_case("01", "normal", "dich 1 %s: tr1 <- tr0" % what)
    t.S("set_tile(4, 4, 16);", "cau hinh"); fill_all(); run(1, 0, 1); t.end_case()
    t.begin_case("02", "normal", "dich 2 %s: acc1 <- acc0" % what)
    fill_all(); run(5, 4, 2); t.end_case()
    t.begin_case("03", "normal", "dich 3 %s: tr3 <- tr2" % what)
    fill_all(); run(3, 2, 3); t.end_case()
    t.begin_case("04", "edge", "imm = 0: md = ms1 (sao chep nguyen)")
    fill_all(); run(6, 7, 0); t.end_case()
    t.begin_case("05", "edge", "md = ms1 (tr2 dich tai cho 1 %s)" % what)
    fill_all(); run(2, 2, 1); t.end_case()
    t.begin_case("06", "edge", "tile config M=1 N=1 khong anh huong: dich ca thanh ghi acc2 <- acc3, imm=1")
    t.S("set_tile(1, 1, 1);", "M = N = K = 1"); fill_all(); run(6, 7, 1); t.end_case()
    t.begin_case("07", "edge", "imm = 5 -> dac ta chi dung 2 bit thap -> dich 1 %s" % what)
    t.S("set_tile(4, 4, 16);", "cau hinh"); fill_all(); run(0, 1, 5, note=" (imm3 = 101)"); t.end_case()
    t.begin_case("08", "edge", "md la tile, ms1 la acc (khac loai) -> encoding khong hop le, phai tu choi")
    fill_all(); run(1, 4, 1, legal=False); t.end_case()
    return t


# ---------------------------------------------------------------------------
CFG = {
    # name: (func4, use_rs1, csr name, max)
    "msettilemi": (0b0010, 0, "mtilem", 4), "msettilem": (0b0010, 1, "mtilem", 4),
    "msettileni": (0b0011, 0, "mtilen", 4), "msettilen": (0b0011, 1, "mtilen", 4),
    "msettileki": (0b0001, 0, "mtilek", 16), "msettilek": (0b0001, 1, "mtilek", 16),
}

def gen_cfg(name):
    f4, use_rs1, csr, mx = CFG[name]
    syntax = "%s %s" % (name, "rs1" if use_rs1 else "uimm10")
    t = TB(name, "Configuration", syntax,
           ["%s = %s; giu nguyen gia tri, lenh su dung tile kiem tra gioi han" % (csr, "x[rs1]" if use_rs1 else "uimm10"),
            "Cac CSR tile khac + regfile khong doi; khong ghi nguoc GPR (truong rd = 0)"],
           ["func4=%s | uop=00 | ctrl=%d | %s | func3=000 | 00000 | 0101011"
            % (format(f4, "04b"), use_rs1, "00000 | rs1" if use_rs1 else "uimm10[9:0]")],
           ["CSR doc qua cong debug_mtilem/mtilen/mtilek cua matrix_core_v2."])
    RS1 = 6
    vals = ([3, mx, 1, 0, mx + 1, 0xFFFFFFFF, 0x80000000, 0x00010002] if use_rs1
            else [mx, 2, 1, 0, mx + 1, 1023, 7 if mx == 4 else 15])
    descs = {0: ("normal", "gia tri hop le"), 1: ("normal", "gia tri lon nhat hop le"),
             2: ("normal", "gia tri 1"), 3: ("edge", "gia tri 0 (tile rong)")}

    for idx, v in enumerate(vals):
        cid = "%02d" % (idx + 1)
        exp = v
        if idx in descs:
            kind, d = descs[idx]
        else:
            kind, d = "edge", "vuot kich thuoc tinh toan -> CSR giu nguyen %d" % v
        if not use_rs1 and v == 1023:
            d = "uimm10 lon nhat (1023) -> CSR giu nguyen 1023"
        if use_rs1 and v >= 0x80000000:
            d = "rs1 = 0x%08X -> CSR giu du 32 bit khong dau" % v
        if use_rs1 and v == 0x00010002:
            d = "rs1 = 0x00010002: CSR giu nguyen 65538, khong cat bit"
        if idx == 6 and not use_rs1:
            kind, d = "normal", "gia tri %d" % v
        t.begin_case(cid, kind, "%s = %d (0x%X): %s" % ("rs1" if use_rs1 else "imm", v, v, d))
        if idx == 0:
            t.S("set_tile(2, 3, 5);", "trang thai ban dau: M=2 N=3 K=5 (de thay CSR khac khong doi)")
            for r in (0, 5):
                t.S("rf_fill_rand(%s, seed);" % REGN[r], "du lieu thanh ghi (phai giu nguyen)")
        if use_rs1:
            e = "enc_cfg(4'b%s, 1'b1, 10'd0, 5'd%d)" % (format(f4, "04b"), RS1)
            t.S('run_insn("%s x%d", %s, %s, 0);' % (name, RS1, e, h(v)), "rs1(x%d) = %d" % (RS1, v if v < 0x80000000 else v))
        else:
            e = "enc_cfg(4'b%s, 1'b0, 10'd%d, 5'd0)" % (format(f4, "04b"), v)
            t.S('run_insn("%s %d", %s, 0, 0);' % (name, v, e), "uimm10 = %d" % v)
        t.S("exp_%s = %s;" % (csr, h(exp)), "%s mong doi = %d" % (csr, v))
        t.S("expect_accept(1);", "lenh phai hoan thanh")
        t.S("check_tile_csr();", "so sanh mtilem/mtilen/mtilek")
        t.S("check_wb(1'b0, 5'd0, 32'h0);", "khong duoc ghi GPR")
        t.S("check_all_regs();", "regfile khong doi")
        t.end_case()
    return t


def gen_mrelease():
    t = TB("mrelease", "Configuration", "mrelease",
           ["Bao hieu du lieu thanh ghi ma tran co the bo (dat mstatus.MS = initial).",
            "RTL hien chua co mstatus.MS -> lenh phai hoan thanh, KHONG thay doi CSR tile/regfile/GPR"],
           ["func4=0000 | uop=00 | 0 | 0000000000 | func3=000 | 00000 | 0101011"])
    E = "enc_cfg(4'b0000, 1'b0, 10'd0, 5'd0)"

    def run():
        t.S('run_insn("mrelease", %s, 0, 0);' % E, "phat lenh")
        t.S("expect_accept(1);", "lenh phai hoan thanh")
        t.S("check_tile_csr();", "CSR tile khong doi")
        t.S("check_wb(1'b0, 5'd0, 32'h0);", "khong ghi GPR")
        t.S("check_all_regs();", "regfile khong doi")

    t.begin_case("01", "normal", "ngay sau reset (CSR = 0, regfile = 0)")
    run(); t.end_case()
    t.begin_case("02", "normal", "sau khi cau hinh M=3 N=2 K=7 va nap du lieu: khong gi thay doi")
    t.S("set_tile(3, 2, 7);", "cau hinh tile")
    for r in range(8):
        t.S("rf_fill_rand(%s, seed);" % REGN[r], "%s ngau nhien" % REGA[r])
    run(); t.end_case()
    t.begin_case("03", "edge", "2 lenh mrelease lien tiep (lenh thu 2)")
    run(); t.end_case()
    t.begin_case("04", "edge", "mrelease voi rs1 = 0xFFFFFFFF tren bus (khong duoc dung toi rs1)")
    t.S('run_insn("mrelease (rs1 bus = -1)", %s, 32\'hFFFF_FFFF, 32\'hFFFF_FFFF);' % E, "rs1/rs2 rac")
    t.S("expect_accept(1);", "lenh phai hoan thanh")
    t.S("check_tile_csr();", "CSR tile khong doi")
    t.S("check_wb(1'b0, 5'd0, 32'h0);", "khong ghi GPR")
    t.S("check_all_regs();", "regfile khong doi")
    t.end_case()
    return t


def generate():
    out = []
    ts = [gen_mzero(), gen_mmov_mm(), gen_mmovw_x_m(), gen_mmovw_m_x(), gen_mdupw(),
          gen_slide("mrslidedown", 0b0101, True, True), gen_slide("mrslideup", 0b0110, True, False),
          gen_slide("mcslidedown.w", 0b0111, False, True), gen_slide("mcslideup.w", 0b1000, False, False),
          gen_mrelease()] + [gen_cfg(n) for n in CFG]
    for t in ts:
        out.append(write_tb(t.instr, t.render()))
    return out

if __name__ == "__main__":
    for p in generate():
        print(p)
