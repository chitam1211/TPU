/* =============================================================================
 * Test C lenh : mmin.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mmin.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = min_signed(ms2[i][j], ms1[imm3][j])
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2
 *   03 [normal] tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)
 *   04 [edge  ] gia tri bien: INT32_MAX/MIN, -1, 0, tran so, vector hang 1
 *   05 [edge  ] vector la hang 3 cua ms1, cac gia tri bien
 *   06 [edge  ] trung thanh ghi md = ms2 (ghi de len chinh nguon)
 *   07 [edge  ] trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu)
 *   08 [edge  ] tile 1x1 (chi phan tu [0][0])
 *   09 [edge  ] tile rong mtilem = 0: lenh van phai hoan thanh
 *   10 [edge  ] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1)
 *   11 [edge  ] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi
 *   12 [edge  ] imm3 = 4 vuot ROWNUM -> chi dung 2 bit thap -> hang 0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1537] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xBB8383CAu, 0x9C99A3CCu, 0x53F1EA49u, 0x7D3B7EB5u, 0x78144723u, 0xF1DA3E11u, 0x4163ED1Cu, 0x07AA0538u, 0x854F9EF1u, 0xCB28B84Bu, 0x94AA8DB9u, 0x8C7D0504u, 0xA546B1F9u, 0x81B58D9Au, 0x6ADA7DB0u, 0x86692EE3u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x9125D76Bu, 0x208A4139u, 0x7A89363Au, 0x7FC013F4u, 0xEC27F08Au, 0x1CCA7A9Du, 0xAFAEDCFBu, 0x440723E8u, 0x2C5F229Bu, 0x68D48688u, 0xEBB4AC11u, 0x2A674FC5u, 0xEC5ACC7Bu, 0x1A9C2ED3u, 0xB019559Cu, 0x617D9DB0u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xE8DCFE07u, 0x3FB74ECDu, 0x62172E3Du, 0xD4148AC5u, 0xFF13113Bu, 0xF7C5C4BAu, 0x6224D6AFu, 0x8E7C0920u, 0xD83E96E7u, 0x9A2DB406u, 0xE667D007u, 0x6B01256Cu, 0x4D1155ACu, 0x1F813997u, 0x7E9A559Cu, 0x8F48D5FAu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x4257DAF6u, 0xB866C32Eu, 0x2F353F53u, 0x9FDF3182u, 0x3CD15EDFu, 0x5911D9EDu, 0x2BEDDB3Fu, 0x6CBCE669u, 0xD2CDF43Fu, 0x6490F775u, 0xE5066908u, 0x485D266Fu, 0xFB8DC3F8u, 0x0ADFD4A7u, 0x7F43111Fu, 0x30FD8BB7u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x281ACFB2u, 0x04AB9A5Fu, 0xFBE98C1Cu, 0x79F24FBFu, 0x1032E870u, 0x79880757u, 0xB3815C16u, 0xA875DBD6u, 0x1C9DA154u, 0x95BA2475u, 0x4D0E5930u, 0xDBC95FBFu, 0x614C24BCu, 0x61454299u, 0xFE3156C5u, 0xF37AF5A4u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xF4507797u, 0x4DD73BDDu, 0x6DC53D44u, 0x8A97E1B7u, 0x87F71BEFu, 0xC2558F25u, 0x3FB3319Fu, 0xAEC08EDDu, 0x4E38FF49u, 0xF38B4BEAu, 0x694AFE26u, 0x9B162A61u, 0x2EB6394Cu, 0x5D518A46u, 0xAFE23AD1u, 0x669B347Cu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xD24796F2u, 0x47ADEE9Du, 0x89A67DECu, 0x67B80795u, 0xF9CC0C43u, 0xB987B095u, 0x2B1890B3u, 0xD953122Cu, 0x72ECC6D1u, 0x70665375u, 0xD5C57E73u, 0x65F9FB28u, 0x78DD44B4u, 0xA784DB4Eu, 0xF2050CDDu, 0x761BA8EAu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xD99AABEEu, 0x9F93CA48u, 0x1C873728u, 0x9653044Fu, 0x887F118Fu, 0x6A63DD29u, 0x75FFB4F4u, 0x09DAF736u, 0x22083AB8u, 0xCDDA6CCAu, 0x99ECCE37u, 0xAD01EB63u, 0x3BBE5E82u, 0xEAC9182Cu, 0x661815D2u, 0xCF362FD1u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x3474ED97u, 0x46D7A420u, 0xAA1B4F5Eu, 0xE5351FC9u, 0xA050C69Cu, 0x68C65E85u, 0xA55C79E0u, 0x7FF26737u, 0x847F9AD5u, 0x28E7DF6Au, 0xEB7A2FF2u, 0xEBED0EA1u, 0xB7F7FE9Cu, 0x79BF7AEBu, 0x753EEAF2u, 0xB48447C9u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xDACE9440u, 0x279C922Eu, 0x0FA8DA04u, 0x530A88DEu, 0x08470DB0u, 0x719E2E67u, 0xA0B0D4E6u, 0x898CC2FEu, 0xE3028343u, 0x7C0E643Cu, 0x444EE2E0u, 0x43805B57u, 0x2C16DBFDu, 0xADC23AC9u, 0xB326F35Eu, 0x7AD1A2FDu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xFE3460CBu, 0xCF1C05AEu, 0xD60F36C1u, 0x72C4E93Bu, 0xFDA9E730u, 0xD2483A6Cu, 0x679B0A77u, 0x3285F1E1u, 0xAD300B71u, 0x97BC949Bu, 0xB96D8422u, 0xBBADFE56u, 0x0313453Cu, 0xD618C064u, 0xDF504F3Eu, 0x30C5F3DDu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x9201919Eu, 0x7CF882EEu, 0x91FB5D3Au, 0xA358FC06u, 0x60A375DBu, 0x0CD50D1Fu, 0x52F07EEAu, 0x37903F2Eu, 0xC8E37B82u, 0x9D795DBBu, 0xB27999C1u, 0xE1C28CC1u, 0x3A857C77u, 0x1B100876u, 0xC06BB7C2u, 0x4F3523E8u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x46CA92D3u, 0x9E1CB8EAu, 0x2B01DF23u, 0x99D3EC8Au, 0x3EBF4F46u, 0xD298A925u, 0x4DA9B2EBu, 0xF7E58468u, 0xF1C51B11u, 0x71EB167Cu, 0x904B1BE6u, 0xEA64FF16u, 0xF4CE6C5Eu, 0x6D4D5AD2u, 0xC6553F49u, 0x39AFFE5Cu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x31C2E0B0u, 0x438CB84Au, 0x415903F4u, 0x161F76CEu, 0xE3AEFBCFu, 0x1C35E388u, 0x8D9E100Fu, 0xC4667297u, 0x7656C75Eu, 0x0D7A15AFu, 0x679F8583u, 0xA4070728u, 0x4F32E84Fu, 0x79FD4CC5u, 0x61ED6121u, 0x9770C7FFu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xC606F7BAu, 0x9A6CA988u, 0x2A4B66C2u, 0x3C5F7A22u, 0x21EF0C4Cu, 0xC13B617Cu, 0x02AEFA7Eu, 0x1D6F3B58u, 0x006FBF12u, 0x51D4B148u, 0x84590DEAu, 0xDECFA0B1u, 0xB0A5BB61u, 0x2DB1884Du, 0x4EB331BDu, 0x74BA4C7Au};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xFBA4738Cu, 0xDA76BB30u, 0x5D98C34Au, 0x7CCA57FAu, 0xFED7CFC0u, 0xE93173E7u, 0x504CD2B6u, 0x8A49EFF7u, 0xD6FFC9B8u, 0xF72BE1ACu, 0xD2F45CE3u, 0xECA25433u, 0xC73A8388u, 0x06D2C615u, 0xDF59D7A3u, 0x0F006B58u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xB61C230Au, 0xD44DCCC8u, 0x7BA4B479u, 0x9E481010u, 0x16EBC14Fu, 0x0B55638Bu, 0x27737FF1u, 0x564FD38Cu, 0x976C4EEBu, 0x32B28629u, 0x2F67C465u, 0x2B16F6C7u, 0xC5766C79u, 0x4D5E1B2Au, 0xAFF10646u, 0x2210B3A8u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x1626F9D0u, 0xF9374DF2u, 0x45C67178u, 0x3A09800Au, 0xEA2A555Bu, 0x9D165F5Bu, 0xA98B10D0u, 0x48BBCFB5u, 0x4F568647u, 0xB912E0B7u, 0xE68AB93Cu, 0x27D38A2Bu, 0xD5AD5B30u, 0xA0117434u, 0xC87FBCF6u, 0xA1C548A6u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xEDFCB16Eu, 0xF242CCF4u, 0xD5AED01Au, 0x43A375A2u, 0x96AA7099u, 0x7F9D1D71u, 0x59B8843Eu, 0x23AFB5F7u, 0x57F8CF1Cu, 0x954F2E4Au, 0xE9301FB5u, 0xCD8B2566u, 0x8EE1B39Eu, 0xE8CC81A9u, 0x2AD50477u, 0x15F6F6D7u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x33143467u, 0x52608C51u, 0xA425CE5Du, 0x09CB9E6Bu, 0x26958AF1u, 0x4A9AB04Fu, 0xAAE7D12Cu, 0x2C9C4FE7u, 0x056678ADu, 0x3B3827A0u, 0x67D2A9A1u, 0x8F3F6B0Du, 0x89E35824u, 0x36564A11u, 0x7D4933FBu, 0x107C0C83u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xD2DA7401u, 0xC44A6C70u, 0xDA1E0E92u, 0xDEC50026u, 0x5664F9A0u, 0xECB1A2B2u, 0x765BF4D0u, 0x57AD2744u, 0xECBCB9CAu, 0xC73B6623u, 0xBE69DA0Au, 0xF33EFB62u, 0x9012045Cu, 0x5D416BF8u, 0x8EDE0B30u, 0xA964BCBAu};

int main(void)
{
    /* ---- CASE 01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0 ---- */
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
      __asm__ volatile(".word 0x645b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc0, acc1, acc2[0] */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2 ---- */
    ct_set(6, d3);  /* ms2 */
    ct_set(4, d4);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x656a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc3, acc2, acc0[2] */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le) ---- */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x65db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc3, acc1, acc2[3] */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien: INT32_MAX/MIN, -1, 0, tran so, vector hang 1 ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x64db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc0, acc1, acc2[1] */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] vector la hang 3 cua ms1, cac gia tri bien ---- */
    ct_set(5, d10);  /* ms2 */
    ct_set(6, d11);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x65db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc0, acc1, acc2[3] */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] trung thanh ghi md = ms2 (ghi de len chinh nguon) ---- */
    ct_set(5, d12);  /* acc1 ngau nhien */
    ct_set(6, d13);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x645b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc1, acc1, acc2[0] */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu) ---- */
    ct_set(5, d14);  /* acc1 ngau nhien */
    ct_set(6, d15);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x64db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc2, acc1, acc2[1] */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] tile 1x1 (chi phan tu [0][0]) ---- */
    ct_set(4, d16);  /* acc0 ngau nhien */
    ct_set(7, d17);  /* acc3 ngau nhien */
    ct_set(5, d18);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x654b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc1, acc0, acc3[2] */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] tile rong mtilem = 0: lenh van phai hoan thanh ---- */
    ct_set(5, d19);  /* acc1 ngau nhien */
    ct_set(6, d20);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x645b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc0, acc1, acc2[0] */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1) ---- */
    ct_set(7, d21);  /* acc3 ngau nhien */
    ct_set(4, d22);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x647a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc1, acc3, acc0[0] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi ---- */
    ct_set(5, d23);  /* acc1 ngau nhien */
    ct_set(6, d24);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x6453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] imm3 = 4 vuot ROWNUM -> chi dung 2 bit thap -> hang 0 ---- */
    ct_set(5, d25);  /* acc1 ngau nhien */
    ct_set(6, d26);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x665b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
