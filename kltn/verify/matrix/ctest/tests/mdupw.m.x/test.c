/* =============================================================================
 * Test C lenh : mdupw.m.x
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mdupw.m.x md, rs2
 * Ngu nghia   : md[i][j] = x[rs2] voi moi i, j
 * Danh sach case:
 *   01 [normal] tr1 = 0x12345678
 *   02 [normal] acc0 = 0xDEADBEEF
 *   03 [edge  ] acc3 = 0xFFFFFFFF
 *   04 [edge  ] tr3 = 0 (nhu mzero)
 *   05 [edge  ] tile M=N=K=1 khong anh huong: tr0 = 0x80000001
 *   06 [edge  ] mdupb.m.x (d_size = 00) chua ho tro -> phai bi bo qua
 * Ghi chu     : Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

__asm__(".include \"matrix_insn.inc\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */
uint32_t ct_out[769] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x3A88C2DDu, 0x1D74DCAFu, 0x89AEFFA9u, 0x74506C45u, 0x2D30E132u, 0x15FE2B74u, 0xF5D3B47Fu, 0xBA07FDDBu, 0x62970AB5u, 0x5F7C6AB8u, 0x5D82632Eu, 0x9C5A7079u, 0x18768B8Du, 0x7C0FE2A5u, 0xF6D79707u, 0x32CF060Eu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x2A6749F0u, 0x8E2D8746u, 0x1BA7060Fu, 0x0E3DA15Cu, 0xB3E29675u, 0x8DD566F4u, 0xC13A9505u, 0x77EB6B2Cu, 0xAB93A01Bu, 0x90E5B3F2u, 0x2F307E97u, 0x6A1FC75Bu, 0x5274FBC9u, 0x3075CDFEu, 0x78649B43u, 0x061A2931u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x9319C34Fu, 0x5F2EA03Eu, 0xD7E79103u, 0x7563CB01u, 0x633A01E4u, 0x7B74147Cu, 0x92B54C44u, 0x30C02A8Au, 0xE1817491u, 0x6DD88EE9u, 0x59649D5Eu, 0x26111C33u, 0x6DAFCA31u, 0x9D859575u, 0xB78FB594u, 0xD25B7FABu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xD3945832u, 0xF6D2900Cu, 0x7FF58A1Fu, 0x7178D0E9u, 0x19EFFB7Bu, 0xEAF505F9u, 0x26E4C47Bu, 0xEA8475FDu, 0x6485A2EEu, 0xAE73A1ECu, 0xC165F148u, 0x5C739F5Fu, 0x7617B663u, 0xA69D9D90u, 0xD33D1AD0u, 0x1DD0BEF8u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xED6F92D7u, 0x4A82BEC6u, 0xD98F2AEAu, 0xFFCCEEE4u, 0xF4F4DA6Bu, 0xFA843509u, 0x3E84F8D8u, 0x2419257Cu, 0xFD856E7Fu, 0x45C8FE81u, 0x130C5C9Eu, 0x8B1BA496u, 0xCAE282E2u, 0x96186F5Fu, 0xB3A396BFu, 0x369FCE8Bu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x4B5A86DEu, 0xD12D07E4u, 0x41EDECFCu, 0xE34CFF80u, 0x326F3ABCu, 0x4E9BB7B1u, 0x4B6CF5C8u, 0xD7F0E614u, 0x56B2B8A7u, 0x09B0650Cu, 0x81180BD6u, 0xD8011C88u, 0xCD86688Eu, 0xA4F5C5CAu, 0x77A5BF06u, 0xE26C9D7Cu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x0CB812F1u, 0x294A3CD0u, 0x357A5D18u, 0x787AFE38u, 0x2FC83F72u, 0x131689EAu, 0xE789A70Cu, 0xC0E28A60u, 0x4B1AB1C2u, 0x5B23E317u, 0x64FD9955u, 0xD195C92Au, 0xA98647B3u, 0xDA09E918u, 0x6BAA888Fu, 0xDCBC2B81u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xE826B76Au, 0x91C243E9u, 0x2856314Du, 0xE9D9310Eu, 0x7288DE3Eu, 0x27D2BCE2u, 0x4011562Bu, 0xD8827FACu, 0x4F5996F3u, 0xC917A947u, 0x907A2483u, 0x938FA368u, 0x31AEF6A6u, 0x16AF048Eu, 0xFF3A7E33u, 0x259D8A82u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x812A4B74u, 0xD511D443u, 0x3CA7879Fu, 0x92E0643Fu, 0x345E7165u, 0x78A58CB0u, 0x2225532Bu, 0xD45DED19u, 0x915276EEu, 0xA33BD852u, 0x634D1448u, 0x49B92609u, 0x8B8EE320u, 0x80E528E0u, 0x1B7F6B49u, 0x8A69B220u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xBA02B1B9u, 0x272CB3F3u, 0xD008A21Cu, 0x506C141Fu, 0xBF812B03u, 0x5847D6BEu, 0x6B45BB4Fu, 0x1811E614u, 0x5E1E3169u, 0x66CE824Fu, 0x5B81C890u, 0xC5192BC5u, 0x633222D1u, 0xC5CAFAD4u, 0xAFEA67F8u, 0xEC4FF8ABu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x55566DACu, 0x414BF12Du, 0xF682DFDAu, 0x207366D4u, 0xACB5CD58u, 0x4B35A46Eu, 0xA4C02043u, 0xC860FD1Du, 0xECE447F0u, 0xB71C8EAFu, 0x53175762u, 0xEA9066EEu, 0x22D0D2F8u, 0x3B5D199Du, 0xA9E889A9u, 0xDD3181FBu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xABC2B7A2u, 0xBE810727u, 0x13362B78u, 0x0E7B337Fu, 0x6DBA179Du, 0xABCFE207u, 0x39826617u, 0xDB6D3904u, 0x0CD9810Eu, 0x756CC776u, 0xB8707B07u, 0x33FF4E77u, 0xE252AE62u, 0x2013A949u, 0xC21D8EECu, 0x1B39C2B5u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x8DF521F5u, 0x50CD5588u, 0x281FEDBDu, 0xF6CE7283u, 0xFD3AF470u, 0x19C6FB41u, 0x4D8B6D19u, 0x1EE7056Cu, 0x037BF42Eu, 0xA9ADB41Eu, 0x5E4DE488u, 0xA8FDBAA3u, 0xCEF2EA48u, 0x64D2ABEDu, 0x96177129u, 0x813E93C0u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x1B3B85D6u, 0x006435A8u, 0x8C5CEC8Eu, 0xA2C44006u, 0x268D29E9u, 0xBF7CA90Bu, 0x22DE6096u, 0x1774FFDEu, 0xCE1CE006u, 0x8692DFC4u, 0xDE45185Eu, 0x3D93EBB2u, 0xF0EB36B5u, 0x4D668C78u, 0xE3AFAA3Fu, 0x29396CF8u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xD63818CFu, 0xCFAA6445u, 0x5A4CE778u, 0x76B32361u, 0x5008180Au, 0x8202C073u, 0xF49809E1u, 0xCE04DD9Au, 0x16BED6FBu, 0x28D870EBu, 0x49E7DED8u, 0x605F85D9u, 0x9BE1E3FDu, 0xC3E1ADA1u, 0x8991EF56u, 0x252E8DA4u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xD08AB048u, 0x28A1F42Eu, 0x8D3F0C8Cu, 0xC2099DCFu, 0xDAF7F7DCu, 0x8996A70Fu, 0x9539E0F2u, 0x7B3308B1u, 0xD5E0061Bu, 0x32E1707Eu, 0x11265252u, 0x36F5E100u, 0xF33AEBC0u, 0xF7D0D911u, 0xFF0FC95Cu, 0xDABF4464u};

int main(void)
{
    /* ---- CASE 01 [normal] tr1 = 0x12345678 ---- */
    __asm__ volatile("# ---- CASE 01 [normal]");
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(1, d1);  /* tr1 ngau nhien */
    ct_set(2, d2);  /* tr2 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_set(4, d4);  /* acc0 ngau nhien */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x12345678u;
      __asm__ volatile("mdupw.m.x tr1, t1  # mdupw.m.x tr1, t1 - t1 = 0x12345678" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] acc0 = 0xDEADBEEF ---- */
    __asm__ volatile("# ---- CASE 02 [normal]");
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0xDEADBEEFu;
      __asm__ volatile("mdupw.m.x acc0, t1  # mdupw.m.x acc0, t1 - t1 = 0xDEADBEEF" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] acc3 = 0xFFFFFFFF ---- */
    __asm__ volatile("# ---- CASE 03 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0xFFFFFFFFu;
      __asm__ volatile("mdupw.m.x acc3, t1  # mdupw.m.x acc3, t1 - t1 = 0xFFFFFFFF" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] tr3 = 0 (nhu mzero) ---- */
    __asm__ volatile("# ---- CASE 04 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mdupw.m.x tr3, t1  # mdupw.m.x tr3, t1 - t1 = 0x00000000" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] tile M=N=K=1 khong anh huong: tr0 = 0x80000001 ---- */
    __asm__ volatile("# ---- CASE 05 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettilemi 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileni 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileki 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x80000001u;
      __asm__ volatile("mdupw.m.x tr0, t1  # mdupw.m.x tr0, t1 - t1 = 0x80000001" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] mdupb.m.x (d_size = 00) chua ho tro -> phai bi bo qua ---- */
    __asm__ volatile("# ---- CASE 06 [edge]");
    ct_set(0, d8);  /* tr0 ngau nhien */
    ct_set(1, d9);  /* tr1 ngau nhien */
    ct_set(2, d10);  /* tr2 ngau nhien */
    ct_set(3, d11);  /* tr3 ngau nhien */
    ct_set(4, d12);  /* acc0 ngau nhien */
    ct_set(5, d13);  /* acc1 ngau nhien */
    ct_set(6, d14);  /* acc2 ngau nhien */
    ct_set(7, d15);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x000000ABu;
      __asm__ volatile(".word 0x3c60012b  # mdupb.m.x tr2, t1  [phai bi tu choi]" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    return 0;
}
