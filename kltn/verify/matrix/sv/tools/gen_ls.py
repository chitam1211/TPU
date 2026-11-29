# Generator: load/store tile (10 lenh)
from gen_common import *

LS = [
    # name, func4, store, d_size, esize, matrix (A/B/C)
    ("mlae8", 0, 0, 0, 1, "A"), ("mlae32", 0, 0, 2, 4, "A"),
    ("mlbe8", 1, 0, 0, 1, "B"), ("mlbe32", 1, 0, 2, 4, "B"),
    ("mlce32", 2, 0, 2, 4, "C"),
    ("msae8", 0, 1, 0, 1, "A"), ("msae32", 0, 1, 2, 4, "A"),
    ("msbe8", 1, 1, 0, 1, "B"), ("msbe32", 1, 1, 2, 4, "B"),
    ("msce32", 2, 1, 2, 4, "C"),
]

SHAPE = {"A": ("M", "K", "exp_mtilem", "exp_mtilek"),
         "B": ("N", "K", "exp_mtilen", "exp_mtilek"),
         "C": ("M", "N", "exp_mtilem", "exp_mtilen")}


def helpers(func4, store, dsize, esize, mat):
    rows_v, cols_v = SHAPE[mat][2], SHAPE[mat][3]
    return f"""    localparam logic [3:0] FUNC4    = 4'b{func4:04b};   // 0000 = tile A, 0001 = tile B, 0010 = tile C (acc)
    localparam logic       IS_STORE = 1'b{store};        // 0 = load, 1 = store
    localparam logic [1:0] DSIZE    = 2'b{dsize:02b};      // 00 = e8, 10 = e32
    localparam int         ESIZE    = {esize};             // so byte moi phan tu

    // Kich thuoc tile cua ma tran {mat}: so hang = {SHAPE[mat][0]}, so cot = {SHAPE[mat][1]} (lay tu CSR mtile*)
    function automatic int ls_rows();
        return ({rows_v} > 4) ? 4 : {rows_v};
    endfunction
    function automatic int ls_row_bytes();                // byte moi hang, toi da 16 (TRLEN = 128 bit)
        return ({cols_v} * ESIZE > 16) ? 16 : {cols_v} * ESIZE;
    endfunction

    // ------------------------------------------------------------------
    // LOAD: reg[r][w] = mem[base + r*stride + 4*w] voi r < rows, 4*w < row_bytes.
    // Byte nam ngoai row_bytes (word cuoi chua day) va hang/word ngoai tile: agnostic.
    // ------------------------------------------------------------------
    task automatic expect_load(input logic [2:0] md, input int base, input int stride);
        int nb;
        for (int r = 0; r < 4; r++)
            for (int w = 0; w < 4; w++) begin
                nb = ls_row_bytes() - 4 * w;              // so byte hop le trong word nay
                if (r < ls_rows() && nb > 0) begin
                    exp_rf[md][r][w] = exp_mem[(base + r * stride + 4 * w) >> 2];
                    if (nb < 4) care_rf[md][r][w] = (32'h1 << (8 * nb)) - 1;   // chi so byte thap
                end else begin
                    care_rf[md][r][w] = 32'h0;
                end
            end
    endtask

    // ------------------------------------------------------------------
    // STORE: mem[base + r*stride + b] = reg[r] byte b, voi r < rows, b < row_bytes.
    // Moi byte khac cua bo nho phai GIU NGUYEN (kiem tra toan bo 4 KB).
    // ------------------------------------------------------------------
    task automatic expect_store(input logic [2:0] ms, input int base, input int stride);
        int a;
        for (int r = 0; r < ls_rows(); r++)
            for (int b = 0; b < ls_row_bytes(); b++) begin
                a = base + r * stride + b;
                exp_mem[a >> 2][8 * (a % 4) +: 8] = pre_rf[ms][r][b / 4][8 * (b % 4) +: 8];
            end
    endtask"""


def gen_ls(name, func4, store, dsize, esize, mat):
    rowsn, colsn = SHAPE[mat][0], SHAPE[mat][1]
    reg_is_acc = mat == "C"
    R = lambda i: (4 + i) if reg_is_acc else i
    op = "store" if store else "load"
    t = TB(name, "Load/Store tile (%s, ma tran %s, e%d)" % (op, mat, esize * 8),
           ("%s %s, (rs1), rs2" % (name, "ms3" if store else "md")),
           [("mem[rs1 + r*rs2 ...] <- %s[r][...]" if store else "%s[r][...] <- mem[rs1 + r*rs2 ...]")
            % ("thanh ghi acc" if reg_is_acc else "thanh ghi tile"),
            "rs1 = dia chi base (byte), rs2 = stride hang (byte); so hang = %s, so cot = %s (e%d)"
            % (rowsn, colsn, esize * 8)],
           ["func4=%s | uop=01 | ls=%d | rs2 | rs1 | func3=000 | d_size=%s | md/ms3 | 0101011"
            % (format(func4, "04b"), store, format(dsize, "02b"))],
           ["Bo nho mo hinh 4 KB trong harness (giao thuc request -> valid 1 chu ky)."])
    t.helpers.append(helpers(func4, store, dsize, esize, mat))
    RS1, RS2 = 10, 11   # so hieu GPR ghi trong encoding (gia tri thuc dat tren matrix_rs1/rs2)

    def run(reg, base, stride, legal=True, dsz=None, shape_illegal=False):
        e = "enc_ls(FUNC4, IS_STORE, 5'd%d, 5'd%d, %s, %s)" % (RS2, RS1, dsz if dsz else "DSIZE", REGN[reg])
        asm = "%s %s, (x%d), x%d" % (name if dsz is None else name.rstrip("0123456789") + "16", REGA[reg], RS1, RS2)
        t.S('run_insn("%s", %s, 32\'h%X, 32\'h%X);' % (asm, e, base, stride),
            "rs1(x%d) = 0x%X base, rs2(x%d) = %d stride" % (RS1, base, RS2, stride))
        if shape_illegal:
            t.S("expect_accept(1);", "encoding hop le, hoan thanh voi co illegal")
            t.S('check_val("ls_illegal", 32\'d1, {31\'b0, dut.ls_illegal});', "tile vuot gioi han -> illegal")
            t.S("check_all_regs();", "regfile khong doi")
            t.S("check_mem_all();", "bo nho khong doi")
            return
        if not legal:
            t.S("expect_accept(0);", "encoding khong ho tro -> phai bi tu choi")
            t.S("check_all_regs();", "regfile khong doi")
            t.S("check_mem_all();", "bo nho khong doi")
            return
        if store:
            t.S("expect_store(%s, 32'h%X, %d);" % (REGN[reg], base, stride), "cap nhat bo nho mong doi")
        else:
            t.S("expect_load(%s, 32'h%X, %d);" % (REGN[reg], base, stride), "cap nhat thanh ghi mong doi")
        t.S("expect_accept(1);", "lenh phai duoc chap nhan + hoan thanh")
        t.S("check_all_regs();", "so sanh 8 thanh ghi")
        if store:
            lo = base & ~0xFF
            t.S("check_mem(32'h%X, 32'h%X);" % (lo, min(lo + 0x100, 0x1000)), "vung bo nho dich (co trace)")
            t.S("check_mem_all();", "toan bo bo nho (phat hien ghi tran)")
        else:
            t.S("check_mem_all();", "load khong duoc lam thay doi bo nho")

    def tile(rows, cols, why=""):
        # map rows/cols to M,N,K
        m, n, k = 4, 4, (16 if esize == 1 else 4)
        if mat == "A":
            m, k = rows, cols
            n = 2           # N khong dung -> dat khac de chac chan DUT khong dung nham
        elif mat == "B":
            n, k = rows, cols
            m = 1           # M khong dung
        else:
            m, n = rows, cols
            k = 1           # K khong dung
        t.S("set_tile(%d, %d, %d);" % (m, n, k),
            "M=%d N=%d K=%d -> %s = %d hang, %s = %d phan tu/hang%s" % (m, n, k, rowsn, rows, colsn,
                                                                         cols, why))

    def prep():
        """Chuan bi du lieu nguon/dich ngau nhien"""
        if store:
            t.S("rf_fill_rand(%s, seed);" % REGN[R(0)], "nguon %s ngau nhien" % REGA[R(0)])
            t.S("rf_fill_rand(%s, seed);" % REGN[R(3)], "nguon %s ngau nhien" % REGA[R(3)])
            t.S("mem_fill(0, 4096, 32'hA5A5_A5A5);", "bo nho = mau 0xA5 de phat hien ghi tran")
        else:
            t.S("mem_fill_rand(0, 4096, seed);", "bo nho 4 KB = du lieu ngau nhien")
            t.S("rf_fill_rand(%s, seed);" % REGN[R(0)], "dich %s = gia tri cu" % REGA[R(0)])
            t.S("rf_fill_rand(%s, seed);" % REGN[R(3)], "dich %s = gia tri cu" % REGA[R(3)])
            t.S("rf_fill_rand(%s, seed);" % REGN[R(1)], "thanh ghi khac (phai giu nguyen)")

    full = 16 if esize == 1 else 4
    t.begin_case("01", "normal", "tile day du: %s=4, %s=%d, base=0x100, stride=%d (cac hang lien tiep)" % (rowsn, colsn, full, 16))
    prep(); tile(4, full); run(R(0), 0x100, 16); t.end_case()

    t.begin_case("02", "normal", "stride = 32 (giua cac hang co khoang trong), base=0x200")
    prep(); tile(4, full); run(R(0), 0x200, 32); t.end_case()

    pc = 8 if esize == 1 else 3
    t.begin_case("03", "normal", "tile chua day: %s=3, %s=%d, base=0x340, stride=24" % (rowsn, colsn, pc))
    prep(); tile(3, pc); run(R(0), 0x340, 24); t.end_case()

    if esize == 1:
        t.begin_case("04", "edge", "%s=5: hang co 1 word day + 1 byte le (word cuoi chua day)" % colsn)
        prep(); tile(4, 5); run(R(0), 0x400, 16); t.end_case()
        t.begin_case("05", "edge", "%s=3: chi 3 byte dau moi hang" % colsn)
        prep(); tile(4, 3); run(R(0), 0x480, 16); t.end_case()
    else:
        t.begin_case("04", "edge", "%s=1: moi hang chi 1 phan tu 32-bit" % colsn)
        prep(); tile(4, 1); run(R(0), 0x400, 16); t.end_case()
        t.begin_case("05", "edge", "%s=1, %s=2: tile nho 1 hang x 2 phan tu" % (rowsn, colsn))
        prep(); tile(1, 2); run(R(0), 0x480, 16); t.end_case()

    t.begin_case("06", "edge", "stride = 0: moi hang dung chung 1 dia chi%s" % (" (hang sau ghi de hang truoc)" if store else ""))
    prep(); tile(4, full); run(R(0), 0x500, 0); t.end_case()

    t.begin_case("07", "edge", "base o cuoi bo nho: 0xFC0, 4 hang x 16 byte -> 0xFC0..0xFFF")
    prep(); tile(4, full); run(R(0), 0xFC0, 16); t.end_case()

    t.begin_case("08", "edge", "%s = 0: tile rong -> khong truyen du lieu nao" % rowsn)
    prep(); tile(0, full); run(R(0), 0x100, 16); t.end_case()

    t.begin_case("09", "edge", "%s = 0: hang rong -> khong truyen du lieu nao" % colsn)
    prep(); tile(4, 0); run(R(0), 0x100, 16); t.end_case()

    if esize == 1:
        t.begin_case("10", "edge", "cau hinh vuot gioi han: %s=9, %s=20 -> illegal, khong truyen du lieu (proposal 5.3)" % (rowsn, colsn))
        prep(); tile(9, 20, " (vuot gioi han)"); run(R(0), 0x600, 16, shape_illegal=True); t.end_case()
    else:
        t.begin_case("10", "edge", "cau hinh vuot gioi han: %s=9 -> illegal, khong truyen du lieu (proposal 5.3)" % rowsn)
        prep(); tile(9, 4, " (vuot gioi han)"); run(R(0), 0x600, 16, shape_illegal=True); t.end_case()

    t.begin_case("11", "edge", "thanh ghi chi so lon nhat %s, cac thanh ghi khac phai giu nguyen" % REGA[R(3)])
    prep(); tile(4, full); run(R(3), 0x700, 20 if esize == 4 else 16); t.end_case()

    t.begin_case("12", "edge", "do rong e16 (d_size = 01) chua ho tro -> DUT phai tu choi")
    prep(); tile(4, full); run(R(0), 0x100, 16, legal=False, dsz="2'b01"); t.end_case()
    return t


def generate():
    out = []
    for args in LS:
        t = gen_ls(*args)
        out.append(write_tb(t.instr, t.render()))
    return out

if __name__ == "__main__":
    for p in generate():
        print(p)
