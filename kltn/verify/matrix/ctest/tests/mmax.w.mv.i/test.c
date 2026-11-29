/* =============================================================================
 * Test C lenh : mmax.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mmax.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = max_signed(ms2[i][j], ms1[imm3][j])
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x7A8EBC7Du, 0xE16A314Du, 0xB1EC2D5Bu, 0x07D91F62u, 0x880C738Eu, 0x2DE97137u, 0x0AF575BBu, 0x9655189Au, 0x0F65E11Bu, 0xC381BB66u, 0x4C8DD9FAu, 0x6B46D916u, 0xEA2704BFu, 0x118A9A06u, 0xA1A3AF26u, 0xF6E176C2u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xACE16B95u, 0x47A463F8u, 0x976BD615u, 0xCBB3534Eu, 0x5BB313DFu, 0xC9C62AF6u, 0xEC7970FCu, 0x42F2A57Du, 0x08222A94u, 0xCB69B354u, 0x0BAA0AAFu, 0xDEB42687u, 0x81B73CE8u, 0x93D14108u, 0xC3A17C8Cu, 0x0B6D5B0Eu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x33DF00E1u, 0x7FA2CA96u, 0x0584AA8Cu, 0x5D15A71Bu, 0x958821B2u, 0x89B5A35Du, 0x10A30F0Eu, 0xAD4E1239u, 0x56F3B530u, 0x5734BCB4u, 0xF2D41D27u, 0x25C2B6F7u, 0x58F2943Eu, 0xBC5323F0u, 0x60641BC5u, 0x62FF3741u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xD5AB71A1u, 0x9EAC1774u, 0x5B35110Fu, 0x9DB91E5Du, 0xE73706BEu, 0x7A5D0B36u, 0x41C04AC0u, 0xAD47FF2Bu, 0xAE511B09u, 0xDFF3324Du, 0x328FC3F4u, 0x83BF065Bu, 0x99D3A8B5u, 0x5E5566FAu, 0xC5F5F343u, 0x393DE07Bu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x77F87AAAu, 0x4664F703u, 0x8D8F7A28u, 0x9FEF3A2Cu, 0x996B149Cu, 0x38890684u, 0x29737069u, 0x9DA44205u, 0xE201E3B6u, 0x8A34F258u, 0x1B52E97Eu, 0xDFEE7355u, 0x65336370u, 0x6CD75537u, 0x6A95F6F0u, 0xE22EBA72u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xD1BB8DBAu, 0xF28BFEBFu, 0xDD2A376Au, 0x98E12534u, 0x5D24AB54u, 0x07456250u, 0xEC5AF03Eu, 0x08D46310u, 0x5F168136u, 0x27D5EC2Eu, 0xA5746F2Fu, 0xD5166488u, 0x59AA8FE9u, 0x63A5CBF1u, 0x127004D2u, 0xC6BFEB1Du};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xE4377F9Au, 0x011333E8u, 0x63492270u, 0xE5866F1Cu, 0xD41DFECBu, 0xB701B10Fu, 0x53E3C57Fu, 0x1707A2E4u, 0x16870CB8u, 0xD046B117u, 0xA3485295u, 0x7832268Eu, 0xDA285B0Cu, 0x07F07B1Du, 0x46D776B9u, 0xD55C9E87u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xF8BF9AABu, 0x742E9F1Fu, 0x8334E45Eu, 0xBC846598u, 0xABB3F11Au, 0x71C038DEu, 0x1BAFCB44u, 0xAFE33E24u, 0x8E732FB8u, 0x36D6A971u, 0xCF83F3CEu, 0x527271B0u, 0x4993F421u, 0x6842AE42u, 0x0BE8B84Fu, 0x9E4DF72Bu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x631AF862u, 0x022D66CDu, 0xE54CF5DFu, 0x7A51BE96u, 0x691CFB21u, 0x2392AC0Fu, 0x23C57272u, 0x4DC8D6CEu, 0xF82B8A2Au, 0xA7893A69u, 0x4DDD0721u, 0x3891A756u, 0x8C4EC0B0u, 0x73D93955u, 0x2B2D7E89u, 0x2525022Cu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x96BAD131u, 0xD7DDD13Fu, 0xE56B5CD5u, 0x45C2B48Cu, 0x51EB33E5u, 0xB423ECABu, 0x323A713Fu, 0xCF5BC942u, 0x9C42BFADu, 0xE43FC14Du, 0x62B4FEFDu, 0x6E976119u, 0x8116F2E9u, 0x21AC1F54u, 0xA3BDA77Du, 0x0FA86E1Bu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x108DB2B5u, 0x74155C29u, 0x862568F7u, 0x4E4C352Bu, 0xFD958D0Eu, 0x638A6EF8u, 0xEA8A00A0u, 0xD39B7092u, 0x9E7DAB3Bu, 0x78AA05C7u, 0x3789640Au, 0xA031727Fu, 0xF62A70B6u, 0x835446EEu, 0x992524F1u, 0xE081E4BEu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x11C13EAAu, 0xFB474120u, 0x8F8F7904u, 0xA30FA654u, 0x87CB19C7u, 0x241339C8u, 0x76AF64E7u, 0x23BDBA79u, 0x43C5F220u, 0x272E0FE8u, 0x71FE6092u, 0x27277E70u, 0x6297588Eu, 0xD54BBBEEu, 0xED9DC3FFu, 0xD4CD1FC6u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x8E786294u, 0x3DBD75C3u, 0x7856057Bu, 0xF0D5F5E6u, 0xA9564683u, 0xCB83730Eu, 0x1748F065u, 0xFFB65ABEu, 0x5ECDE53Fu, 0x9E3C044Au, 0x047CAB1Du, 0x61EAD67Cu, 0xEB4A003Bu, 0x6DB52348u, 0xED211E9Cu, 0x86921BB3u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x68ACA239u, 0x717D6AD4u, 0x6726BBC9u, 0xF993B4F5u, 0xD2F5F1F6u, 0x866ACB00u, 0x04DA5240u, 0x9850A9C7u, 0x078C0151u, 0xDCF7E231u, 0x7E6BB359u, 0x27832E43u, 0x80AFA751u, 0xE74E521Du, 0xE2DA9BF2u, 0xDD50B52Cu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xFC4E53DDu, 0xFFF908A4u, 0x12E2C3E9u, 0x428E40E8u, 0x9A31DB40u, 0x96B210B4u, 0x9EA90F7Cu, 0x3BCFE8A6u, 0x59748438u, 0x90E65555u, 0x7D6BDB94u, 0x3B5F6B8Cu, 0xC6DF0F88u, 0xD14105FCu, 0xA29D8BE6u, 0x420587FEu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x78FE71CCu, 0x2E14810Fu, 0xDDE96AADu, 0x984C889Du, 0x316D6E48u, 0x53C66CBAu, 0x93D3B196u, 0xA1823FEDu, 0x34347430u, 0x19F91CBEu, 0x5E11B424u, 0xBB248A72u, 0x6D2105F9u, 0xDE28EEAAu, 0x5CFF4523u, 0xD6A2EBEAu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xB7DB5A24u, 0xBF21D840u, 0x8F620FB6u, 0xF9DEF766u, 0x9B8FB68Bu, 0xC29EFFFDu, 0xF7363A05u, 0x7E0B1E55u, 0x9736940Cu, 0x2A2F4801u, 0x73B0131Du, 0xDC75C694u, 0xB38D348Eu, 0x8DA8A173u, 0xA553C5F7u, 0x121B5720u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x1EC32571u, 0x992DC936u, 0xC08A73D4u, 0xCB061BFCu, 0xD0A1C32Du, 0xFC818F10u, 0x534A1BF2u, 0x3BBB5B0Du, 0xAB3288FDu, 0x79992654u, 0xCCD212EDu, 0x7B48A1A8u, 0x033A3B4Eu, 0x8F6B3251u, 0x0285B613u, 0x544423DAu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xB8932919u, 0x455F974Au, 0x24C36EB6u, 0x91A738F8u, 0xE6870378u, 0xBEDC8BF7u, 0x90C94F88u, 0x2EF5537Du, 0xA36376A0u, 0xF1F813D1u, 0x446DB11Fu, 0xBED15849u, 0xC7745201u, 0x8B10E149u, 0x6DD415A3u, 0x059137DAu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x5D539828u, 0x9522A47Au, 0xD786F04Bu, 0xBFB9C4E4u, 0x65995BF7u, 0xD4DC8A51u, 0x35068412u, 0x35E8EF80u, 0x7B58EDC4u, 0x51DCE9C8u, 0xA18971AFu, 0x90217885u, 0xDF9EDB42u, 0x5AA7A8E4u, 0x84695B7Eu, 0x1237BA0Au};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xA258F6F1u, 0xE3B31346u, 0x80986C9Bu, 0xDF76F541u, 0x1CECC37Au, 0x24FAB7A7u, 0xB5148354u, 0x0E94B2BDu, 0xCFA54333u, 0x18DD8F05u, 0x19E59761u, 0x367FA01Bu, 0xBECEA97Eu, 0x93108AD9u, 0xB890A4D0u, 0x94D190DFu};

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
      __asm__ volatile(".word 0x445b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x456a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x45db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc3, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x44db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x45db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x445b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x44db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x454b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x445b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x447a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x4453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x465b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
