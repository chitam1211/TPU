/* =============================================================================
 * Test C lenh : fclass.s
 * Nhom lenh   : RV32F phan loai
 * Cu phap     : fclass.s rd, fs1
 * Ngu nghia   : rd = 1 bit trong 10 lop (-inf .. qNaN)
 * Danh sach case (1 case, 166 diem kiem tra):
 *   01 [normal] 19 gia tri dac biet + 64 ngau nhien (moi lop)
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[167] __attribute__((aligned(16)));
static const uint32_t in0[83] __attribute__((aligned(4))) = {
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007FFFFFu, 0x00800000u,
    0x80800000u, 0x3F800000u, 0xBF800000u, 0x3FC00000u, 0xC0490FDBu, 0x7F7FFFFFu,
    0xFF7FFFFFu, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC12345u, 0x7F800001u,
    0xFFA00001u, 0x5377C1E5u, 0x0DB1590Cu, 0xE94375AFu, 0xA50C5DC3u, 0x803754E3u,
    0xC08BED11u, 0x3F480000u, 0x08C129C6u, 0x5345687Au, 0xC4925B09u, 0xFF5FFD60u,
    0x849E8680u, 0x5CA98B7Cu, 0x847BA009u, 0xE16E3809u, 0x8068852Du, 0x0016F800u,
    0x3F52E7ACu, 0x003C7053u, 0xFEC00000u, 0x46F88614u, 0x809074D0u, 0xF13DB2C8u,
    0x8064D561u, 0x3F22EA15u, 0xE5E18784u, 0xBE3DECB6u, 0xFC6C73C5u, 0x0D991900u,
    0x00EAC263u, 0x0AB78000u, 0x547DCBD3u, 0x072E00BBu, 0x40B17741u, 0x3F683AE2u,
    0x247A4886u, 0xBF7B83D2u, 0x4099CCEBu, 0x400C0000u, 0x9CEA7C92u, 0x4BA40000u,
    0x56021400u, 0xC05920B0u, 0xD3F9993Fu, 0xDADD3991u, 0xBFB7FA27u, 0xE96F1C00u,
    0x80C30545u, 0x3E6B77B1u, 0xAEF75AB0u, 0xBED0D4B8u, 0xBF14C789u, 0xBE9AD9A3u,
    0xBB9FB829u, 0x8F4FED70u, 0x6BA8A0C3u, 0x805412AFu, 0x5169F4B0u, 0x8034E200u,
    0x986BC3E5u, 0xC69171B4u, 0x19EC6363u, 0xF4F69C0Fu, 0x65855209u
};


int main(void)
{
    /* ---- CASE 01 [normal] 19 gia tri dac biet + 64 ngau nhien (moi lop) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 83; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfclass.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;
    return 0;
}
