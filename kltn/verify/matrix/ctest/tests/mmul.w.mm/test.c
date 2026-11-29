/* =============================================================================
 * Test C lenh : mmul.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mmul.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = low32(ms2[i][j] * ms1[i][j])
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xA1215B62u, 0x13E2849Fu, 0xA7C5398Fu, 0x0BF33434u, 0x33BF8E13u, 0xB85DCF05u, 0x6DD621E4u, 0x604E77D2u, 0x0D87BF7Du, 0x20ED03CBu, 0xD672E8D0u, 0x8A5E6133u, 0x22B50D63u, 0x65339561u, 0x2556A3D0u, 0xA10696BFu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xCB2F7E46u, 0xFDB4023Du, 0xC09608BBu, 0x58BEDACDu, 0x89561622u, 0x7A1034AAu, 0x6C80E24Fu, 0x921BCB3Eu, 0x8EB23EB1u, 0xFFF98039u, 0x48148F8Du, 0x44A38432u, 0xA3596E8Du, 0xCA09279Fu, 0x32399D39u, 0x0D3D3E8Fu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xB102687Eu, 0x103DEA7Fu, 0x37F3E075u, 0x4B8EFD8Au, 0x947C3E8Cu, 0xA35F9325u, 0x45191B2Bu, 0x09928CE9u, 0x1CE97949u, 0xCD840D00u, 0xB05C3929u, 0x93E68FD7u, 0x75F1F175u, 0xEABFAA85u, 0x06AD699Du, 0x9C74CCA5u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x969C0F9Du, 0x3A90D4A3u, 0xF117892Bu, 0x88A394E1u, 0x5F8C47B9u, 0xBFD34278u, 0x603F8331u, 0xC1A008DEu, 0xDD872FD4u, 0xFFE9AD31u, 0x1318094Eu, 0x9FE2BDE1u, 0x14CE1B33u, 0x6462BBCCu, 0x8F92A24Du, 0xCD509B22u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xDB4B7EFAu, 0x57B51F13u, 0x6B9B3287u, 0xA054F9D9u, 0x894CBE8Cu, 0x56A00722u, 0xDFC306C3u, 0xCE9903EDu, 0xBF23B868u, 0x6B675C5Du, 0x409ED0E9u, 0x7DCADB44u, 0x5486A3EFu, 0x6933C4BFu, 0xEBA9DEC3u, 0xF7F1B621u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x47FE698Eu, 0x59EFBADAu, 0x596DEA5Bu, 0x863C2190u, 0xED4CF126u, 0x5340681Fu, 0x0EB2D2B0u, 0xDEFA4108u, 0xA7A4E419u, 0x11349148u, 0x6DD07967u, 0xAF8CFC1Du, 0x01B6B6BEu, 0xBB46C1CBu, 0x7388FDA1u, 0xF297011Bu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x15D5D64Du, 0xA53CF5B2u, 0xC02DB07Eu, 0x1F6F19B3u, 0x85DE3761u, 0xB1B14F1Bu, 0x8550B9DEu, 0x3099CB08u, 0x53C72996u, 0xB2E70DA5u, 0xAC4799D4u, 0x859BA9F3u, 0x799F07FAu, 0x2805DE4Bu, 0x79E715AAu, 0x244592DDu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x20646CC6u, 0x97140D25u, 0x613C2053u, 0x0FB24450u, 0x7CA5EAE1u, 0xFFB3028Au, 0x4CC36674u, 0xB8BA4204u, 0x5F32E6CAu, 0xE69EBD70u, 0xE3821DB4u, 0xC336339Eu, 0x3C7A3A4Du, 0x85F55674u, 0x0B6557FDu, 0xC78B977Bu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xE561F224u, 0xB34EF688u, 0xB39D8DC9u, 0xF6A371CEu, 0x73B35C35u, 0xA7C3F2D5u, 0x60D4985Eu, 0x22DF615Bu, 0xE9968311u, 0xBAC7D034u, 0x1B94DEA7u, 0xC81ADFC1u, 0xF4BA311Du, 0x9C42B847u, 0xC00D44C2u, 0xCFD95DFEu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x99C481F2u, 0x85EE174Bu, 0xAFD63DD8u, 0x003B8726u, 0x95B30E41u, 0xD92B28CCu, 0x6767C3F0u, 0x2D946F62u, 0x4348CC37u, 0xF2EBBB09u, 0x6FEEE09Bu, 0x14CB9EF4u, 0x16D3B2B3u, 0xA27DA72Bu, 0xE7633E06u, 0xED86E74Cu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x30C53099u, 0x10EB8543u, 0xB1CA7BA0u, 0xF3773534u, 0x364B23CEu, 0x574450E1u, 0x9D86A26Du, 0x73425364u, 0xDDEB1E87u, 0x86994D1Eu, 0xD5E9F105u, 0xA50DF5A6u, 0xEF62E5A3u, 0x5EC89F5Bu, 0x857D313Cu, 0xF8E70F90u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x7FDECCF1u, 0xDEB9FA03u, 0x4FC22820u, 0x0E72931Eu, 0xD9E223F1u, 0xB6B26C41u, 0xB6E55BF1u, 0x32A48669u, 0xA4BE00BEu, 0xC3310A96u, 0x5674A6B9u, 0x730F6C11u, 0xA4DD7FD9u, 0xBB19EC9Au, 0x7A9D988Fu, 0xEBE51646u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xC7EDBB82u, 0x4F9351F6u, 0x13B98BE5u, 0x9E49736Fu, 0xAAC67BF7u, 0x7E8B55E4u, 0x16EB4D20u, 0x05FEF234u, 0xA0F7F0EAu, 0x9E75EFEEu, 0x997F136Cu, 0x0382660Au, 0x2C260CF2u, 0x54019932u, 0xCEC7988Eu, 0x38683760u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xB6D67ED5u, 0x579E257Bu, 0x6E95E818u, 0xBD6DBE95u, 0x21907E02u, 0x6B68C218u, 0xBA730B9Cu, 0x623AF151u, 0x23B2EA6Eu, 0x175EB315u, 0xDF32C0ECu, 0xADF60ED7u, 0x61616907u, 0xC591DF85u, 0x2BE271FCu, 0xB8EC914Cu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x1349B41Eu, 0x9B7AE769u, 0x7218F9F7u, 0x932BF960u, 0xFB23429Cu, 0xC6D230FAu, 0x3B5E2981u, 0x815B75E6u, 0xA6573F6Cu, 0xE00E8E14u, 0x03CCF5BCu, 0xA5D7DADAu, 0x50E34BFEu, 0xB92CC9A0u, 0x45752046u, 0x5CBD646Cu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x1E40471Bu, 0x3437DEC7u, 0x3AFCA9DCu, 0xCEB0B4E7u, 0x09185271u, 0xE8C6D04Fu, 0xA780690Du, 0x49072F65u, 0xA0AEBA42u, 0xA561FF75u, 0x2373D459u, 0x4DAA826Bu, 0x55231FB2u, 0x60C708C8u, 0x8F974CE4u, 0x58074853u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x522B149Au, 0xFBF99B32u, 0x4A9BC2F4u, 0x75E5FCD1u, 0xF8AB16DCu, 0xF0F26FEBu, 0x83EFED41u, 0x6CA18E80u, 0xE78AACA1u, 0x802F6574u, 0xCD53E227u, 0xBD129E3Bu, 0xD190F711u, 0x0B98E16Cu, 0x2FF374E7u, 0x19E75743u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x3C7B1488u, 0x2719AA2Du, 0x0FE6264Cu, 0x21113C6Cu, 0x45A67C57u, 0x0D3194F8u, 0x76CA5C67u, 0xCED3CE71u, 0x96875042u, 0xEB637610u, 0x1C1AF4D7u, 0x10741D24u, 0xD7B470A7u, 0xB75CAAB9u, 0x211D995Bu, 0xCA68E0ABu};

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
      __asm__ volatile(".word 0x27db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x27ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc3, acc2, acc0 */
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
      __asm__ volatile(".word 0x27db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x27db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x27db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc1, acc1, acc2 */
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
      __asm__ volatile(".word 0x27eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc2, acc2, acc2 */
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
      __asm__ volatile(".word 0x27cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc1, acc0, acc3 */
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
      __asm__ volatile(".word 0x27db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x27fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm acc1, acc3, acc0 */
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
      __asm__ volatile(".word 0x27d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
