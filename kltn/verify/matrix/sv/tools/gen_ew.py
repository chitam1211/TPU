# Generators: integer element-wise (22 lenh) + FP32 element-wise (5 lenh)
from gen_common import *

INT_MAX, INT_MIN = 0x7FFFFFFF, 0x80000000

EW_INT_OPS = [
    # name, func4, text, is_shift
    ("madd",  0b0000, "md[i][j] = ms2[i][j] + ms1[i][j]   (32-bit, tran so -> wrap)", False),
    ("msub",  0b0001, "md[i][j] = ms1[i][j] - ms2[i][j]   (32-bit, tran so -> wrap; proposal: src1 - src2)", False),
    ("mmul",  0b0010, "md[i][j] = low32(ms2[i][j] * ms1[i][j])", False),
    ("mmulh", 0b0011, "md[i][j] = high32(ms2[i][j] * ms1[i][j]) (nhan co dau 64-bit)", False),
    ("mmax",  0b0100, "md[i][j] = max_signed(ms2[i][j], ms1[i][j])", False),
    ("mumax", 0b0101, "md[i][j] = max_unsigned(ms2[i][j], ms1[i][j])", False),
    ("mmin",  0b0110, "md[i][j] = min_signed(ms2[i][j], ms1[i][j])", False),
    ("mumin", 0b0111, "md[i][j] = min_unsigned(ms2[i][j], ms1[i][j])", False),
    ("msrl",  0b1000, "md[i][j] = ms2[i][j] >> ms1[i][j][4:0]   (dich phai logic)", True),
    ("msll",  0b1001, "md[i][j] = ms2[i][j] << ms1[i][j][4:0]   (dich trai)", True),
    ("msra",  0b1010, "md[i][j] = ms2[i][j] >>> ms1[i][j][4:0]  (dich phai so hoc)", True),
]

# Du lieu "de doc" (normal)
NORMAL_MS2 = [[10, 20, 30, 40], [-5, -15, 25, 35], [1000, -2000, 3000, -4000], [7, 0, -1, 123456]]
NORMAL_MS1 = [[1, 2, 3, 4], [5, -6, 7, -8], [100, 200, -300, 400], [-7, 9, 1, -654321]]
SHIFT_MS2 = [[0x80000000, 0x12345678, 0xFFFFFFFF, 0x7FFFFFFF], [0xF0F0F0F0, 1, 0x0000FFFF, 0xFFFF0000],
             [0x80000001, 0xDEADBEEF, 0x00000100, 0x40000000], [0xC0000000, 0x0F0F0F0F, 3, 0x87654321]]
SHIFT_MS1 = [[0, 1, 2, 3], [4, 5, 8, 16], [31, 1, 7, 12], [3, 30, 0, 15]]
# Du lieu bien (edge)
EDGE_MS2 = [[INT_MAX, INT_MIN, 0xFFFFFFFF, 0], [INT_MAX, INT_MIN, 0xFFFFFFFF, 0],
            [1, 0xFFFFFFFE, INT_MAX, INT_MIN], [0x7FFFFFFE, 0x80000001, 0x0000FFFF, 0xFFFF0000]]
EDGE_MS1 = [[1, 0xFFFFFFFF, 1, 0xFFFFFFFF], [INT_MAX, INT_MIN, INT_MIN, INT_MAX],
            [INT_MIN, INT_MAX, 0xFFFFFFFF, INT_MIN], [2, 0xFFFFFFFE, 0x00010000, 0x00010000]]
EDGE_SH_MS2 = [[0x80000000, 0x80000000, 0x80000000, 0x80000000], [0xFFFFFFFF, 0x7FFFFFFF, 0x80000001, 0x12345678],
               [1, 0xFFFFFFFF, 0x80000000, 0xA5A5A5A5], [0x7FFFFFFF, 0xFFFFFFFF, 0x00000001, 0xCAFEBABE]]
EDGE_SH_MS1 = [[0, 31, 32, 33], [63, 0xFFFFFFFF, 0x80000000, 0x7FFFFFE1],
               [1, 16, 31, 0], [0x20, 0x3F, 0xFFFFFFE0, 5]]

def ew_int_helpers(func4):
    return f"""    localparam logic [3:0] FUNC4 = 4'b{func4:04b};      // truong func4 cua lenh dang kiem tra

    // ------------------------------------------------------------------
    // Tinh ket qua mong doi tu trang thai TRUOC lenh (pre_rf):
    //   md[i][j] = ms2[i][j] OP a ; a = ms1[i][j] (dang .mm, vrow < 0)
    //                                  a = ms1[vrow][j] (dang .mv.i)
    // Chi phan tu trong tile mtilem x mtilen duoc ghi; phan tu ngoai tile
    // la "agnostic" theo dac ta -> danh dau care = 0 (khong so sanh).
    // ------------------------------------------------------------------
    task automatic expect_ew(input logic [2:0] md, input logic [2:0] ms2,
                             input logic [2:0] ms1, input int vrow);
        logic [31:0] a;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                if (i < exp_mtilem && j < exp_mtilen) begin
                    a = (vrow < 0) ? pre_rf[ms1][i][j] : pre_rf[ms1][vrow][j];
                    exp_rf[md][i][j] = ref_ew_int(FUNC4, a, pre_rf[ms2][i][j]);
                end else begin
                    care_rf[md][i][j] = 32'h0;     // ngoai tile -> agnostic
                end
            end
        dbg_mode = (vrow < 0) ? DBG_EW_MM : DBG_EW_MV;  // in toan hang khi FAIL
        dbg_md = md; dbg_ms1 = ms1; dbg_ms2 = ms2; dbg_row = vrow;
    endtask"""


def gen_ew_int(op, func4, text, is_shift, form):
    instr = "%s.w.%s" % (op, "mm" if form == "mm" else "mv.i")
    mm = form == "mm"
    if mm:
        syntax = "%s md, ms2, ms1" % instr
        sem = [text, "md, ms1, ms2 la thanh ghi tich luy (acc); chi xet tile mtilem x mtilen"]
        enc = ["func4=%s | uop=01 | imm3=111 | ms2 | s_size=10 | ms1 | func3=001 | d_size=10 | md | 0101011" % format(func4, "04b")]
    else:
        syntax = "%s md, ms2, ms1[imm3]" % instr
        sem = [text.replace("ms1[i][j]", "ms1[imm3][j]"),
               "ms1[imm3] = 1 hang vector (imm3 = 0..3); chi xet tile mtilem x mtilen"]
        enc = ["func4=%s | uop=01 | imm3=hang | ms2 | s_size=10 | ms1 | func3=001 | d_size=10 | md | 0101011" % format(func4, "04b")]
    t = TB(instr, "Element-wise integer (.w = 32-bit)", syntax, sem, enc,
           ["Bao hoa: xmsaten = 0 (RTL chua co duong ghi CSR) -> ket qua wrap-around."])
    t.helpers.append(ew_int_helpers(func4))

    def enc_str(md, ms2, ms1, ctrl):
        return "enc_ew(FUNC4, 2'b01, 3'd%d, %s, %s, %s)" % (ctrl, REGN[ms2], REGN[ms1], REGN[md])

    def asm(md, ms2, ms1, row):
        if mm:
            return "%s %s, %s, %s" % (instr, REGA[md], REGA[ms2], REGA[ms1])
        return "%s %s, %s, %s[%d]" % (instr, REGA[md], REGA[ms2], REGA[ms1], row)

    def run(md, ms2, ms1, row=None, legal=True, ctrl=None, raw=None, shape_illegal=False):
        if ctrl is None:
            ctrl = 7 if mm else row
        e = raw if raw else enc_str(md, ms2, ms1, ctrl)
        t.S('run_insn("%s", %s, 0, 0);' % (asm(md, ms2, ms1, ctrl if not mm else 0), e),
            "phat lenh (rs1/rs2 khong dung)")
        if shape_illegal:
            t.S("expect_accept(1);", "encoding hop le, hoan thanh voi co illegal")
            t.S('check_val("ew_illegal", 32\'d1, {31\'b0, dut.ew_illegal});', "tile vuot gioi han -> illegal")
            t.S('logln("    expected: illegal=1; khong ghi md, 8 thanh ghi giu nguyen");', "proposal 5.5.1")
        elif legal:
            t.S("expect_ew(%s, %s, %s, %d);" % (REGN[md], REGN[ms2], REGN[ms1], -1 if mm else row),
                "tinh ket qua mong doi tu gia tri truoc lenh")
            t.S("expect_accept(1);", "lenh phai duoc chap nhan + hoan thanh")
        else:
            t.S("expect_accept(0);", "encoding khong hop le -> phai bi tu choi")
        t.S("check_all_regs();", "so sanh 8 thanh ghi voi reference")

    def tile(m, n, why=""):
        t.S("set_tile(%d, %d, 4);" % (m, n), "mtilem = %d, mtilen = %d%s" % (m, n, why))

    ms2v = SHIFT_MS2 if is_shift else NORMAL_MS2
    ms1v = SHIFT_MS1 if is_shift else NORMAL_MS1
    e2 = EDGE_SH_MS2 if is_shift else EDGE_MS2
    e1 = EDGE_SH_MS1 if is_shift else EDGE_MS1
    u = lambda m: [[u32(x) for x in r] for r in m]

    # 01 normal random
    t.begin_case("01", "normal", "tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien" + ("" if mm else ", vector hang 0"))
    tile(4, 4)
    t.S("rf_fill_rand(ACC1, seed);", "ms2 = acc1 <- 16 word ngau nhien")
    t.S("rf_fill_rand(ACC2, seed);", "ms1 = acc2 <- 16 word ngau nhien")
    t.S("rf_fill_rand(ACC0, seed);", "md  = acc0 <- gia tri cu (se bi ghi de)")
    run(4, 5, 6, 0)
    t.end_case()

    # 02 normal readable
    t.begin_case("02", "normal", "tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0" + ("" if mm else ", vector hang 2"))
    tile(4, 4)
    t.set_matrix(6, u(ms2v), label="ms2")
    t.set_matrix(4, u(ms1v), label="ms1" + ("" if mm else " (chi hang 2 duoc dung)"))
    run(7, 6, 4, 2)
    t.end_case()

    # 03 partial tile
    if mm:
        t.begin_case("03", "normal", "tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic")
        tile(3, 2)
        t.S("rf_fill_rand(ACC1, seed);", "ms2 = acc1")
        t.S("rf_fill_rand(ACC2, seed);", "ms1 = acc2")
        t.S("rf_fill_rand(ACC3, seed);", "md  = acc3 (gia tri cu)")
        run(7, 5, 6)
    else:
        t.begin_case("03", "normal", "tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)")
        tile(2, 3)
        t.S("rf_fill_rand(ACC1, seed);", "ms2 = acc1")
        t.S("rf_fill_rand(ACC2, seed);", "ms1 = acc2 (dung hang 3)")
        t.S("rf_fill_rand(ACC3, seed);", "md  = acc3 (gia tri cu)")
        run(7, 5, 6, 3)
    t.end_case()

    # 04 edge values
    t.begin_case("04", "edge", ("gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000" if is_shift
                                else "gia tri bien: INT32_MAX/MIN, -1, 0, tran so") + ("" if mm else ", vector hang 1"))
    tile(4, 4)
    if mm:
        t.set_matrix(5, u(e2), label="ms2")
        t.set_matrix(6, u(e1), label="ms1")
        run(4, 5, 6)
    else:
        # vector row 1 holds the edge values row; other rows edge too
        t.set_matrix(5, u(e2), label="ms2")
        t.set_matrix(6, u(e1), label="ms1 (chi hang 1 duoc dung)")
        run(4, 5, 6, 1)
    t.end_case()

    if not mm:
        t.begin_case("05", "edge", "vector la hang 3 cua ms1, cac gia tri bien")
        tile(4, 4)
        t.set_matrix(5, u(e2), label="ms2")
        t.set_matrix(6, u(e1), label="ms1 (chi hang 3 duoc dung)")
        run(4, 5, 6, 3)
        t.end_case()

    nxt = 5 if mm else 6
    # aliasing md = ms2
    t.begin_case("%02d" % nxt, "edge", "trung thanh ghi md = ms2 (ghi de len chinh nguon)")
    tile(4, 4)
    t.S("rf_fill_rand(ACC1, seed);", "ms2 = md = acc1")
    t.S("rf_fill_rand(ACC2, seed);", "ms1 = acc2")
    run(5, 5, 6, 0)
    t.end_case(); nxt += 1

    # aliasing md = ms1 (vector source overwritten)
    if mm:
        t.begin_case("%02d" % nxt, "edge", "trung thanh ghi md = ms1 = ms2 (ca 3 la acc2)")
        tile(4, 4)
        t.S("rf_fill_rand(ACC2, seed);", "md = ms1 = ms2 = acc2")
        run(6, 6, 6)
    else:
        t.begin_case("%02d" % nxt, "edge", "trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu)")
        tile(4, 4)
        t.S("rf_fill_rand(ACC1, seed);", "ms2 = acc1")
        t.S("rf_fill_rand(ACC2, seed);", "ms1 = md = acc2")
        run(6, 5, 6, 1)
    t.end_case(); nxt += 1

    # single element
    t.begin_case("%02d" % nxt, "edge", "tile 1x1 (chi phan tu [0][0])")
    tile(1, 1)
    t.S("rf_fill_rand(ACC0, seed);", "ms2 = acc0")
    t.S("rf_fill_rand(ACC3, seed);", "ms1 = acc3")
    t.S("rf_fill_rand(ACC1, seed);", "md  = acc1 (gia tri cu)")
    run(5, 4, 7, 2)
    t.end_case(); nxt += 1

    # empty tile
    t.begin_case("%02d" % nxt, "edge", "tile rong mtilem = 0: khong phan tu nao trong tile, lenh van phai hoan thanh")
    tile(0, 4)
    t.S("rf_fill_rand(ACC1, seed);", "ms2 = acc1")
    t.S("rf_fill_rand(ACC2, seed);", "ms1 = acc2")
    run(4, 5, 6, 0)
    t.end_case(); nxt += 1

    # clamp
    t.begin_case("%02d" % nxt, "edge", "cau hinh vuot gioi han: msettilemi 7, msettileni 9 -> illegal, khong ghi md (proposal 5.5.1)")
    tile(7, 9, " (vuot gioi han 4x4)")
    t.S("rf_fill_rand(ACC3, seed);", "ms2 = acc3")
    t.S("rf_fill_rand(ACC0, seed);", "ms1 = acc0")
    run(5, 7, 4, 0, shape_illegal=True)
    t.end_case(); nxt += 1

    # illegal size
    t.begin_case("%02d" % nxt, "edge", "encoding sai kich thuoc (s_size = d_size = 00, ban .b) -> DUT phai tu choi, khong doi trang thai")
    tile(4, 4)
    t.S("rf_fill_rand(ACC1, seed);", "ms2 = acc1")
    t.S("rf_fill_rand(ACC2, seed);", "ms1 = acc2")
    raw = "enc_raw(FUNC4, 2'b01, 3'd%d, ACC1, 2'b00, ACC2, 3'b001, 2'b00, ACC0)" % (7 if mm else 0)
    run(4, 5, 6, 0, legal=False, raw=raw)
    t.end_case(); nxt += 1

    if not mm:
        t.begin_case("%02d" % nxt, "edge", "imm3 = 4 vuot ROWNUM = 4 -> chi dung log2(ROWNUM) = 2 bit thap -> hang 0")
        tile(4, 4)
        t.S("rf_fill_rand(ACC1, seed);", "ms2 = acc1")
        t.S("rf_fill_rand(ACC2, seed);", "ms1 = acc2 (hang 4 -> hang 0)")
        run(4, 5, 6, 0, ctrl=4)
        t.end_case(); nxt += 1

    return t


# ---------------------------------------------------------------------------
# FP32 element-wise
# ---------------------------------------------------------------------------
FP_OPS = [
    ("mfadd", 0, "md[i][j] = ms2[i][j] + ms1[i][j]   (FP32, RNE)", "ref_fadd(b, a)"),
    ("mfsub", 1, "md[i][j] = ms2[i][j] - ms1[i][j]   (FP32, RNE)", "ref_fsub(b, a)"),
    ("mfmul", 2, "md[i][j] = ms2[i][j] * ms1[i][j]   (FP32, RNE)", "ref_fmul(b, a)"),
    ("mfmax", 3, "md[i][j] = fmax(ms2[i][j], ms1[i][j]) (RISC-V: NaN bi bo qua, -0 < +0)", "ref_fminmax(b, a, 1'b1)"),
    ("mfmin", 4, "md[i][j] = fmin(ms2[i][j], ms1[i][j]) (RISC-V: NaN bi bo qua, -0 < +0)", "ref_fminmax(b, a, 1'b0)"),
]

F = fbits
FP_NORMAL_MS2 = [[F(1), F(2), F(3), F(4)], [F(-1.5), F(0.25), F(10), F(-100)],
                 [F(1000.5), F(-0.125), F(7), F(65536)], [F(3.75), F(-8), F(0.5), F(12345)]]
FP_NORMAL_MS1 = [[F(0.5), F(-2), F(1.5), F(4)], [F(2.5), F(0.75), F(-10), F(0.01)],
                 [F(0.5), F(8), F(-3), F(1024)], [F(-3.75), F(2), F(0.5), F(-1)]]
SNAN = 0x7F800001
FP_SPEC_MS2 = [[0x00000000, 0x80000000, 0x7F800000, 0xFF800000],
               [0x7FC00000, SNAN, F(1.0), F(-1.0)],
               [0x7F7FFFFF, 0xFF7FFFFF, 0x00000001, 0x007FFFFF],
               [0x00800000, F(3.0), 0x80000000, 0x7F800000]]
FP_SPEC_MS1 = [[0x80000000, 0x80000000, 0xFF800000, 0xFF800000],
               [F(1.0), F(1.0), 0x7FC00000, SNAN],
               [0x7F7FFFFF, 0x7F7FFFFF, 0x00000001, 0x80000001],
               [0x80800000, 0x00000000, 0x00000000, 0x00000000]]
FP_ROUND_MS2 = [[F(1.0), F(1.0), 0x7F7FFFFF, 0x00800000],
                [0x00000001, 0x80000001, F(1e30), F(3.0)],
                [F(-1.5), 0x3F800001, F(2.0 ** -75), F(2.0 ** 64)],
                [0x80000000, 0x00000000, 0x00800001, F(1.0)]]
FP_ROUND_MS1 = [[F(2.0 ** -24), F(3 * 2.0 ** -24), 0x7F7FFFFF, 0x80000001],
                [0x00000001, 0x80000001, F(1.0), 0x3EAAAAAB],
                [F(1.5), 0x3F800001, F(2.0 ** -75), F(2.0 ** 64)],
                [0x80000000, 0x80000000, 0x80800000, F(-1.0)]]


def fp_helpers(func4, refexpr):
    return f"""    localparam logic [3:0] FUNC4 = 4'b{func4:04b};      // func4 cua lenh dang kiem tra
    logic [4:0] exp_flags;                             // fflags mong doi (OR tren cac phan tu trong tile)

    // ------------------------------------------------------------------
    // Ket qua mong doi tu trang thai truoc lenh (pre_rf), ref chinh xac
    // trong tb_matrix_pkg (lam tron RNE, NaN -> canonical 0x7FC00000).
    // Phan tu ngoai tile mtilem x mtilen: agnostic (khong so sanh).
    // fflags = {{NV, DZ, OF, UF, NX}} = OR tren tat ca phan tu duoc tinh.
    // ------------------------------------------------------------------
    task automatic expect_fp(input logic [2:0] md, input logic [2:0] ms2, input logic [2:0] ms1);
        logic [31:0] a, b;
        logic [36:0] r;
        exp_flags = 5'b0;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                if (i < exp_mtilem && j < exp_mtilen) begin
                    a = pre_rf[ms1][i][j];               // toan hang ms1
                    b = pre_rf[ms2][i][j];               // toan hang ms2
                    r = {refexpr};
                    exp_rf[md][i][j] = r[31:0];
                    exp_flags = exp_flags | r[36:32];
                end else begin
                    care_rf[md][i][j] = 32'h0;           // ngoai tile -> agnostic
                end
            end
        dbg_mode = DBG_EW_MM; dbg_md = md; dbg_ms1 = ms1; dbg_ms2 = ms2;
    endtask

    // Nap thanh ghi bang so FP32 ngau nhien (mu trong khoang 2^-8..2^8)
    task automatic rf_fill_fp_rand(input logic [2:0] id);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                seed = lcg_next(seed);
                rf_set(id, i, j, fp_from_rand(seed));
            end
    endtask

    // fflags cua don vi FP element-wise (RTL giu trong u_fp_ew, chua noi CSR xmfflags)
    task automatic check_fflags();
        check_val("fflags {{NV,DZ,OF,UF,NX}}", {{27'b0, exp_flags}}, {{27'b0, dut.fp_ew_fflags}});
    endtask"""


def gen_fp_ew(op, func4, text, refexpr):
    instr = "%s.s.mm" % op
    t = TB(instr, "Element-wise floating-point (FP32, dang matrix-matrix)",
           "%s md, ms2, ms1" % instr, [text, "Lam tron theo xmfrm = RNE (mac dinh); chi xet tile mtilem x mtilen"],
           ["func4=%s | uop=10 | imm3=111 | ms2 | s_size=10 | ms1 | func3=001 | d_size=10 | md | 0101011" % format(func4, "04b")],
           ["fflags kiem tra qua tin hieu noi dut.fp_ew_fflags (NV DZ OF UF NX)."])
    t.helpers.append(fp_helpers(func4, refexpr))

    def run(md, ms2, ms1, legal=True, raw=None, flags=True, shape_illegal=False):
        e = raw if raw else "enc_ew(FUNC4, 2'b10, 3'd7, %s, %s, %s)" % (REGN[ms2], REGN[ms1], REGN[md])
        t.S('run_insn("%s %s, %s, %s", %s, 0, 0);' % (instr, REGA[md], REGA[ms2], REGA[ms1], e), "phat lenh")
        if shape_illegal:
            t.S("expect_accept(1);", "encoding hop le, hoan thanh voi co illegal")
            t.S('check_val("fp_ew_illegal", 32\'d1, {31\'b0, dut.fp_ew_illegal});', "tile vuot gioi han -> illegal")
            t.S("check_all_regs();", "khong ghi md, 8 thanh ghi giu nguyen")
            t.S("check_fflags();", "fflags = 0")
        elif legal:
            t.S("expect_fp(%s, %s, %s);" % (REGN[md], REGN[ms2], REGN[ms1]), "tinh ket qua + fflags mong doi")
            t.S("expect_accept(1);", "lenh phai duoc chap nhan + hoan thanh")
            t.S("check_all_regs();", "so sanh 8 thanh ghi")
            if flags:
                t.S("check_fflags();", "so sanh fflags")
        else:
            t.S("expect_accept(0);", "encoding khong ho tro -> phai bi tu choi")
            t.S("check_all_regs();", "trang thai khong doi")

    def tile(m, n, why=""):
        t.S("set_tile(%d, %d, 4);" % (m, n), "mtilem = %d, mtilen = %d%s" % (m, n, why))

    t.begin_case("01", "normal", "tile 4x4, so FP32 de doc (ket qua chinh xac hoac lam tron nhe)")
    tile(4, 4)
    t.set_matrix(5, FP_NORMAL_MS2, "fp", "ms2")
    t.set_matrix(6, FP_NORMAL_MS1, "fp", "ms1")
    run(4, 5, 6)
    t.end_case()

    t.begin_case("02", "normal", "tile 4x4, so FP32 ngau nhien (kiem tra lam tron RNE)")
    tile(4, 4)
    t.S("rf_fill_fp_rand(ACC2);", "ms2 = acc2 ngau nhien")
    t.S("rf_fill_fp_rand(ACC3);", "ms1 = acc3 ngau nhien")
    run(5, 6, 7)
    t.end_case()

    t.begin_case("03", "normal", "tile chua day M=2 N=3, so ngau nhien; ngoai tile agnostic")
    tile(2, 3)
    t.S("rf_fill_fp_rand(ACC1);", "ms2 = acc1")
    t.S("rf_fill_fp_rand(ACC2);", "ms1 = acc2")
    t.S("rf_fill_rand(ACC0, seed);", "md = acc0 (gia tri cu)")
    run(4, 5, 6)
    t.end_case()

    t.begin_case("04", "edge", "gia tri dac biet: +-0, +-inf, qNaN, sNaN, FLT_MAX, subnormal (kiem tra NaN canonical + co NV/OF)")
    tile(4, 4)
    t.set_matrix(5, FP_SPEC_MS2, "fp", "ms2")
    t.set_matrix(6, FP_SPEC_MS1, "fp", "ms1")
    run(4, 5, 6)
    t.end_case()

    t.begin_case("05", "edge", "lam tron hoa (tie-to-even), tran so, underflow ve subnormal/0, triet tieu -> +0")
    tile(4, 4)
    t.set_matrix(5, FP_ROUND_MS2, "fp", "ms2")
    t.set_matrix(6, FP_ROUND_MS1, "fp", "ms1")
    run(7, 5, 6)
    t.end_case()

    t.begin_case("06", "edge", "trung thanh ghi md = ms1 = ms2 (acc3 OP acc3)")
    tile(4, 4)
    t.S("rf_fill_fp_rand(ACC3);", "md = ms1 = ms2 = acc3")
    run(7, 7, 7)
    t.end_case()

    t.begin_case("07", "edge", "tile rong mtilem = 0: khong tinh phan tu nao, fflags = 0")
    tile(0, 4)
    t.S("rf_fill_fp_rand(ACC1);", "ms2 = acc1")
    t.S("rf_fill_fp_rand(ACC2);", "ms1 = acc2")
    run(4, 5, 6)
    t.end_case()

    t.begin_case("08", "edge", "cau hinh vuot gioi han msettilemi 6 / msettileni 5 -> illegal, khong ghi md (proposal 5.5.2)")
    tile(6, 5, " (vuot gioi han 4x4)")
    t.S("rf_fill_fp_rand(ACC1);", "ms2 = acc1")
    t.S("rf_fill_fp_rand(ACC2);", "ms1 = acc2")
    t.S("exp_flags = 5'b0;", "lenh illegal khong bao co")
    run(4, 5, 6, shape_illegal=True)
    t.end_case()

    t.begin_case("09", "edge", "dang .mv.i (imm3 = 0) cua lenh FP chua duoc ho tro -> DUT phai tu choi")
    tile(4, 4)
    t.S("rf_fill_fp_rand(ACC1);", "ms2 = acc1")
    t.S("rf_fill_fp_rand(ACC2);", "ms1 = acc2")
    run(4, 5, 6, legal=False, raw="enc_ew(FUNC4, 2'b10, 3'd0, ACC1, ACC2, ACC0)")
    t.end_case()

    t.begin_case("10", "edge", "do rong FP16 (s_size = d_size = 01, ban .h) chua ho tro -> DUT phai tu choi")
    tile(4, 4)
    run(4, 5, 6, legal=False, raw="enc_raw(FUNC4, 2'b10, 3'd7, ACC1, 2'b01, ACC2, 3'b001, 2'b01, ACC0)")
    t.end_case()
    return t


def generate():
    out = []
    for op, f4, text, sh in EW_INT_OPS:
        for form in ("mm", "mv"):
            t = gen_ew_int(op, f4, text, sh, form)
            out.append(write_tb(t.instr, t.render()))
    for op, f4, text, ref in FP_OPS:
        t = gen_fp_ew(op, f4, text, ref)
        out.append(write_tb(t.instr, t.render()))
    return out

if __name__ == "__main__":
    for p in generate():
        print(p)
