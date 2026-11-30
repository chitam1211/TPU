/* =============================================================================
 * Test C lenh : fcsr
 * Nhom lenh   : RV32F thanh ghi trang thai (Zicsr tren fflags / frm / fcsr)
 * Cu phap     : csrrw/csrrs/csrrc/csrrwi/csrrsi/csrrci rd, fflags|frm|fcsr, rs1|uimm
 * Ngu nghia   : rd = CSR cu; CSR = rs1 / CSR|rs1 / CSR&~rs1 (rs1 = x0 hoac uimm = 0: khong ghi). fcsr = {frm, fflags}
 * Danh sach case (3 case, 67 diem kiem tra):
 *   01 [normal] chuoi 14 lenh CSR (ca 6 dang, 3 CSR, gia tri ngoai mask, rs1 = x0 / uimm = 0 khong ghi), sau moi lenh doc lai fcsr, fflags, frm
 *   02 [normal] fflags cong don (OR) qua nhieu lenh: 1/0 (DZ), 1+2^-24 (NX), sqrt(-1) (NV), max*max (OF|NX), ket qua subnormal (UF|NX)
 *   03 [edge  ] frm quyet dinh lam tron khi rm = dyn; rm tinh khong bi frm anh huong (1/3)
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[68] __attribute__((aligned(16)));



int main(void)
{
    /* ---- CASE 01 [normal] chuoi 14 lenh CSR (ca 6 dang, 3 CSR, gia tri ngoai mask, rs1 = x0 / uimm = 0 khong ghi), sau moi lenh doc lai fcsr, fflags, frm ---- */
    { uint32_t r; __asm__ volatile("li t0,0x0\n\tcsrrw %0,fcsr,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[1] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[2] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[3] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[4] = r; }
    { uint32_t r; __asm__ volatile("li t0,0xffffffff\n\tcsrrw %0,fcsr,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[5] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[6] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[7] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[8] = r; }
    { uint32_t r; __asm__ volatile("li t0,0xa\n\tcsrrc %0,fflags,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[9] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[10] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[11] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[12] = r; }
    { uint32_t r; __asm__ volatile("csrrs %0,fflags,zero" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[13] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[14] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[15] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[16] = r; }
    { uint32_t r; __asm__ volatile("li t0,0xfffffffc\n\tcsrrw %0,frm,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[17] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[18] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[19] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[20] = r; }
    { uint32_t r; __asm__ volatile("li t0,0x1\n\tcsrrs %0,frm,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[21] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[22] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[23] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[24] = r; }
    { uint32_t r; __asm__ volatile("li t0,0xe0\n\tcsrrc %0,fcsr,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[25] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[26] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[27] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[28] = r; }
    { uint32_t r; __asm__ volatile("csrrwi %0,fflags,21" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[29] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[30] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[31] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[32] = r; }
    { uint32_t r; __asm__ volatile("csrrsi %0,frm,2" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[33] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[34] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[35] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[36] = r; }
    { uint32_t r; __asm__ volatile("csrrci %0,fflags,17" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[37] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[38] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[39] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[40] = r; }
    { uint32_t r; __asm__ volatile("csrrci %0,fcsr,0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[41] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[42] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[43] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[44] = r; }
    { uint32_t r; __asm__ volatile("csrrsi %0,fcsr,0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[45] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[46] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[47] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[48] = r; }
    { uint32_t r; __asm__ volatile("li t0,0x3f\n\tcsrrw %0,fflags,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[49] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[50] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[51] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[52] = r; }
    { uint32_t r; __asm__ volatile("li t0,0xff\n\tcsrrc %0,fcsr,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[53] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fcsr" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[54] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,fflags" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[55] = r; }
    { uint32_t r; __asm__ volatile("csrr %0,frm" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[56] = r; }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] fflags cong don (OR) qua nhieu lenh: 1/0 (DZ), 1+2^-24 (NX), sqrt(-1) (NV), max*max (OF|NX), ket qua subnormal (UF|NX) ---- */
    { uint32_t r; __asm__ volatile("csrw fflags,zero\n\tli t0,0x3f800000\n\tfmv.w.x ft0,t0\n\tli t0,0x0\n\tfmv.w.x ft1,t0\n\tfdiv.s ft3,ft0,ft1\n\tfrflags %0" : "=&r"(r) :  : "t0", "ft0", "ft1", "ft3", "memory"); ct_out[57] = r; }
    { uint32_t r; __asm__ volatile("li t0,0x3f800000\n\tfmv.w.x ft0,t0\n\tli t0,0x33800001\n\tfmv.w.x ft1,t0\n\tfadd.s ft3,ft0,ft1\n\tfrflags %0" : "=&r"(r) :  : "t0", "ft0", "ft1", "ft3", "memory"); ct_out[58] = r; }
    { uint32_t r; __asm__ volatile("li t0,0xbf800000\n\tfmv.w.x ft0,t0\n\tfsqrt.s ft3,ft0\n\tfrflags %0" : "=&r"(r) :  : "t0", "ft0", "ft1", "ft3", "memory"); ct_out[59] = r; }
    { uint32_t r; __asm__ volatile("li t0,0x7f7fffff\n\tfmv.w.x ft0,t0\n\tli t0,0x7f7fffff\n\tfmv.w.x ft1,t0\n\tfmul.s ft3,ft0,ft1\n\tfrflags %0" : "=&r"(r) :  : "t0", "ft0", "ft1", "ft3", "memory"); ct_out[60] = r; }
    { uint32_t r; __asm__ volatile("li t0,0x800000\n\tfmv.w.x ft0,t0\n\tli t0,0x3f000001\n\tfmv.w.x ft1,t0\n\tfmul.s ft3,ft0,ft1\n\tfrflags %0" : "=&r"(r) :  : "t0", "ft0", "ft1", "ft3", "memory"); ct_out[61] = r; }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] frm quyet dinh lam tron khi rm = dyn; rm tinh khong bi frm anh huong (1/3) ---- */
    { uint32_t r; __asm__ volatile("li t0,0\n\tfsrm t0\n\tli t0,0x3f800000\n\tfmv.w.x ft0,t0\n\tli t0,0x40400000\n\tfmv.w.x ft1,t0\n\tfdiv.s ft2,ft0,ft1\n\tfmv.x.w %0,ft2" : "=&r"(r) :  : "t0", "t1", "ft0", "ft1", "ft2", "memory"); ct_out[62] = r; }
    { uint32_t r; __asm__ volatile("li t0,1\n\tfsrm t0\n\tli t0,0x3f800000\n\tfmv.w.x ft0,t0\n\tli t0,0x40400000\n\tfmv.w.x ft1,t0\n\tfdiv.s ft2,ft0,ft1\n\tfmv.x.w %0,ft2" : "=&r"(r) :  : "t0", "t1", "ft0", "ft1", "ft2", "memory"); ct_out[63] = r; }
    { uint32_t r; __asm__ volatile("li t0,2\n\tfsrm t0\n\tli t0,0x3f800000\n\tfmv.w.x ft0,t0\n\tli t0,0x40400000\n\tfmv.w.x ft1,t0\n\tfdiv.s ft2,ft0,ft1\n\tfmv.x.w %0,ft2" : "=&r"(r) :  : "t0", "t1", "ft0", "ft1", "ft2", "memory"); ct_out[64] = r; }
    { uint32_t r; __asm__ volatile("li t0,3\n\tfsrm t0\n\tli t0,0x3f800000\n\tfmv.w.x ft0,t0\n\tli t0,0x40400000\n\tfmv.w.x ft1,t0\n\tfdiv.s ft2,ft0,ft1\n\tfmv.x.w %0,ft2" : "=&r"(r) :  : "t0", "t1", "ft0", "ft1", "ft2", "memory"); ct_out[65] = r; }
    { uint32_t r; __asm__ volatile("li t0,4\n\tfsrm t0\n\tli t0,0x3f800000\n\tfmv.w.x ft0,t0\n\tli t0,0x40400000\n\tfmv.w.x ft1,t0\n\tfdiv.s ft2,ft0,ft1\n\tfmv.x.w %0,ft2" : "=&r"(r) :  : "t0", "t1", "ft0", "ft1", "ft2", "memory"); ct_out[66] = r; }
    { uint32_t r; __asm__ volatile("li t0,3\n\tfsrm t0\n\tli t0,0x3f800000\n\tfmv.w.x ft0,t0\n\tli t0,0x40400000\n\tfmv.w.x ft1,t0\n\tfdiv.s ft2,ft0,ft1,rne\n\tfmv.x.w %0,ft2\n\tfsrm zero" : "=&r"(r) :  : "t0", "t1", "ft0", "ft1", "ft2", "memory"); ct_out[67] = r; }
    ct_out[0] = 3;
    return 0;
}
