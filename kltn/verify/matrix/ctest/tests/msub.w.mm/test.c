/* =============================================================================
 * Test C lenh : msub.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : msub.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = ms1[i][j] - ms2[i][j] (32-bit, wrap; proposal: src1 - src2)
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x7DA7F1CAu, 0x6C1FC222u, 0x0290DC6Cu, 0x18AFA793u, 0xF0B37E98u, 0x53E1C438u, 0xC4F59F72u, 0x2E819CECu, 0xD3F80B4Du, 0xCD5BA0DAu, 0xF94EC098u, 0xA554441Fu, 0x158826CDu, 0xEBE45D19u, 0xF5533923u, 0x25C7884Cu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x4E5CEEF5u, 0xAF9D2A4Bu, 0xB89C0A4Cu, 0x8DBEFFF7u, 0x2A5EDE5Eu, 0x93F673FFu, 0x7D930AD3u, 0xFB019E8Du, 0x132AE943u, 0x18E762CFu, 0x1D47133Du, 0xF545EE03u, 0x8769BC8Fu, 0xF177F33Fu, 0x3A288F25u, 0xD61F8E64u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xD24F0030u, 0xC0577677u, 0x830166F1u, 0x40B523D2u, 0xC8BB57C8u, 0xF0549250u, 0x124AA032u, 0xBDD63F6Au, 0x1F903790u, 0xE25D0BA2u, 0x06867332u, 0x77EF1E08u, 0xDC1A6399u, 0x111906D8u, 0xC4741D39u, 0x9F188DCDu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x721CB893u, 0xA7EF8502u, 0xBC9CB7F8u, 0x518C391Eu, 0x141C6E02u, 0x1323CE56u, 0x4C69B4C0u, 0x47678F89u, 0xB1F65501u, 0xF7DDB531u, 0x785CA710u, 0x142ED1EDu, 0xB741DDFFu, 0xE500C9E2u, 0x63BE2176u, 0xEFAE3BD5u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xF643239Cu, 0x325BEA23u, 0x36F482C9u, 0x3D131B73u, 0xBE45656Du, 0xAD9CA952u, 0x2BD91B83u, 0xCF2AED5Au, 0x0836078Du, 0xBD11BD87u, 0x5A811BBBu, 0x8FB09A98u, 0x4E5DF3A0u, 0x41433DC9u, 0x66B0153Eu, 0x542EE94Eu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x392FE20Au, 0x292703DDu, 0x0DCE7B61u, 0x656BB10Fu, 0x3F956F36u, 0xF45B0641u, 0xE253055Du, 0x6F0E86FBu, 0x743B93EFu, 0x93ABC95Eu, 0x6D5ED14Cu, 0xC89C80B3u, 0x7B12E0A7u, 0x77697710u, 0xAECEB50Au, 0xF0FEFFBFu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xD0EE3E9Au, 0x2BC10A47u, 0xBFC6CF8Au, 0x539EAD48u, 0x398EF5F5u, 0xFAB32854u, 0x637CB6EEu, 0xB1175D66u, 0x3BE6BB5Bu, 0x6844E65Bu, 0x47C21DC6u, 0xFFA0716Au, 0x0C80C90Du, 0x924B448Cu, 0x98C17190u, 0x3FD6DD8Au};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xE58D6561u, 0x85B4415Bu, 0x1C3FE1BDu, 0x00305530u, 0xE3FDEEEAu, 0xC2F0DAD4u, 0x4F8E6629u, 0x36815EB6u, 0xA5CE3F51u, 0x2C85C430u, 0x867A5B78u, 0xC0EB5803u, 0x833C15A7u, 0x5CAB0C5Au, 0xF5577DF8u, 0x2F93C295u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x56312A8Du, 0x1D05D220u, 0x0F06F234u, 0xD4AC832Bu, 0xBFD40DEFu, 0x30A04279u, 0xB3857355u, 0xFE62BE3Eu, 0xA2024D94u, 0x35ADE678u, 0xB6B0C285u, 0x3D75523Fu, 0xFC821EC5u, 0x10C4DEC1u, 0x934A6BBAu, 0x215B63D9u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x09237811u, 0x39651574u, 0x21C0DF7Bu, 0x13C746BCu, 0xDC4F0929u, 0x30962865u, 0xB294DA29u, 0x421DD2D4u, 0x0A8A81F8u, 0x88FAFCB1u, 0x8EFC4BB4u, 0x1C4B4EB8u, 0xC6BB3E29u, 0x3C91E94Eu, 0x2C65E2A1u, 0xAC11E5B7u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x4CC3891Au, 0xD72B2C19u, 0x27108567u, 0x968E5197u, 0x8806F796u, 0x531F9D7Cu, 0x7F86C6FAu, 0xFA430FFBu, 0xBBB5E609u, 0xD0C05CE0u, 0x197D801Cu, 0x05A40462u, 0xC7D02542u, 0xAF576960u, 0x9E20619Bu, 0xE4935176u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xF2134E6Bu, 0x40A0B3CEu, 0xC53F47F7u, 0xCEDE4EE2u, 0xE5463646u, 0xA027C8F4u, 0x93F8843Du, 0x5C1A4463u, 0xF1510328u, 0x21558C10u, 0x0AE7B6F1u, 0x28A9D271u, 0x3CDD4F9Bu, 0x244FC7A1u, 0x6FD645B4u, 0x5E13CC1Cu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xD01AEC61u, 0x50F9E9FFu, 0xB50ECA46u, 0xE0FCC361u, 0xE52972E8u, 0xD669545Du, 0x297581BEu, 0x9D218208u, 0x3F950FDDu, 0x462FC520u, 0x5544D6F1u, 0x928A04A5u, 0x0688059Au, 0x4D0905BCu, 0xCBA479FCu, 0x26EF4D93u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x35D5844Cu, 0x84618D22u, 0x6ECA8FA4u, 0x2CEE37EFu, 0x91E458C0u, 0x128A6C27u, 0xDE1D49ADu, 0xBD2AC1F3u, 0x60FE846Au, 0x8D9DAFC9u, 0x6FB7A994u, 0xEAED4546u, 0x4B465441u, 0x3132844Bu, 0x08990BE1u, 0x2D95D6EBu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xC708E3EDu, 0xC15E6DB0u, 0xA40B3C8Eu, 0x73071691u, 0x3F779FFFu, 0x50C7D7FFu, 0x2A973D19u, 0xECC72FBDu, 0x43462995u, 0x7452231Du, 0xD06B610Eu, 0xC69526D0u, 0x3DFD2B00u, 0xE0FFE0BDu, 0xD44AD640u, 0xEE747550u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xF6B6DF48u, 0xDFE1D494u, 0xF520076Du, 0x361165FAu, 0x5DE7A50Eu, 0xD3D60680u, 0xFD065358u, 0x3CE95D4Fu, 0x410F4DB7u, 0xD4181843u, 0xD0F4242Eu, 0x9B261D55u, 0xF74D3B45u, 0x75F30A95u, 0x8CC5A6B3u, 0xB1AD7889u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x28B86C55u, 0x3F0AA20Cu, 0x56D913B7u, 0xDD872910u, 0xC6D66B53u, 0xCA1E7FE0u, 0xA504ED37u, 0x62D7DC95u, 0xAA7F635Eu, 0x3744E6CFu, 0xBEFA724Eu, 0xE5D92DBAu, 0x59A19BCBu, 0x32F143CCu, 0x48B5D612u, 0xE4BA7DB2u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x2E100A26u, 0x99D52A93u, 0x9A901609u, 0x1DBAFBFFu, 0x37351C49u, 0xD15B37D5u, 0x65A3EBDCu, 0x951FD515u, 0x4423FE8Au, 0x79FED438u, 0x5B3466BDu, 0x55E8E861u, 0x3E27DD6Cu, 0x748BD9B4u, 0x843A20C4u, 0x31028088u};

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
      __asm__ volatile(".word 0x17db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x17ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc3, acc2, acc0 */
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
      __asm__ volatile(".word 0x17db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x17db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x17db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc1, acc1, acc2 */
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
      __asm__ volatile(".word 0x17eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc2, acc2, acc2 */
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
      __asm__ volatile(".word 0x17cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc1, acc0, acc3 */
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
      __asm__ volatile(".word 0x17db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x17fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm acc1, acc3, acc0 */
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
      __asm__ volatile(".word 0x17d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
