/* =============================================================================
 * Test C lenh : mumax.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mumax.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = max_unsigned(ms2[i][j], ms1[i][j])
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0
 *   03 [normal] tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic
 *   04 [edge  ] gia tri bien: INT32_MAX/MIN, -1, 0, tran so
 *   05 [edge  ] trung thanh ghi md = ms2 (ghi de len chinh nguon)
 *   06 [edge  ] trung thanh ghi md = ms1 = ms2 (ca 3 la acc2)
 *   07 [edge  ] tile 1x1 (chi phan tu [0][0])
 *   08 [edge  ] tile rong mtilem = 0: lenh van phai hoan thanh
 *   09 [edge  ] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1)
 *   10 [edge  ] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1281] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x5BE599F1u, 0x13D44974u, 0xA040CF14u, 0xB0BF7C3Fu, 0x2C0D44C3u, 0x0C5F8E84u, 0x07849A71u, 0x8F956032u, 0xC04816ADu, 0xE42BBC47u, 0x099D9E96u, 0x29197235u, 0xA5EBDF67u, 0x7472F225u, 0x86185300u, 0x612EAC29u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xEA0760DCu, 0x6A369968u, 0xA057ECE0u, 0x5B0FA0C8u, 0x90B7A4CFu, 0x5CAA2920u, 0x407D612Du, 0x3AB62B54u, 0xA9DC47FDu, 0xBF5838D1u, 0x3CA324E9u, 0x8B04E691u, 0xAC6BFF7Fu, 0x89E4C291u, 0x9CB74B1Fu, 0x1A69D92Du};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x26547CCBu, 0x216712DAu, 0x2E43D98Du, 0xDF3B659Eu, 0x45C6413Bu, 0xD0AE488Fu, 0x8C2060AFu, 0x17151079u, 0xB59F8DDDu, 0xA709F80Cu, 0xEBF39847u, 0x9E429C77u, 0xF61C9A64u, 0x6175DAC5u, 0x37E6F0C1u, 0xEAE564AEu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x8F835924u, 0xC1EE5A04u, 0xF14FBC51u, 0x5294C645u, 0xC975FB38u, 0x387C0114u, 0xEB771880u, 0xF7624229u, 0x5E63370Cu, 0x31165BA9u, 0x6A38BA4Du, 0xACFC0D42u, 0xFDF343B7u, 0x4F3E1F57u, 0x3DC063E5u, 0x143E5995u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xDD75CE86u, 0x5E01044Eu, 0xAC495919u, 0x6290047Fu, 0xAA056CA1u, 0x940831BEu, 0x66448B9Eu, 0x438FEA2Du, 0x5E517957u, 0xFBD341A7u, 0xCF95C074u, 0x7C0B36AFu, 0x4478B3EFu, 0x5414E45Fu, 0x01410851u, 0xC0869DE8u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xF454788Bu, 0x97C1DB2Du, 0xE549E850u, 0xBF76BB87u, 0x3CB7FAC1u, 0x25BF2E2Cu, 0x0A0C3555u, 0x5FF72DBFu, 0xCE7B42FCu, 0xEE8D8652u, 0x99735CA4u, 0xB448C70Fu, 0x7C322159u, 0xA536AF0Eu, 0xAFA442F3u, 0x41F5F462u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x09617526u, 0xB61CA67Au, 0x432AF979u, 0x383FFC17u, 0xAE2471F8u, 0xE7232B0Fu, 0x1779E9BCu, 0x767E164Bu, 0x6C32C329u, 0x3AE6216Du, 0x4B65D67Du, 0x5BD93473u, 0x8887143Cu, 0x945F0419u, 0xB76CE6D8u, 0x891E03E6u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xBA7E362Eu, 0x1A3BDEE5u, 0xF25D539Bu, 0x84A5AE34u, 0xB2C11066u, 0x38EE0B18u, 0x03C712F8u, 0x297EDFECu, 0xCE0AF462u, 0x7B506C4Fu, 0xDB5BAAC7u, 0xA4A9B544u, 0xFEC8C25Cu, 0x6C0ED5ADu, 0x36127A86u, 0xD96A46A9u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xEB28A4A1u, 0x9127D781u, 0xB361A81Bu, 0x59981404u, 0x002674F4u, 0xB3B49892u, 0x5A9AE795u, 0x6A7C1368u, 0x09C2D3D3u, 0x34C64649u, 0xA81E698Du, 0x083B70F2u, 0xF4731C6Fu, 0x278916F1u, 0x3C509F20u, 0xDBE8CDE6u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xBF81680Fu, 0xD166BECFu, 0xD2E24555u, 0x1275BDF4u, 0xB5578BAEu, 0x7157441Cu, 0xD7761855u, 0x6AE065CFu, 0xC4BA9BBAu, 0xD7C489EEu, 0xDE5F664Au, 0x2E9132C1u, 0x6F93C52Cu, 0x401A47EAu, 0x83690A5Fu, 0xCAAE446Bu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x98AFE8E3u, 0x7E3750C0u, 0x08C53D60u, 0x93BDBDEAu, 0xC2BF2037u, 0x00ED559Eu, 0x5D31CC0Bu, 0xDB035E95u, 0x79B74749u, 0x1952655Eu, 0xC03B9EE9u, 0x077F8800u, 0x3B74E00Cu, 0x1E6B05FDu, 0x57BD7357u, 0x2E5C0E7Cu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xB55F6238u, 0x7A224DCDu, 0x70E4527Eu, 0x9DE7D82Fu, 0x2E75CB6Au, 0x0BBB6C14u, 0x751FCA72u, 0x39A598C0u, 0xC1887F9Cu, 0xD0343C0Fu, 0x56B16768u, 0x4F616053u, 0xDC017DEBu, 0x9C956A3Au, 0xF41AC64Bu, 0x3C8ABCF1u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x870EAD57u, 0x6769A5A4u, 0xE0251BCCu, 0x55C1C511u, 0x6E94238Eu, 0x706D53DFu, 0x05A548AEu, 0xEEB74A12u, 0x99FDCB20u, 0x846C9FBBu, 0x25AE81D4u, 0x22184720u, 0x0B98BC8Au, 0xA0B0D17Eu, 0x6F88B323u, 0x735C23AFu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xA77A829Fu, 0xD5E68C95u, 0x854AE8F5u, 0x90E498C8u, 0xF6CCCB95u, 0x56F0D875u, 0x71B1EB6Au, 0xB25BF020u, 0xE90772CCu, 0xBA6B5E58u, 0xC0994D3Au, 0xECB6F7BBu, 0xEDE76131u, 0x0F9DAC74u, 0x8B71C690u, 0x3816DC86u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x9F394CD2u, 0x1E75190Bu, 0x2C094602u, 0x8590173Eu, 0xBF3B3D84u, 0xE719FC72u, 0x72071156u, 0xBA4ED8F3u, 0x2A1DDC51u, 0x330DA859u, 0x2B7A6F5Cu, 0xD2B0C04Bu, 0x27D535B7u, 0x044DDE0Du, 0x0BF62DC4u, 0x963ADAE3u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xFB8E062Cu, 0x6702CCC9u, 0x10397CFDu, 0x795986CAu, 0x2ED2AB7Eu, 0x348A7BE0u, 0x78C1EDFBu, 0x6EE7E41Bu, 0x15EB64A6u, 0x28FB19DDu, 0x167AD7FCu, 0x1E65EF43u, 0xB7E426BCu, 0x761B7383u, 0x7BBFFAB2u, 0x498914D4u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xDC22C830u, 0xAB3E6D7Au, 0x5D49B22Eu, 0xE775C227u, 0x9F9FB705u, 0x90CDCA9Au, 0x9D4C7F36u, 0x0B3C0688u, 0x71D1E5EDu, 0x84482A79u, 0xEA46B611u, 0xC17C1BC6u, 0xBD81F119u, 0x5FEB9335u, 0xB9D67303u, 0x2101FE0Au};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x154FD243u, 0xD9061EA8u, 0x8F9A94C8u, 0x8C1703F5u, 0x309C32AEu, 0xF697D6CAu, 0xDCA88CD3u, 0xE41639DDu, 0xDF98798Bu, 0xBC32340Cu, 0xED5E01DFu, 0x52E4B531u, 0xB43AFF30u, 0x892A0B9Fu, 0x78CF4D0Cu, 0x181BB786u};

int main(void)
{
    /* ---- CASE 01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien ---- */
    ct_set(5, d0);  /* acc1 ngau nhien */
    ct_set(6, d1);  /* acc2 ngau nhien */
    ct_set(4, d2);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0 ---- */
    ct_set(6, d3);  /* ms2 */
    ct_set(4, d4);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc3, acc2, acc0 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic ---- */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc3, acc1, acc2 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien: INT32_MAX/MIN, -1, 0, tran so ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] trung thanh ghi md = ms2 (ghi de len chinh nguon) ---- */
    ct_set(5, d10);  /* acc1 ngau nhien */
    ct_set(6, d11);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc1, acc1, acc2 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] trung thanh ghi md = ms1 = ms2 (ca 3 la acc2) ---- */
    ct_set(6, d12);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc2, acc2, acc2 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] tile 1x1 (chi phan tu [0][0]) ---- */
    ct_set(4, d13);  /* acc0 ngau nhien */
    ct_set(7, d14);  /* acc3 ngau nhien */
    ct_set(5, d15);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc1, acc0, acc3 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] tile rong mtilem = 0: lenh van phai hoan thanh ---- */
    ct_set(5, d16);  /* acc1 ngau nhien */
    ct_set(6, d17);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1) ---- */
    ct_set(7, d18);  /* acc3 ngau nhien */
    ct_set(4, d19);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm acc1, acc3, acc0 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi ---- */
    ct_set(5, d20);  /* acc1 ngau nhien */
    ct_set(6, d21);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x57d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
