# Generators: integer matmul (4 lenh) + FP32 matmul mfmacc.s
from gen_common import *

INT_MAC = [
    # name, size_sup, A unsigned, B unsigned
    ("mmaccu.w.b", 0b000, 1, 1),
    ("mmaccus.w.b", 0b001, 1, 0),
    ("mmaccsu.w.b", 0b010, 0, 1),
    ("mmacc.w.b", 0b011, 0, 0),
]

def pack(bs):
    v = 0
    for i, b in enumerate(bs):
        v |= (b & 0xFF) << (8 * i)
    return v

def bytes_note(v, uns):
    bs = [(v >> (8 * i)) & 0xFF for i in range(4)]
    if uns:
        return "byte0..3 = " + ", ".join(str(b) for b in bs)
    return "byte0..3 = " + ", ".join(str(b - 256 if b > 127 else b) for b in bs)


def int_mac_helpers(ss, au, bu):
    return f"""    localparam logic [2:0] SIZE_SUP = 3'b{ss:03b};   // chon bien the: 000 u*u, 001 u*s, 010 s*u, 011 s*s
    localparam bit A_UNS = 1'b{au};                     // phan tu A (ms1) khong dau?
    localparam bit B_UNS = 1'b{bu};                     // phan tu B (ms2) khong dau?

    integer mac_write_count = 0;
    integer mac_writes_before;
    always @(posedge clk)
        if (resetn && dut.mac_reg_we) mac_write_count <= mac_write_count + 1;

    // ------------------------------------------------------------------
    // Ket qua mong doi (tu pre_rf):
    //   C[i][j] = C[i][j] + sum_{{k<K}} A[i][k] * B[j][k]   (32-bit, wrap)
    //   A = ms1 (tile): byte k cua hang i  -> word k/4, byte k%4
    //   B = ms2 (tile, luu dang chuyen vi): byte k cua hang j
    //   C = md (acc): word [i][j]. Ngoai tile M x N: agnostic.
    // ------------------------------------------------------------------
    task automatic expect_mac(input logic [2:0] md, input logic [2:0] ms1, input logic [2:0] ms2);
        logic [31:0] acc;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                if (i < exp_mtilem && j < exp_mtilen) begin
                    acc = pre_rf[md][i][j];
                    for (int k = 0; k < exp_mtilek; k++)
                        acc = acc + ext8(pre_rf[ms1][i][k / 4], k % 4, A_UNS) *
                                    ext8(pre_rf[ms2][j][k / 4], k % 4, B_UNS);
                    exp_rf[md][i][j] = acc;
                end else begin
                    care_rf[md][i][j] = 32'h0;
                end
            end
        dbg_mode = DBG_MAC; dbg_md = md; dbg_ms1 = ms1; dbg_ms2 = ms2; dbg_k = exp_mtilek;
    endtask"""


def gen_int_mac(name, ss, au, bu):
    sgn = lambda u: "khong dau (uint8)" if u else "co dau (int8)"
    t = TB(name, "Matrix multiplication integer (int8 -> int32)",
           "%s md, ms2, ms1" % name,
           ["md(acc) += ms1(tile A, MxK) * ms2(tile B luu chuyen vi NxK)^T ; tich luy 32-bit wrap",
            "A: %s, B: %s" % (sgn(au), sgn(bu))],
           ["func4=0001 | uop=10 | size_sup=%s | ms2 | s_size=00 | ms1 | func3=000 | d_size=10 | md | 0101011" % format(ss, "03b")])
    t.helpers.append(int_mac_helpers(ss, au, bu))

    def run(md, ms2, ms1, legal=True, raw=None, shape_illegal=False):
        e = raw if raw else "enc_mma(4'b0001, SIZE_SUP, %s, 2'b00, %s, 2'b10, %s)" % (REGN[ms2], REGN[ms1], REGN[md])
        if shape_illegal:
            t.S("mac_writes_before = mac_write_count;", "dem so lan ghi C cua lenh")
        t.S('run_insn("%s %s, %s, %s", %s, 0, 0);' % (name, REGA[md], REGA[ms2], REGA[ms1], e), "phat lenh")
        if shape_illegal:
            t.S("expect_accept(1);", "encoding hop le, hoan thanh voi co illegal")
            t.S('check_val("int_mac_illegal", 32\'d1, {31\'b0, dut.int_mac_illegal});', "cau hinh vuot gioi han")
            t.S('check_val("MAC write count", 32\'d0, mac_write_count - mac_writes_before);', "khong duoc ghi C")
            t.S('logln("    expected: C giu nguyen C_init; illegal=1; khong ghi C");', "khong tinh phep MAC cho lenh illegal")
        elif legal:
            t.S("expect_mac(%s, %s, %s);" % (REGN[md], REGN[ms1], REGN[ms2]), "tinh C mong doi")
            t.S("expect_accept(1);", "lenh phai duoc chap nhan + hoan thanh")
            t.S('check_val("int_mac_illegal", 32\'d0, {31\'b0, dut.int_mac_illegal});', "lenh hop le")
        else:
            t.S("expect_accept(0);", "encoding khong ho tro -> phai bi tu choi")
        t.S("check_all_regs();", "so sanh 8 thanh ghi")

    def tile(m, n, k, why=""):
        t.S("set_tile(%d, %d, %d);" % (m, n, k),
            "M = %d, N = %d, K = %d%s" % (m, n, k, why))

    t.begin_case("01", "normal", "tile day du M=4 N=4 K=16, A/B/C ngau nhien")
    tile(4, 4, 16)
    t.S("rf_fill_rand(TR0, seed);", "A = tr0 (16 byte moi hang)")
    t.S("rf_fill_rand(TR1, seed);", "B = tr1 (hang j = cot j cua B)")
    t.S("rf_fill_rand(ACC0, seed);", "C = acc0 (gia tri tich luy ban dau)")
    run(4, 1, 0)
    t.end_case()

    t.begin_case("02", "normal", "K=4, gia tri nho de doc, C ban dau = 0; byte ngoai K la rac (phai bi bo qua)")
    tile(4, 4, 4)
    A = [[1, 2, 3, 4], [5, 6, 7, 8], [10, 20, 30, 40], [100, 1, 2, 3]]
    B = [[1, 0, 0, 0], [0, 1, 0, 0], [1, 1, 1, 1], [2, 3, 4, 5]]
    if not au:
        A[3] = [-100, 1, -2, 3]
    if not bu:
        B[3] = [2, -3, 4, -5]
    t.C("A = tr2: word 0 cua moi hang chua 4 phan tu (k = 0..3), word 1..3 = rac 0x7F7F7F7F")
    for i in range(4):
        t.set_reg(2, i, 0, pack(A[i]), "A[%d][0..3] = %s" % (i, A[i]))
        for w in range(1, 4):
            t.set_reg(2, i, w, 0x7F7F7F7F, "rac ngoai K")
    t.C("B = tr3: hang j la cot j cua B")
    for j in range(4):
        t.set_reg(3, j, 0, pack(B[j]), "B[0..3][%d] = %s" % (j, B[j]))
        for w in range(1, 4):
            t.set_reg(3, j, w, 0x81818181, "rac ngoai K")
    t.S("rf_fill(ACC1, 32'h0);", "C = acc1 = 0")
    run(5, 3, 2)
    t.end_case()

    t.begin_case("03", "normal", "tile chua day M=2 N=3 K=7 (K khong chia het cho 4)")
    tile(2, 3, 7)
    t.S("rf_fill_rand(TR0, seed);", "A = tr0")
    t.S("rf_fill_rand(TR2, seed);", "B = tr2")
    t.S("rf_fill_rand(ACC2, seed);", "C = acc2")
    run(6, 2, 0)
    t.end_case()

    t.begin_case("04", "edge", "moi byte = 0x80 (-128 / 128), K=16: tong tich lon nhat ve do lon")
    tile(4, 4, 16)
    t.S("rf_fill(TR0, 32'h8080_8080);", "A: tat ca byte = 0x80")
    t.S("rf_fill(TR1, 32'h8080_8080);", "B: tat ca byte = 0x80")
    t.S("rf_fill(ACC0, 32'h0);", "C = 0")
    run(4, 1, 0)
    t.end_case()

    t.begin_case("05", "edge", "moi byte = 0xFF (-1 / 255), C = 0x7FFFFFF0 -> tran so 32-bit phai wrap (khong bao hoa)")
    tile(4, 4, 16)
    t.S("rf_fill(TR0, 32'hFFFF_FFFF);", "A: tat ca byte = 0xFF")
    t.S("rf_fill(TR1, 32'hFFFF_FFFF);", "B: tat ca byte = 0xFF")
    t.S("rf_fill(ACC3, 32'h7FFF_FFF0);", "C = INT32_MAX - 15")
    run(7, 1, 0)
    t.end_case()

    t.begin_case("06", "edge", "K = 1 (chi 1 tich A[i][0]*B[j][0]), byte 0x7F/0x80 xen ke")
    tile(4, 4, 1)
    t.S("rf_fill(TR0, 32'h807F_807F);", "A: byte0 = 0x7F (127)")
    t.S("rf_fill(TR1, 32'h7F80_7F80);", "B: byte0 = 0x80 (-128 / 128)")
    t.S("rf_fill_rand(ACC1, seed);", "C = acc1 ngau nhien")
    run(5, 1, 0)
    t.end_case()

    t.begin_case("07", "edge", "K = 5: phan tu k=4 nam o word 1, byte 5..15 la rac phai bi bo qua")
    tile(4, 4, 5)
    t.S("rf_fill_rand(TR2, seed);", "A = tr2 ngau nhien (ca phan rac)")
    t.S("rf_fill_rand(TR3, seed);", "B = tr3 ngau nhien")
    t.S("rf_fill_rand(ACC0, seed);", "C = acc0")
    run(4, 3, 2)
    t.end_case()

    t.begin_case("08", "edge", "ms1 = ms2 (A va B cung la tr1): C += A * A^T")
    tile(4, 4, 16)
    t.S("rf_fill_rand(TR1, seed);", "A = B = tr1")
    t.S("rf_fill_rand(ACC2, seed);", "C = acc2")
    run(6, 1, 1)
    t.end_case()

    t.begin_case("09", "edge", "K = 0: tong rong -> C giu nguyen (C + 0)")
    tile(4, 4, 0)
    t.S("rf_fill_rand(TR0, seed);", "A = tr0")
    t.S("rf_fill_rand(TR1, seed);", "B = tr1")
    t.S("rf_fill_rand(ACC1, seed);", "C = acc1 (phai khong doi)")
    run(5, 1, 0)
    t.end_case()

    t.begin_case("10", "edge", "cau hinh vuot gioi han: M=9 N=6 K=20 -> illegal, khong ghi C, giu nguyen C_init")
    tile(9, 6, 20)
    t.S("check_tile_csr();", "CSR phai giu nguyen M=9 N=6 K=20")
    t.S("rf_fill_rand(TR3, seed);", "A = tr3")
    t.S("rf_fill_rand(TR0, seed);", "B = tr0")
    t.S("rf_fill_rand(ACC3, seed);", "C = acc3")
    run(7, 0, 3, shape_illegal=True)
    t.end_case()

    t.begin_case("11", "edge", "bien the int4 (inst[25]=1, s_size=00 -> mmacc*.w.q, Zmint4) chua ho tro -> phai tu choi (RVME cung khong giai ma)")
    tile(4, 4, 16)
    run(4, 1, 0, legal=False,
        raw="enc_mma(4'b0001, SIZE_SUP | 3'b100, TR1, 2'b00, TR0, 2'b10, ACC0)")
    t.end_case()
    return t


# ---------------------------------------------------------------------------
F = fbits
FMAC_HELPERS = """    logic [4:0] exp_flags;      // fflags mong doi {NV, DZ, OF, UF, NX}

    // ------------------------------------------------------------------
    // Ket qua mong doi mfmacc.s (tu pre_rf):
    //   C[i][j] = chuoi FMA: acc = C ; acc = fma(A[i][k], B[j][k], acc)
    //   moi FMA lam tron RNE 1 lan (dac ta: "rounding after addition to accumulator").
    //   Dac ta cho phep thu tu cong tuy y (unordered sum); RTL (mang DiP 4x4) cong
    //   theo thu tu k = j, j+1, j+2, j+3 (mod 4) -> reference dung dung thu tu do.
    //   A = ms1 (tile, hang i, word k), B = ms2 (tile chuyen vi, hang j, word k).
    //   Hop le khi M, N, K <= 4 (1 hang tile = 4 phan tu FP32); ngoai tile: agnostic.
    // ------------------------------------------------------------------
    task automatic expect_fmac(input logic [2:0] md, input logic [2:0] ms1, input logic [2:0] ms2);
        logic [31:0] acc;
        logic [36:0] r;
        int k;
        exp_flags = 5'b0;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                if (i < exp_mtilem && j < exp_mtilen) begin
                    acc = pre_rf[md][i][j];
                    for (int t = 0; t < 4; t++) begin
                        k = (j + t) % 4;
                        if (k < exp_mtilek) begin
                            r = ref_fma32(pre_rf[ms1][i][k], pre_rf[ms2][j][k], acc);
                            acc = r[31:0];
                            exp_flags = exp_flags | r[36:32];
                        end
                    end
                    exp_rf[md][i][j] = acc;
                end else begin
                    care_rf[md][i][j] = 32'h0;
                end
            end
        dbg_mode = DBG_MAC; dbg_md = md; dbg_ms1 = ms1; dbg_ms2 = ms2; dbg_k = exp_mtilek;
    endtask

    // Nap thanh ghi bang so FP32 ngau nhien
    task automatic rf_fill_fp_rand(input logic [2:0] id);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) begin
                seed = lcg_next(seed);
                rf_set(id, i, j, fp_from_rand(seed));
            end
    endtask

    // fflags + co illegal cua don vi FP MAC (tin hieu noi dut.fp_mac_*)
    task automatic check_status(input bit exp_illegal);
        check_val("fflags {NV,DZ,OF,UF,NX}", {27'b0, exp_flags}, {27'b0, dut.fp_mac_fflags});
        check_val("fp_mac_illegal", {31'b0, exp_illegal}, {31'b0, dut.fp_mac_illegal});
    endtask"""


def gen_fmac():
    name = "mfmacc.s"
    t = TB(name, "Matrix multiplication floating-point (FP32 -> FP32)",
           "mfmacc.s md, ms2, ms1",
           ["md(acc) = md + ms1(tile A, MxK) * ms2(tile B chuyen vi NxK)^T, FP32, RNE",
            "M, N, K <= 4 (TRLEN = 128 bit = 4 phan tu FP32)"],
           ["func4=0000 | uop=10 | size_sup=000 | ms2 | s_size=10 | ms1 | func3=000 | d_size=10 | md | 0101011"],
           ["fflags / illegal kiem tra qua tin hieu noi dut.fp_mac_fflags, dut.fp_mac_illegal."])
    t.helpers.append(FMAC_HELPERS)

    def run(md, ms2, ms1, legal=True, raw=None, illegal_cfg=False):
        e = raw if raw else "enc_mma(4'b0000, 3'b000, %s, 2'b10, %s, 2'b10, %s)" % (REGN[ms2], REGN[ms1], REGN[md])
        t.S('run_insn("mfmacc.s %s, %s, %s", %s, 0, 0);' % (REGA[md], REGA[ms2], REGA[ms1], e), "phat lenh")
        if not legal:
            t.S("expect_accept(0);", "encoding khong ho tro -> phai bi tu choi")
            t.S("check_all_regs();", "trang thai khong doi")
            return
        if illegal_cfg:
            t.S("exp_flags = 5'b0;", "khong tinh toan -> fflags = 0, C giu nguyen")
            t.S("expect_accept(1);", "lenh van hoan thanh (bao illegal)")
            t.S("check_all_regs();", "C khong bi ghi")
            t.S("check_status(1'b1);", "fp_mac_illegal phai = 1")
        else:
            t.S("expect_fmac(%s, %s, %s);" % (REGN[md], REGN[ms1], REGN[ms2]), "tinh C + fflags mong doi")
            t.S("expect_accept(1);", "lenh phai duoc chap nhan + hoan thanh")
            t.S("check_all_regs();", "so sanh 8 thanh ghi")
            t.S("check_status(1'b0);", "so sanh fflags, illegal = 0")

    def tile(m, n, k, why=""):
        t.S("set_tile(%d, %d, %d);" % (m, n, k), "M = %d, N = %d, K = %d%s" % (min(m, 4), min(n, 4), min(k, 16), why))

    t.begin_case("01", "normal", "M=N=K=4, so nguyen nho/so 2^-n -> ket qua chinh xac, de doc")
    tile(4, 4, 4)
    A = [[1, 2, 3, 4], [0, 1, 0, 1], [-1, -2, -3, -4], [0.5, 0.25, 2, 8]]
    B = [[1, 0, 0, 0], [0, 1, 0, 0], [1, 1, 1, 1], [2, -1, 0.5, -0.25]]
    Cm = [[0, 0, 0, 0], [10, 20, 30, 40], [0.5, -0.5, 1.5, -1.5], [100, 200, 300, 400]]
    t.set_matrix(0, [[F(x) for x in r] for r in A], "fp", "A = ms1")
    t.set_matrix(1, [[F(x) for x in r] for r in B], "fp", "B = ms2, hang j = cot j")
    t.set_matrix(4, [[F(x) for x in r] for r in Cm], "fp", "C = md")
    run(4, 1, 0)
    t.end_case()

    t.begin_case("02", "normal", "M=N=K=4, A/B/C ngau nhien (kiem tra lam tron moi buoc FMA)")
    tile(4, 4, 4)
    t.S("rf_fill_fp_rand(TR2);", "A = tr2")
    t.S("rf_fill_fp_rand(TR3);", "B = tr3")
    t.S("rf_fill_fp_rand(ACC1);", "C = acc1")
    run(5, 3, 2)
    t.end_case()

    t.begin_case("03", "normal", "tile chua day M=3 N=2 K=3, ngau nhien; ngoai tile agnostic")
    tile(3, 2, 3)
    t.S("rf_fill_fp_rand(TR0);", "A = tr0")
    t.S("rf_fill_fp_rand(TR1);", "B = tr1")
    t.S("rf_fill_fp_rand(ACC2);", "C = acc2")
    run(6, 1, 0)
    t.end_case()

    t.begin_case("04", "normal", "K = 1: C += A[:,0] * B[:,0]^T (tich ngoai)")
    tile(4, 4, 1)
    t.S("rf_fill_fp_rand(TR1);", "A = tr1")
    t.S("rf_fill_fp_rand(TR2);", "B = tr2")
    t.S("rf_fill_fp_rand(ACC3);", "C = acc3")
    run(7, 2, 1)
    t.end_case()

    t.begin_case("05", "edge", "gia tri dac biet: inf*0 -> NaN (NV), inf-inf, NaN lan truyen, -0 + -0")
    tile(4, 4, 4)
    PINF, NINF, QN, SN = 0x7F800000, 0xFF800000, 0x7FC00000, 0x7F800001
    A = [[PINF, F(1), F(1), F(1)], [F(1), F(1), F(1), F(1)], [0x80000000, 0x80000000, 0x80000000, 0x80000000], [QN, F(2), F(3), F(4)]]
    B = [[F(0), F(1), F(1), F(1)], [F(1), F(1), F(1), F(1)], [F(1), F(1), F(1), F(1)], [F(1), SN, F(1), F(1)]]
    Cm = [[F(1), F(1), F(1), F(1)], [NINF, PINF, F(5), F(-5)], [0x80000000, 0x00000000, 0x80000000, F(1)], [F(1), F(1), F(1), F(1)]]
    t.set_matrix(0, A, "fp", "A = ms1")
    t.set_matrix(1, B, "fp", "B = ms2")
    t.set_matrix(4, Cm, "fp", "C = md")
    run(4, 1, 0)
    t.end_case()

    t.begin_case("06", "edge", "triet tieu lon: 1e20 + 1 - 1e20 (ket qua phu thuoc thu tu cong, so voi thu tu DiP)")
    tile(4, 4, 4)
    A = [[F(1e20), F(1), F(-1e20), F(1)], [F(1), F(1e20), F(1), F(-1e20)],
         [F(3), F(-3), F(2.0 ** -30), F(1)], [F(1.0 + 2.0 ** -23), F(-1), F(2.0 ** -24), F(2.0 ** -24)]]
    B = [[F(1)] * 4, [F(1)] * 4, [F(1), F(1), F(1), F(1)], [F(1), F(-1), F(1), F(-1)]]
    t.set_matrix(2, A, "fp", "A = ms1")
    t.set_matrix(3, B, "fp", "B = ms2")
    t.S("rf_fill(ACC0, 32'h0);", "C = +0")
    run(4, 3, 2)
    t.end_case()

    t.begin_case("07", "edge", "tran so -> +inf (OF|NX), underflow -> subnormal (UF|NX)")
    tile(4, 4, 4)
    A = [[0x7F7FFFFF, 0x7F7FFFFF, F(1), F(1)], [F(2.0 ** -70)] * 4, [0x00800000, 0x00000001, F(0.5), F(0.5)],
         [0xFF7FFFFF, F(1), F(1), F(1)]]
    B = [[F(2), F(2), F(0), F(0)], [F(2.0 ** -70)] * 4, [F(0.5), F(0.5), F(2.0 ** -126), F(2.0 ** -127)],
         [F(4), F(0), F(0), F(0)]]
    t.set_matrix(0, A, "fp", "A = ms1")
    t.set_matrix(1, B, "fp", "B = ms2")
    t.S("rf_fill(ACC2, 32'h0);", "C = +0")
    run(6, 1, 0)
    t.end_case()

    t.begin_case("08", "edge", "K = 8 > 4 (vuot TRLEN) -> cau hinh illegal: khong ghi C, fp_mac_illegal = 1")
    tile(4, 4, 8)
    t.S("rf_fill_fp_rand(TR0);", "A = tr0")
    t.S("rf_fill_fp_rand(TR1);", "B = tr1")
    t.S("rf_fill_fp_rand(ACC1);", "C = acc1 (phai giu nguyen)")
    run(5, 1, 0, illegal_cfg=True)
    t.end_case()

    t.begin_case("09", "edge", "M = 0: khong co phan tu nao -> C giu nguyen, fflags = 0")
    tile(0, 4, 4)
    t.S("rf_fill_fp_rand(TR0);", "A = tr0")
    t.S("rf_fill_fp_rand(TR1);", "B = tr1")
    t.S("rf_fill_fp_rand(ACC0);", "C = acc0")
    run(4, 1, 0)
    t.end_case()

    t.begin_case("10", "edge", "ms1 = ms2 = tr3 (C += A * A^T), md = acc3")
    tile(4, 4, 4)
    t.S("rf_fill_fp_rand(TR3);", "A = B = tr3")
    t.S("rf_fill_fp_rand(ACC3);", "C = acc3")
    run(7, 3, 3)
    t.end_case()

    t.begin_case("11", "edge", "bien the mfmacc.s.h (s_size = 01, nguon FP16) chua ho tro -> phai tu choi")
    tile(4, 4, 4)
    run(4, 1, 0, legal=False, raw="enc_mma(4'b0000, 3'b000, TR1, 2'b01, TR0, 2'b10, ACC0)")
    t.end_case()
    return t


def generate():
    out = []
    for n, ss, au, bu in INT_MAC:
        t = gen_int_mac(n, ss, au, bu)
        out.append(write_tb(n, t.render()))
    t = gen_fmac()
    out.append(write_tb("mfmacc.s", t.render()))
    return out

if __name__ == "__main__":
    for p in generate():
        print(p)
