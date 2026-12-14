/* =============================================================================
 * Test C lenh : mmovw.m.x
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mmovw.m.x md, rs2, rs1
 * Ngu nghia   : md[idx / 4][idx % 4] = x[rs2], idx = 4 bit thap cua rs1
 *               cac phan tu khac giu nguyen
 * Danh sach case:
 *   01 [normal] ghi 0x12345678 vao phan tu 0 cua tr0
 *   02 [normal] ghi vao phan tu 9 ([2][1]) cua acc2
 *   03 [normal] ghi vao phan tu 6 ([1][2]) cua tr1
 *   04 [edge  ] phan tu cuoi idx = 15 cua acc3, 0xFFFFFFFF
 *   05 [edge  ] ghi 0 vao phan tu 5 cua tr3
 *   06 [edge  ] tile M=N=K=1 khong anh huong: phan tu 14 cua acc0
 *   07 [edge  ] idx = 18 -> 4 bit thap = 2 ([0][2]) cua acc1
 * Ghi chu     : Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

__asm__(".include \"matrix_insn.inc\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */
uint32_t ct_out[897] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x5860A5F9u, 0x63A96726u, 0xCFC377BFu, 0x89640F70u, 0x9BC7F95Au, 0xFFC22CFEu, 0x31EDE68Cu, 0x4A394FBCu, 0xBFDBF0F3u, 0xD065BB97u, 0x48E91E62u, 0xE66A38BBu, 0xB2AA9B29u, 0xDC9A8280u, 0x966D7018u, 0x68D4AB9Du};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x31FBEBB4u, 0xB49F6019u, 0x07AD4487u, 0x90B6B354u, 0x962B549Fu, 0xE7D1DEFAu, 0x44532509u, 0xA62F9669u, 0xD206EFB7u, 0x0E8C4D4Bu, 0x00F59F30u, 0xF555A796u, 0xC8885D1Bu, 0xAEE70FC4u, 0x2D016F49u, 0x9390D6E7u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x8BC073C3u, 0x0D8AE990u, 0xBBF67627u, 0x75F9D209u, 0x7F9B8A41u, 0x1C003AA0u, 0x790F3720u, 0x7BF5D85Cu, 0x28F2F835u, 0x098100DBu, 0x27045B1Cu, 0x3002720Cu, 0x35FC83D0u, 0x6B42505Bu, 0xED6CDC18u, 0x44110660u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x332DE012u, 0xE14EC878u, 0x34BF5C5Eu, 0x6261C5E2u, 0x392D1144u, 0x619913E3u, 0x69A61313u, 0x0406FD0Cu, 0x03FA2C3Bu, 0xF9CDC7B9u, 0xAED36061u, 0xEB101ADDu, 0x7C2183DDu, 0x3C53224Au, 0xD0A027CAu, 0x9EB73D2Cu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xED2F21EEu, 0x1A861ED5u, 0x107E4645u, 0xC849E5CFu, 0xA7E54EEDu, 0xF281F036u, 0xC54DD27Au, 0xB26AFF40u, 0x5ABB4858u, 0xB45054EFu, 0x331BD5C9u, 0xD03D375Eu, 0x1A08C7AEu, 0x547E9089u, 0x26D93F9Bu, 0x3512EB71u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xB337D7F8u, 0xF49F4CBBu, 0x144D95E1u, 0x4263283Au, 0xB680E4BAu, 0x65183EA8u, 0x82C75073u, 0xE1D7FE09u, 0xAFD720BFu, 0x66A65319u, 0x14A5A7F2u, 0x198A239Du, 0x0B87FFC4u, 0x68FB3E28u, 0x2757BAA5u, 0x083A62F7u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xD057065Fu, 0x19CC1885u, 0x08554DBFu, 0x1248A56Du, 0x0F12EA51u, 0xF6D77C13u, 0xDDE01D58u, 0xB82C9657u, 0xF30D0EE7u, 0xA6D1D399u, 0x413EC474u, 0x92BBEF56u, 0x60907F4Du, 0xA8567A99u, 0x5EDDC5A4u, 0xA5384E12u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x49CD79C7u, 0xEF6B2C3Eu, 0xFD80F3EAu, 0x6C7D303Fu, 0x9F142C9Cu, 0xC86738D9u, 0x0E8D9C73u, 0xE91ECB21u, 0x1D96130Eu, 0x8A2F9CAFu, 0xEE49D8A4u, 0xA8F126C1u, 0xE2D7EDF2u, 0xE6D403AFu, 0x5E69E89Bu, 0x9FFE8D1Au};

int main(void)
{
    /* ---- CASE 01 [normal] ghi 0x12345678 vao phan tu 0 cua tr0 ---- */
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
      __asm__ volatile("mmovw.m.x tr0, t1, t0  # mmovw.m.x tr0, t1, t0 - t0 = 0, t1 = 0x12345678" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] ghi vao phan tu 9 ([2][1]) cua acc2 ---- */
    __asm__ volatile("# ---- CASE 02 [normal]");
    { register uint32_t a_ asm("t0") = 0x00000009u; register uint32_t b_ asm("t1") = 0xCAFEBABEu;
      __asm__ volatile("mmovw.m.x acc2, t1, t0  # mmovw.m.x acc2, t1, t0 - t0 = 9, t1 = 0xCAFEBABE" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] ghi vao phan tu 6 ([1][2]) cua tr1 ---- */
    __asm__ volatile("# ---- CASE 03 [normal]");
    { register uint32_t a_ asm("t0") = 0x00000006u; register uint32_t b_ asm("t1") = 0x00000042u;
      __asm__ volatile("mmovw.m.x tr1, t1, t0  # mmovw.m.x tr1, t1, t0 - t0 = 6, t1 = 0x00000042" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] phan tu cuoi idx = 15 cua acc3, 0xFFFFFFFF ---- */
    __asm__ volatile("# ---- CASE 04 [edge]");
    { register uint32_t a_ asm("t0") = 0x0000000Fu; register uint32_t b_ asm("t1") = 0xFFFFFFFFu;
      __asm__ volatile("mmovw.m.x acc3, t1, t0  # mmovw.m.x acc3, t1, t0 - t0 = 15, t1 = 0xFFFFFFFF" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] ghi 0 vao phan tu 5 cua tr3 ---- */
    __asm__ volatile("# ---- CASE 05 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000005u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmovw.m.x tr3, t1, t0  # mmovw.m.x tr3, t1, t0 - t0 = 5, t1 = 0x00000000" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] tile M=N=K=1 khong anh huong: phan tu 14 cua acc0 ---- */
    __asm__ volatile("# ---- CASE 06 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettilemi 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileni 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileki 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x0000000Eu; register uint32_t b_ asm("t1") = 0x80000000u;
      __asm__ volatile("mmovw.m.x acc0, t1, t0  # mmovw.m.x acc0, t1, t0 - t0 = 14, t1 = 0x80000000" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] idx = 18 -> 4 bit thap = 2 ([0][2]) cua acc1 ---- */
    __asm__ volatile("# ---- CASE 07 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000012u; register uint32_t b_ asm("t1") = 0x5A5A5A5Au;
      __asm__ volatile("mmovw.m.x acc1, t1, t0  # mmovw.m.x acc1, t1, t0 - t0 = 18, t1 = 0x5A5A5A5A" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    return 0;
}
