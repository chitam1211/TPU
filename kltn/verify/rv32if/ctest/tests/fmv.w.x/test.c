/* =============================================================================
 * Test C lenh : fmv.w.x
 * Nhom lenh   : RV32F chuyen bit X -> F
 * Cu phap     : fmv.w.x fd, rs1
 * Ngu nghia   : fd = bit cua rs1 (giu nguyen ca NaN payload)
 * Danh sach case (1 case, 102 diem kiem tra):
 *   01 [normal] fmv.w.x roi fsw, doc lai bang lw: 19 dac biet + 32 ngau nhien; fflags = 0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[103] __attribute__((aligned(16)));
static const uint32_t in0[51] __attribute__((aligned(4))) = {
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007FFFFFu, 0x00800000u,
    0x80800000u, 0x3F800000u, 0xBF800000u, 0x3FC00000u, 0xC0490FDBu, 0x7F7FFFFFu,
    0xFF7FFFFFu, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC12345u, 0x7F800001u,
    0xFFA00001u, 0x80DEEB20u, 0x7F0D1E8Fu, 0xCC360000u, 0x40036587u, 0xC635B2D3u,
    0xC100D4F3u, 0x2C239149u, 0x8D8BDF18u, 0x4DA1DBD1u, 0x907C8F0Eu, 0x6AD07744u,
    0x99580000u, 0x7E8A369Fu, 0x80A394A3u, 0xAFAD7982u, 0x57D00000u, 0x1F94EA5Fu,
    0x525815B0u, 0xE2E00000u, 0x33800000u, 0xDC28475Du, 0x75D248F8u, 0x7F5F5BCCu,
    0x3772EBDCu, 0x3EC13828u, 0x800E08FBu, 0x36CC4000u, 0xC4202E56u, 0xD7C00000u,
    0xE2D20B09u, 0x3A806A57u, 0xFCC01334u
};
static volatile uint32_t fb[1];


int main(void)
{
    /* ---- CASE 01 [normal] fmv.w.x roi fsw, doc lai bang lw: 19 dac biet + 32 ngau nhien; fflags = 0 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 51; i++, p++, o += 2) {
            uint32_t r1;
            __asm__ volatile("csrw fflags,zero\n\tfmv.w.x ft0,%1\n\tfsw ft0,0(%2)\n\tfrflags %0" : "=&r"(r1) : "r"(*p), "r"(fb) : "ft0", "memory");
            o[0] = fb[0]; o[1] = r1;
        }
    }
    ct_out[0] = 1;
    return 0;
}
