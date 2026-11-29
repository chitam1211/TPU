/* =============================================================================
 * Test C lenh : mmulh.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mmulh.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = high32(ms2[i][j] * ms1[imm3][j]) (co dau 64-bit)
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x072DB0C2u, 0x31459DD6u, 0xAD0CA01Cu, 0x11EE91AAu, 0xF1B88AB1u, 0xC099A843u, 0xACA5E9CFu, 0x53C440FCu, 0x6C690A68u, 0x65FB557Bu, 0xD5E84286u, 0x53B610EAu, 0x49F00AE2u, 0xF701A1A2u, 0x76646F20u, 0xC4EA786Eu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x63F49964u, 0xEC210FADu, 0x4D6201E4u, 0xDA274D64u, 0x68776430u, 0x7AB7D436u, 0xBFC29EC6u, 0x3E95817Du, 0x2DB19CE9u, 0x0403A9C0u, 0x9E859367u, 0x20735F13u, 0x623B397Eu, 0x2924966Fu, 0x09718E96u, 0x1D97213Au};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x800015DCu, 0x6D251065u, 0x56EE76CDu, 0xD9C027ABu, 0x230D8836u, 0xF888799Au, 0xD6AFBAB8u, 0x69B475D2u, 0xC70BB3D9u, 0x4A086DF0u, 0x10B68CF4u, 0xB5885FD5u, 0xFB341E76u, 0xB7E4B12Du, 0xD12AC1BAu, 0x45F9982Bu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x7280154Au, 0x02A0F861u, 0x68A2CD45u, 0x004E6F2Au, 0xF76164EDu, 0xFC3AA843u, 0xA46E2D8Fu, 0x6288D60Du, 0x0DE26DD3u, 0x80A5055Fu, 0x760E59EBu, 0x48F8AAD4u, 0x75615F2Eu, 0x6AEC576Fu, 0xCBE324F7u, 0xAFC9E999u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x690C5CE1u, 0x16E6A4B2u, 0xD04622C9u, 0x21B1419Bu, 0x643427FEu, 0xA95FA9BFu, 0xB930617Eu, 0x188389A6u, 0x0E2DEDE1u, 0x7E4B42A4u, 0x80DA9F94u, 0xDBF50039u, 0xF5129376u, 0x7613AD93u, 0x21273A2Cu, 0x9C5C0AC4u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xB3EA4177u, 0x66CE2682u, 0x5BCD5B9Bu, 0xC141B9D7u, 0x666BE9A8u, 0xAFEEE19Fu, 0xCC4B5AE2u, 0x8746E835u, 0x83B5662Cu, 0x59DB3B9Bu, 0x14CB0019u, 0x1F9A5E8Cu, 0x64B4DEDEu, 0x5E8318EAu, 0x98C3B308u, 0xE1F47E82u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x6A6C7AD3u, 0x2A827389u, 0xE5938F10u, 0x698C3A39u, 0xDA7AF33Cu, 0x67F95B2Du, 0x3BFFDAC9u, 0xCBA28301u, 0xE9FAC5DFu, 0x261688F5u, 0x94BB1CD1u, 0xE4E4ED27u, 0xEBF58089u, 0xCDA30ACCu, 0xC84F6A70u, 0x15351DC3u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xCE459108u, 0x9B4B1E83u, 0x0233D325u, 0x2D0C3AD8u, 0x3D5D6C84u, 0xB337668Eu, 0x40A75658u, 0x43BF92E3u, 0x836AE73Eu, 0x7A02DFE9u, 0xCFE7F1A9u, 0x899E3C22u, 0x4EA18B3Fu, 0xC5B77DF7u, 0x79A2CB3Eu, 0xC029957Cu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xE46F0E54u, 0xE8DB537Eu, 0xDE94FC0Du, 0xF5E8101Fu, 0x9011C05Fu, 0x6A1F5756u, 0xFBF87BCAu, 0x7834FBCEu, 0xAB33AECFu, 0x025C74A1u, 0x51167827u, 0x6C6B3825u, 0x0687B08Au, 0x1CC5C5DFu, 0x052DC514u, 0xDA3CE71Cu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xCAE9CC4Bu, 0xC6CF93C2u, 0xA15EAE10u, 0x85E680A0u, 0x6BBE3510u, 0xE24E32FEu, 0x7E23B2FDu, 0x4BCF5D60u, 0x70A0D947u, 0x5E1A88C3u, 0xE5B67926u, 0xE58739D5u, 0xF6B5FC04u, 0x799F9A24u, 0x5C4082EEu, 0x3D4A4FDDu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x77169B0Eu, 0x39F30336u, 0x21CCB7CFu, 0xD59E8DDDu, 0x9A584580u, 0xBC42FD2Au, 0xCBF5D394u, 0xF83E618Eu, 0xFE3C10AAu, 0x43B03B09u, 0x61E75061u, 0xEB44D69Cu, 0xAA03FDFBu, 0x6CEFE6F4u, 0xB975488Cu, 0xF4C02DDAu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x71910A6Fu, 0xCA56EBC9u, 0x717331D0u, 0x9A61D516u, 0x951E3231u, 0x2A56EC6Fu, 0x7A86B781u, 0xB5A3C09Bu, 0x87AFD5BDu, 0x54E5D8E8u, 0x879C661Bu, 0x0420F52Cu, 0x13D66337u, 0x1AA499ADu, 0xCB59D710u, 0x41911C01u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x9F94808Du, 0xF70F9F68u, 0x2AF36914u, 0xF289EAC5u, 0xAB1A06CAu, 0xDB12FE1Bu, 0x31DCFEEAu, 0x0AE81CF7u, 0x36525B50u, 0xF5320BCAu, 0xBA69442Fu, 0x9964B262u, 0x9FF1DC50u, 0x1EB0B2D5u, 0x7F956306u, 0x7CB8AD69u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x4E64D8ECu, 0x7D2A564Bu, 0xB29D4C5Fu, 0x96AA79EDu, 0x66C6A859u, 0x4065299Bu, 0x6BF388CBu, 0xAE241DF0u, 0x578367C8u, 0xE272FF30u, 0xD8D85E36u, 0x7942C0A1u, 0x6009F957u, 0x2DBC280Eu, 0x5B7EFEBCu, 0x82249F49u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x0E66F8D9u, 0x853F9C4Eu, 0x387BE92Au, 0x2CD1C89Au, 0x7A07F3D3u, 0x2544B2E5u, 0xDA15AC29u, 0x3805E4C3u, 0x8D348476u, 0x0E838D75u, 0xE8CCD59Du, 0x3B0AC062u, 0xA8A40843u, 0xCC6A3874u, 0x1A9F4AA2u, 0x23865912u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x09AD7BF9u, 0x60AC1128u, 0x654CD508u, 0x69EEEF3Au, 0x3B9EB9A0u, 0x64CEF8C7u, 0x9B2A960Bu, 0xB1664C82u, 0x07B71C9Du, 0x45C60CB2u, 0x96BDF080u, 0x46E6A9A8u, 0x236D63ADu, 0xAEF90251u, 0xCF696653u, 0x8E5F86CDu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x10803A0Cu, 0xFA9BD4DAu, 0xBAAF3EA3u, 0xEB5B67CEu, 0xE922D92Bu, 0x5577949Eu, 0xC2D5EABBu, 0x0926E57Fu, 0xA430E75Au, 0x9CE29810u, 0xB12DFDEDu, 0xBCFFC6EBu, 0x4B392956u, 0x97F30B07u, 0x2A2906DAu, 0xFD4ED70Cu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x08E0F1BFu, 0x7C239150u, 0x26E1CC76u, 0x22D96850u, 0xB1AF41DCu, 0xA6A2A50Fu, 0xE391D957u, 0x93433EE3u, 0x17BCAA3Eu, 0xB2B35329u, 0xE42578FFu, 0xB6EE418Eu, 0xE508826Fu, 0x87A1BEB1u, 0x63B53381u, 0xCC129ADDu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x8B346B75u, 0xAD9779E8u, 0xC290B25Fu, 0x513CDF81u, 0x2C488B29u, 0x6C6D7812u, 0xEA13F18Eu, 0x63B644F0u, 0x3E19FC5Cu, 0xF31A7AD8u, 0x9D1BB967u, 0x5A730822u, 0xD7373A66u, 0xD2444EC1u, 0x064C291Fu, 0x19AB062Au};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x53961146u, 0x1EE9FFE2u, 0xE1413100u, 0xD5B2C7D1u, 0x299E6091u, 0xA0620B55u, 0x0052B85Cu, 0xA112CA3Au, 0xF7CFD748u, 0xA3056469u, 0x489F73B6u, 0xC74EFB2Au, 0x34B1DC4Fu, 0xA0C1A0EFu, 0xF206B55Eu, 0x6B2791D7u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x1AFB783Cu, 0xC0351750u, 0x8370E33Cu, 0xA5B22959u, 0x2CFDDBE9u, 0xD351FD21u, 0x970659FCu, 0x23B0EEA3u, 0x54E79644u, 0x6AD8A626u, 0x9EF78F8Bu, 0x2CA9F848u, 0x7F3A9871u, 0xDDD7CF5Au, 0x80B32BA9u, 0xFCAB6C4Bu};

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
      __asm__ volatile(".word 0x345b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x356a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x35db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc3, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x34db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x35db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x345b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x34db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x354b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x345b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x347a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x3453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x365b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
