/* =============================================================================
 * Test C lenh : msbe8
 * Nhom lenh   : Load/Store tile (store, ma tran B, e8)
 * Cu phap     : msbe8 ms3, (rs1), rs2
 * Ngu nghia   : mem[base + r*stride ...] <- reg[r][...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = N, so cot = K (e8), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: N=4, K=16, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: N=3, K=8, base=+0x340, stride=24
 *   04 [edge  ] K=5: hang co 1 word day + 1 byte le
 *   05 [edge  ] K=3: chi 3 byte dau moi hang
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de)
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] N = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] K = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han N=9, K=20 -> illegal, khong truyen du lieu
 *   11 [edge  ] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen
 *   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : Vung nho 2 KB: moi case 1 vung trong ct_out, lap day 0xA5 truoc lenh, kiem tra ca 2 KB.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[7681] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x777E3730u, 0xF2B2459Fu, 0xA7B4C129u, 0x5313B5F7u, 0x4006302Fu, 0x430472B3u, 0x64FF1C64u, 0xCC66675Fu, 0x9086EF1Eu, 0x6A790D91u, 0x3BAA932Eu, 0xDD53BF3Cu, 0x8ED8DEC5u, 0xA57F0044u, 0x06FDB88Du, 0x000FFE9Cu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x0BEC7276u, 0x129CFD2Au, 0xB7A9B20Au, 0xFE054267u, 0x69EA5914u, 0x80415499u, 0xD868EC5Du, 0x92262508u, 0x8E661118u, 0xF4CCD4F1u, 0x24093556u, 0xDBF1F63Eu, 0xE4A4F840u, 0x5018B44Cu, 0xB573402Cu, 0xA99A7B14u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xEF93CA29u, 0xA6276FF3u, 0xB1FD83AFu, 0x4935143Fu, 0xC4DF1064u, 0xEA067CC9u, 0xAC311399u, 0x4A1694F8u, 0x1DAEC8BAu, 0x4EC8D13Eu, 0x649F2425u, 0x7EA19EB7u, 0xDD35FFC2u, 0xB7900525u, 0xB55B3A8Du, 0xEA8F9EC8u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x8D4071DBu, 0x93BDC942u, 0x77334658u, 0x35A704B9u, 0x4832202Bu, 0xB0705836u, 0x7473CE04u, 0x072F6F51u, 0xA1068AF6u, 0xECE28629u, 0x85D4FB22u, 0x580F1B19u, 0xB78D8A96u, 0x381D728Eu, 0xB831A3A1u, 0x75FA1828u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x0D6506A6u, 0x7D02E44Cu, 0x69C02A54u, 0xAD68DC9Cu, 0x3C906134u, 0x883A370Au, 0xAD09935Cu, 0x312E6C27u, 0x2C704E34u, 0xFF8419F0u, 0xE09DD4EFu, 0x7C0B3732u, 0xA754CFF0u, 0x812CD070u, 0xE30332C0u, 0xE748F7CEu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xF384D539u, 0x8123F485u, 0x7101DAF5u, 0xEA0FFAC9u, 0x23FFEAE8u, 0x22E1DDA6u, 0xAAAAF62Au, 0x60AAAEDBu, 0x3C2DA0F0u, 0x8517C00Du, 0x039A57EBu, 0x5826E968u, 0x2D0D106Eu, 0x257FB0C4u, 0xC0CC0CDFu, 0x354C2E50u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x4A97902Du, 0x5D522A57u, 0xFA4A724Eu, 0xF1055009u, 0xA7A04247u, 0xD2E07DECu, 0xC85F1B7Au, 0x04123D0Fu, 0xA11547D7u, 0xBF4C1DFAu, 0x8F248DF6u, 0x0E268B66u, 0xB2CBB159u, 0xEB0B5791u, 0xE62C145Bu, 0x94A05401u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x812BEDCFu, 0x7CC64CF2u, 0x898A4241u, 0xF231BEC2u, 0x977F813Cu, 0xDEB5332Bu, 0xD188221Cu, 0x3ACACC49u, 0x18FA6BBBu, 0x9A39BB7Du, 0x967969E3u, 0xB911F0F9u, 0xD7AD320Cu, 0xF1135166u, 0x658E4709u, 0x14ADF4BCu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x9C0141F1u, 0x26D21863u, 0xE405929Eu, 0xAAAAB0D2u, 0x0EBBE349u, 0x639F9703u, 0x5E1BDC2Fu, 0xE373567Eu, 0xE4B449A8u, 0xAA3CCBC4u, 0x1EBD3A37u, 0xC2CEDA2Fu, 0x746274F6u, 0x55E2DBEEu, 0x97038DF3u, 0xDB1BA9EEu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x60162E38u, 0xE67DFD01u, 0x0AE9EB8Bu, 0x4773A6C4u, 0xB63660D3u, 0xCD9CB5B1u, 0xC32EF8B1u, 0xED76F8C9u, 0x04F34BD5u, 0x30B515F4u, 0xCA633874u, 0x5D146845u, 0x43403EB8u, 0x85E40BC3u, 0xEE3F738Au, 0x3AC5ADD5u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xAA2268B4u, 0x2D459CE6u, 0xAAB14C8Du, 0xF442B532u, 0x1809A316u, 0xF5CB4324u, 0x5D4AB215u, 0x50A70911u, 0x85254D91u, 0x273AD816u, 0x7FBAA56Cu, 0x9A05D4BDu, 0xBC9E2BB1u, 0x3F3B6F46u, 0x1A123669u, 0x76A7EA7Au};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xF900799Bu, 0x4304A244u, 0x351E5A0Du, 0x07DA3B04u, 0x402F15B3u, 0x3F8AB42Du, 0x0C9F78BBu, 0xD7278CF1u, 0xF4068EB0u, 0x66653233u, 0xD3300609u, 0x0C8FA6AAu, 0xDA9B1087u, 0xB7E2C244u, 0x3E16219Fu, 0xD1880399u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x494640E2u, 0x4EDD5877u, 0xD691D101u, 0x3979BE37u, 0xA96FBA91u, 0xC042D68Fu, 0x696224E8u, 0xFF82E077u, 0xC6A9284Fu, 0x0356D4C0u, 0x63BB7724u, 0x80BC2FDDu, 0xAD561F53u, 0x77B1DBA1u, 0x7BCDE132u, 0xB09B40F5u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xDF66829Eu, 0x878CABC7u, 0x3B16D8EFu, 0x3256C033u, 0x3CECF75Bu, 0x7DD73AB5u, 0x50D8CA7Du, 0xFE921883u, 0x12C25C78u, 0x3FE36E3Bu, 0x2E725E41u, 0x37E9D3ABu, 0x29B083B9u, 0x6FC999F8u, 0xC7E806E5u, 0xBFBA4BA2u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xB246979Du, 0x64BA19B7u, 0x2C042578u, 0xDF84C572u, 0x35D4ACA5u, 0xB1882D6Eu, 0x93D36BE3u, 0xCEFB9590u, 0x807B0C93u, 0x2B03F2DDu, 0x0E288DCEu, 0x1287BE6Au, 0xE6425F32u, 0x67A798BBu, 0x7B196063u, 0x4973A81Eu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xCD9AAD14u, 0xCDDD8746u, 0xBB058E11u, 0x00E653C5u, 0xE2CB5066u, 0x1A725698u, 0xCE15A5C1u, 0xE248F790u, 0x752861C4u, 0x1192F67Bu, 0x3A2160EFu, 0x1B163064u, 0x696CA0B9u, 0xF52EE224u, 0x1694CC31u, 0xA93B8A04u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x4E19F6CDu, 0xF68FA91Bu, 0x272B938Bu, 0xD622FD9Cu, 0x0696B7DDu, 0x2AE4ACDFu, 0x7BA90D89u, 0x140CE2C4u, 0x9D751D4Au, 0x5A273A76u, 0x4EE3F174u, 0x31D594E7u, 0x0DB3EFC2u, 0xB331795Bu, 0x4CC6D804u, 0x66ACA995u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xCE53E3C8u, 0x94EAB08Bu, 0x648D313Bu, 0x44F72655u, 0x058E8A08u, 0xE9581A83u, 0xB2BBCD42u, 0x554ECCE2u, 0xED6F05ABu, 0x70DC1814u, 0x351FC268u, 0x66D5CE5Cu, 0xC3869CE0u, 0xD1E85BE9u, 0x95DE7640u, 0x7D1A4A41u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x573B9C8Fu, 0xDA4AB19Cu, 0xB4AE4190u, 0x48B87B1Fu, 0x4787DA05u, 0x735A3DFFu, 0xFF3B202Au, 0x203B180Fu, 0x7CEA37D9u, 0x29435F58u, 0xFB674055u, 0x60251984u, 0x7F57AF26u, 0x1239CDB5u, 0x49D5D573u, 0x1A1A127Bu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x21C979FAu, 0x2601C0BCu, 0x515252EAu, 0x80F16A70u, 0xEE2938F0u, 0x20D91B1Fu, 0xF32380EFu, 0xD877CBEBu, 0xDDE1826Fu, 0xCCC1103Au, 0xB9348636u, 0x7935CEF5u, 0x576BFEAEu, 0x33E4899Bu, 0xD5A65732u, 0xAA73DC2Eu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xFC459CE6u, 0x5870D233u, 0xA388E6E3u, 0xB2CB049Du, 0xD26392CDu, 0x625E7FF5u, 0x24037AD0u, 0xB7CC7ED3u, 0xE1A84E29u, 0xCA2EAD42u, 0x88269D54u, 0xC269429Bu, 0x25887F1Au, 0xA43D02FAu, 0xDEE94E30u, 0x2BBAB1D3u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x7E223D1Eu, 0x5C28FC7Cu, 0x339BC60Cu, 0xC6FA473Eu, 0x9AA04DC8u, 0xD7F02950u, 0xAEDF86A1u, 0x2021A297u, 0x4213B68Bu, 0x19F09463u, 0xFFD75119u, 0xD821FCA2u, 0x3BF32D2Du, 0xA18D8EC3u, 0xC7673CCFu, 0x5E4D4607u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x72848057u, 0xFA2E0154u, 0xD1D27431u, 0xE0EBADA7u, 0xE83F9C62u, 0xD69A01B6u, 0xDA756447u, 0x7C10907Bu, 0xBAA6DE5Fu, 0x977D63A8u, 0x1A1A623Eu, 0x65A2D62Eu, 0x1676C3D3u, 0x950AA954u, 0xEF66B1FFu, 0x7D5E6D4Fu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x106423FDu, 0xE18130D7u, 0x25E31070u, 0x1F22170Eu, 0xCC604F16u, 0xAAB6D705u, 0x3B956E92u, 0x2067FE6Au, 0xF7A8E2B5u, 0x2B06A41Au, 0xCCC9C42Fu, 0x915CE858u, 0x4583D35Fu, 0x12B74DD9u, 0x96352ADAu, 0x7025D127u};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: N=4, K=16, base=+0x100, stride=16 ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(3, d1);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 260u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200 ---- */
    ct_set(0, d2);  /* tr0 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_fill(&ct_out[641], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3076u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: N=3, K=8, base=+0x340, stride=24 ---- */
    ct_set(0, d4);  /* tr0 ngau nhien */
    ct_set(3, d5);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1281], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1004002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 8 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 5956u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[1793]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] K=5: hang co 1 word day + 1 byte le ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(3, d7);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1921], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 8708u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[2433]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] K=3: chi 3 byte dau moi hang ---- */
    ct_set(0, d8);  /* tr0 ngau nhien */
    ct_set(3, d9);  /* tr3 ngau nhien */
    ct_fill(&ct_out[2561], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 11396u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x480, stride 16 */
    ct_dump(&ct_out[3073]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de) ---- */
    ct_set(0, d10);  /* tr0 ngau nhien */
    ct_set(3, d11);  /* tr3 ngau nhien */
    ct_fill(&ct_out[3201], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 14084u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x500, stride 0 */
    ct_dump(&ct_out[3713]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] base o cuoi vung 2 KB: +0x7C0..+0x7FF ---- */
    ct_set(0, d12);  /* tr0 ngau nhien */
    ct_set(3, d13);  /* tr3 ngau nhien */
    ct_fill(&ct_out[3841], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 17348u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x7C0, stride 16 */
    ct_dump(&ct_out[4353]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] N = 0: tile rong -> khong truyen du lieu ---- */
    ct_set(0, d14);  /* tr0 ngau nhien */
    ct_set(3, d15);  /* tr3 ngau nhien */
    ct_fill(&ct_out[4481], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 18180u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[4993]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] K = 0: hang rong -> khong truyen du lieu ---- */
    ct_set(0, d16);  /* tr0 ngau nhien */
    ct_set(3, d17);  /* tr3 ngau nhien */
    ct_fill(&ct_out[5121], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 20740u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[5633]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han N=9, K=20 -> illegal, khong truyen du lieu ---- */
    ct_set(0, d18);  /* tr0 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_fill(&ct_out[5761], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x100a002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 20 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 24580u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 - base +0x600, stride 16 */
    ct_dump(&ct_out[6273]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen ---- */
    ct_set(0, d20);  /* tr0 ngau nhien */
    ct_set(3, d21);  /* tr3 ngau nhien */
    ct_fill(&ct_out[6401], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 27396u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x166281ab" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr3, (t0), t1 - base +0x700, stride 16 */
    ct_dump(&ct_out[6913]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua ---- */
    ct_set(0, d22);  /* tr0 ngau nhien */
    ct_set(3, d23);  /* tr3 ngau nhien */
    ct_fill(&ct_out[7041], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 28420u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662842b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe8 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[7553]);
    ct_out[0] = 12;

    return 0;
}
