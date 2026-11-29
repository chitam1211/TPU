/* =============================================================================
 * Test C lenh : mumin.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mumin.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = min_unsigned(ms2[i][j], ms1[imm3][j])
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x9B4F7783u, 0xAE0316F4u, 0x2D389F9Bu, 0x387272ACu, 0x6483188Eu, 0xB8392440u, 0xF6182113u, 0x2FECEDFEu, 0x60D14549u, 0x401720BBu, 0x93971A20u, 0xBFC82869u, 0x20C8F18Eu, 0xEDD60CE5u, 0x5B788CFFu, 0xC5C52450u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xC962CA96u, 0xEECFE8C6u, 0x448BC87Du, 0xF56571AAu, 0x93D25A8Au, 0x6587741Du, 0xFB1364B2u, 0xC43650D9u, 0x10A5347Fu, 0xBF24ACE9u, 0x4D9D9451u, 0x82086D3Au, 0x3E203B00u, 0xD59FDED3u, 0x7F84232Du, 0x4022D21Cu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xCACC714Cu, 0xC94FC774u, 0xA4B1D3FDu, 0x6F01824Eu, 0xB32E712Au, 0xB018E474u, 0xFE31129Eu, 0xADFD09CAu, 0x9E95AB49u, 0xBF1C94A5u, 0xFE58E698u, 0x48810ECCu, 0x9840C978u, 0x466448EEu, 0x9D9289C3u, 0x818FE14Fu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xA8F174A4u, 0x1E53C297u, 0xB881FACBu, 0xC79835D2u, 0x423D1CAAu, 0x537BAE82u, 0x51FBE7C6u, 0x0E298863u, 0xAF93CE3Eu, 0xC40F5A34u, 0xF47E7C65u, 0xBA319C7Du, 0x90081597u, 0x0C7C2476u, 0x8179385Du, 0x8F22391Cu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xEC827E92u, 0xB2E15D72u, 0xBF11712Au, 0x4289F4ECu, 0x38994B81u, 0x048D00FEu, 0x8B170C6Fu, 0x2E6DC639u, 0xBDED4166u, 0xC7922720u, 0x3091A211u, 0xE548E033u, 0xD57B9391u, 0x8E1C4D0Du, 0xD5C727CBu, 0x59DE0C7Du};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x3560335Fu, 0x35D8FB0Au, 0xC5263A8Cu, 0x5827E5F9u, 0xAA40689Cu, 0x62DB97E2u, 0x02114764u, 0xFFC66591u, 0x6ED6251Au, 0xD1820427u, 0x1B9326B2u, 0xFE2284C3u, 0x31DF2DD8u, 0xD366C415u, 0x0A67BC83u, 0xD636BD34u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x77B07F3Cu, 0xD2FE860Du, 0x71567781u, 0x1AC85791u, 0x6BF1B606u, 0x60E3572Fu, 0x665ACB53u, 0xA688220Cu, 0x4D1BEEEAu, 0xBB6A81CCu, 0x50262FFAu, 0xA6F299B1u, 0xA7CE2E3Bu, 0x2439C58Eu, 0xF3B2B460u, 0x8D9E1E19u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x538CD4E8u, 0x455F3252u, 0x529E15F7u, 0xFD29C4D1u, 0xFAF553F4u, 0x998E3698u, 0x60F7E361u, 0x3270EC66u, 0x0463CDD4u, 0x328EC478u, 0x52A6BE81u, 0x47C109FCu, 0x9626E687u, 0x5232DBC3u, 0xDD6276B6u, 0xC5CCD734u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x49251CF6u, 0xAB7F1ED7u, 0xE661C245u, 0xE9A2EA04u, 0xA3D63971u, 0xE40B363Du, 0xCF20A8D3u, 0xC3D053C0u, 0xDF44FC0Fu, 0xAB46B528u, 0x9616E6AEu, 0x5F78E8DBu, 0x56C6FCFEu, 0xA2DE4B9Eu, 0x8DF7C22Cu, 0x71E96062u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x28DA8F44u, 0x2B6AF86Eu, 0x65E6497Du, 0xDD6B850Fu, 0x0A2896E1u, 0xCEF04AEEu, 0xB24EBC4Au, 0x6D717999u, 0x38A3C1D3u, 0xF9B640E3u, 0x48E32B3Bu, 0x2AB38C01u, 0xDC11B7C3u, 0x6D2067F6u, 0x779BD78Au, 0x7955AD66u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x09EC09F1u, 0x09C95CB9u, 0x4D9933ACu, 0x3DE079A9u, 0x5EEF8D74u, 0xDD4056DFu, 0xEF629072u, 0xCF695C39u, 0xAFBAA3CFu, 0xE587147Bu, 0x3EFC3A3Cu, 0x7F1E3EA8u, 0xA9E51351u, 0x2F671619u, 0xFFE18706u, 0xF8B49BF6u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xC85B6C1Bu, 0x1B798FC5u, 0x4138EEB5u, 0xF80DBCCAu, 0xDBB9175Du, 0xF0E33E4Bu, 0x71AB5FE1u, 0x3EC53DA9u, 0x59482EBEu, 0x0B3F88C4u, 0x5947DEE0u, 0x592FCBCCu, 0x28AB4428u, 0xEF2FFF89u, 0x25DB12D6u, 0xE0CF4B66u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xBFC51BE3u, 0x96F660BFu, 0xECCA1E46u, 0x29ECF496u, 0x17AD223Du, 0xA0813BB8u, 0x265D1519u, 0xA5CEC7A0u, 0x301334E1u, 0x24000D59u, 0xBCCCF355u, 0xAA9E7728u, 0xECB78230u, 0xB603E56Bu, 0xFF5A339Fu, 0x8DA60B8Cu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x043A3A5Cu, 0x52AE7AADu, 0x028EA62Fu, 0x40200607u, 0x074FB659u, 0x45164D4Cu, 0x2987CBB9u, 0x9A933408u, 0x82BC1583u, 0xF4418C37u, 0xCF733DC2u, 0x51CC56FEu, 0xB1539825u, 0xC2650D28u, 0x61BD0FDEu, 0x3A41F78Eu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xFFCFAA03u, 0xC32C68DFu, 0x29B450BBu, 0xC0F469BAu, 0x77021EBCu, 0xB77C86A6u, 0xBC2B0EFAu, 0x49A998D3u, 0x5E8BAD88u, 0x441AB9D5u, 0x2EAD0F51u, 0x6EBE396Au, 0x21F89E1Du, 0x21835F16u, 0x3E48B8BFu, 0x3E7903FCu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x112BD419u, 0x687126D6u, 0x64F180A9u, 0x679763D0u, 0x546133C4u, 0x8492D200u, 0xCBBD85F4u, 0x8BD0BBDEu, 0x0BCC7C74u, 0xB4EFB33Au, 0x7B97D3CEu, 0x80A5339Bu, 0x863C401Cu, 0x3A866C6Bu, 0x2E210FA2u, 0x2571B7E2u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xC8736782u, 0x78B2A3DBu, 0x59039961u, 0x32848480u, 0x5F818E66u, 0x8915C90Cu, 0x0E4DF7DAu, 0x60404A08u, 0xBD3B020Au, 0xD1D38648u, 0x8CF0E07Fu, 0x2647ACA5u, 0xF4EFE3C1u, 0xBF3D0462u, 0x9D8EA58Cu, 0xA27324A4u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x3A7E9DC1u, 0x3881C34Eu, 0x7DA333C3u, 0x889BFA05u, 0x375ACF33u, 0x6BD9BED2u, 0xC9A701C0u, 0xDA54C8A9u, 0x7B187A5Cu, 0x8F2678FBu, 0xF13E8E66u, 0xA2AF5881u, 0xB8B097E3u, 0xB7C44E76u, 0x22D69971u, 0x688C3A95u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xF63BEEAAu, 0xB3F42B1Du, 0x603A0413u, 0x385F8D30u, 0x9DC9C959u, 0xFFB85563u, 0x6D2FC5F9u, 0x34C5B0E8u, 0x148FE9D0u, 0x50D56394u, 0x002CCBDFu, 0xFFF4B57Au, 0xE2AABDEAu, 0xBE39B198u, 0xB95524EEu, 0x067DCCF7u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xE07A4193u, 0x4302DDE4u, 0x4AE214DEu, 0x282E0F49u, 0x41A102C2u, 0xA570529Cu, 0xDD182380u, 0x13C305F6u, 0x10B0BB14u, 0x23FB78B0u, 0x892D57CDu, 0x5F899B98u, 0xB2B28131u, 0xD472E2ECu, 0x150DD57Fu, 0x7A7D831Fu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x54F744BDu, 0x463D492Bu, 0x933BF91Bu, 0x6101E793u, 0x54AF826Eu, 0xE06A9751u, 0xF9CB2848u, 0x1073206Cu, 0xD35E8835u, 0x7260AFB7u, 0x00B2A674u, 0xC229D726u, 0x617D8BE0u, 0x72221ADAu, 0x4D903FA4u, 0x465F7334u};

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
      __asm__ volatile(".word 0x745b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x756a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x75db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc3, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x74db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x75db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x745b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x74db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x754b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x745b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x747a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x7453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x765b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
