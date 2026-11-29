/* =============================================================================
 * Test C lenh : msrl.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : msrl.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = ms2[i][j] >> ms1[i][j][4:0]
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0
 *   03 [normal] tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic
 *   04 [edge  ] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x4EE36971u, 0x31B243F9u, 0xA118AFD3u, 0xC8827910u, 0x8DC7E6BBu, 0xB7380334u, 0x6A660878u, 0xE11B10FFu, 0x6862F6DFu, 0x82E12E2Fu, 0x11DD1DECu, 0x111BF2F5u, 0x109598FCu, 0x1B48EE20u, 0x1B1A029Eu, 0xF3FF4FCBu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x12950DE5u, 0x6B4B542Du, 0xE377A1A6u, 0x5D04BAAAu, 0x0DA985EFu, 0x84E7D26Du, 0x51B58D31u, 0x417A4D92u, 0x68B5628Eu, 0x46417995u, 0x0FDECAEDu, 0xEB277985u, 0x686CB981u, 0xD2B75609u, 0x983689DBu, 0xF6A70076u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xA5E6DC78u, 0x23658F79u, 0xBAAF04DCu, 0x267C5CF7u, 0x44D6ADB4u, 0xC6A53D04u, 0x762A3195u, 0x75480B5Du, 0x622F900Cu, 0x292843E9u, 0xC8F4D62Au, 0xCC2F6F8Du, 0x59CF9F60u, 0xD199C879u, 0x90118324u, 0xCD0EAFEEu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x80000000u, 0x12345678u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0xF0F0F0F0u, 0x00000001u, 0x0000FFFFu, 0xFFFF0000u, 0x80000001u, 0xDEADBEEFu, 0x00000100u, 0x40000000u, 0xC0000000u, 0x0F0F0F0Fu, 0x00000003u, 0x87654321u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0x00000008u, 0x00000010u, 0x0000001Fu, 0x00000001u, 0x00000007u, 0x0000000Cu, 0x00000003u, 0x0000001Eu, 0x00000000u, 0x0000000Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xC7DDC3E4u, 0x41DA0FF9u, 0x2980C4AFu, 0xA0ED77F5u, 0x42D185CFu, 0xEDFE1932u, 0x54BDA017u, 0x9B65C054u, 0x80E030C3u, 0xD26D05CBu, 0xC7AFAC1Bu, 0x8D1D671Bu, 0x1AB70B79u, 0x5E768BC8u, 0x55BB1A50u, 0x2A1C7F84u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xE0852366u, 0x60D76A51u, 0x2E7661EEu, 0x7D76A104u, 0xCAD60F74u, 0x90D07054u, 0x87B01C43u, 0x733422E5u, 0x8DA573FFu, 0x2848DB5Fu, 0x03D44D45u, 0x1E87BE5Bu, 0xBA658B4Du, 0x49A6B35Du, 0x72FBB56Cu, 0x1240CF4Cu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xD870EA65u, 0x0D02EFB1u, 0xC3AC3479u, 0xD4989FB2u, 0xFFF5C802u, 0x5F3CAAC0u, 0xB9F2B707u, 0x158D7B9Fu, 0x2769CBDBu, 0x5A7B02E5u, 0x92DAFF38u, 0x67ECDF5Fu, 0x2535334Au, 0x86CC61D0u, 0x7D5482CBu, 0xBAF19CDBu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x3232C7F9u, 0x5AD0F29Du, 0x613F6216u, 0x2E98319Fu, 0x08D923CCu, 0x1E45A167u, 0x6370B52Du, 0x8AD9A490u, 0x511C2506u, 0x5A9E55D5u, 0xACB59D9Cu, 0x19FF4886u, 0x035E1493u, 0x5FF83F06u, 0x291C0D17u, 0xD0423C11u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x75CE21FFu, 0x90918E36u, 0x1A36394Fu, 0xE72C8AE3u, 0x3A683723u, 0xDE31F5ACu, 0xCA069CE4u, 0xA909E8B5u, 0x63DE73B4u, 0xE1F883A4u, 0x2D4C6831u, 0xF4C34485u, 0xD8684951u, 0x5D2CF102u, 0x62B39C43u, 0x19568AF6u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x7E9F6450u, 0xDF26B32Fu, 0x9905F38Eu, 0xBC3BB459u, 0xCA81282Cu, 0xB1D50067u, 0xAFE3ED57u, 0x1ADF2B85u, 0xE7F3816Fu, 0x86FD8D14u, 0x28747CAFu, 0x60211D9Cu, 0x92C780DCu, 0xD4B228EAu, 0x09C88CCDu, 0x2FF16E06u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x7C51A8A9u, 0x0BB8EF2Au, 0x23BE04E3u, 0xAAE59A2Bu, 0xFC302129u, 0x8B64F480u, 0x7A29212Cu, 0x998B7534u, 0x39FA5C56u, 0xA50B4041u, 0xA486917Au, 0x5EE357C9u, 0x605FC0EDu, 0x3955A5E9u, 0x53B37FD4u, 0xBC387ED1u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xDA1EE456u, 0x0BB29140u, 0x2E3A1DF1u, 0x62CEEFA6u, 0x1307E35Du, 0xEB0E6F6Bu, 0xC75739A0u, 0x55E3E70Au, 0x466730E5u, 0x3E2BA29Cu, 0xB860C7FAu, 0x6E814DBFu, 0x9DB38777u, 0x589669EDu, 0xACAF7E04u, 0xDD0EEDAEu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x569DBDD7u, 0xE2C01F5Eu, 0xCCAB455Eu, 0xB2DB0B17u, 0x88D67A9Eu, 0x9BF640F3u, 0x5F022FFEu, 0xACE418D4u, 0x3B8DA990u, 0xD7DC49ADu, 0x8CECFF18u, 0x8C59D04Bu, 0xCA558E33u, 0xB5F5C5B7u, 0xDFE559CCu, 0x63CEA281u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xDFB8B2BBu, 0x1A993B9Cu, 0x279869BBu, 0x858C4AFAu, 0x8627C871u, 0xEA68B410u, 0x65F2C0BAu, 0x6615D333u, 0xC0C23CC2u, 0x92190107u, 0x9D6B2986u, 0x3963EAE9u, 0x7CFF181Fu, 0x368BBD5Bu, 0x7911EA09u, 0x6C0899AAu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xD0B989C6u, 0xCBAE76CBu, 0x89634BDCu, 0x54C011FAu, 0xCDBB78CFu, 0x56C35FF6u, 0x0FDD5A43u, 0x65841F5Eu, 0xF589A13Eu, 0x93DAEF2Au, 0x00760474u, 0x06B04449u, 0x97211F1Du, 0x0B9F0949u, 0x3C5E5A2Bu, 0x9B95CC77u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x0D613064u, 0x8E39A0F8u, 0xE85D672Fu, 0xE091D982u, 0xBA9ECDFEu, 0x65352750u, 0x306AB5A2u, 0xA4243DF9u, 0xCE4A2BA3u, 0x0F06BD5Cu, 0x4D1C4656u, 0xEBDC4E27u, 0x246AF183u, 0xB4CCF33Fu, 0xC06C7630u, 0xF6F82393u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xD43B64DCu, 0x44CA7441u, 0x9719D5FAu, 0x63056B55u, 0x9D5E23FAu, 0x62D0DF2Bu, 0xC88911E8u, 0x4F54774Cu, 0xAE38BBA2u, 0x1DDD49B2u, 0x525450D0u, 0xB07C3D5Fu, 0xA7B88DCDu, 0x995A08B0u, 0xB9113BDFu, 0x7C2EE2D7u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xF6A38F01u, 0x5022A055u, 0x2A9C5D0Fu, 0x7CD47A4Du, 0x0D3DCED2u, 0x976A0D30u, 0xF9235F6Du, 0xA46017BDu, 0x5454EC11u, 0x5498C15Au, 0xB4322276u, 0x95D8DAAFu, 0x86B06488u, 0xE49BC9EDu, 0xBBA10EF2u, 0x67E01059u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x7449B1BAu, 0x3586EFC1u, 0x63A5C2F4u, 0xDEC098B7u, 0x30585F3Cu, 0x8CEDE39Cu, 0x1EFE89BFu, 0xBFFDFBB1u, 0xE3536D15u, 0xBFF0581Cu, 0xDB51E803u, 0x22BB3861u, 0x47E9E118u, 0xDCA3EA29u, 0x301FBC9Fu, 0x5C15ECEAu};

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
      __asm__ volatile(".word 0x87db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x87ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc3, acc2, acc0 */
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
      __asm__ volatile(".word 0x87db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc3, acc1, acc2 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000 ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x87db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x87db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc1, acc1, acc2 */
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
      __asm__ volatile(".word 0x87eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc2, acc2, acc2 */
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
      __asm__ volatile(".word 0x87cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc1, acc0, acc3 */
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
      __asm__ volatile(".word 0x87db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x87fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm acc1, acc3, acc0 */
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
      __asm__ volatile(".word 0x87d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
