/* =============================================================================
 * Test C lenh : mumin.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mumin.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = min_unsigned(ms2[i][j], ms1[i][j])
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x40DDF855u, 0x18E5E47Bu, 0xF966513Fu, 0x53AA8E1Eu, 0x25DCA85Fu, 0x113E665Eu, 0x6B89DCA7u, 0xCED5B3F0u, 0xD51882D3u, 0xBC23D39Fu, 0xD0952120u, 0xCA861B85u, 0xE77B9091u, 0x6A4CD911u, 0x17280862u, 0xF583A6C2u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x48E93C73u, 0x6965C96Fu, 0xAE03839Eu, 0x4CBC6A38u, 0xDB52C372u, 0xDE4963C2u, 0x8C11EBF7u, 0x450619AFu, 0x44FF0909u, 0xC998F2F3u, 0x4D6AA949u, 0x4B26194Fu, 0xEBE45DBAu, 0x9C90527Bu, 0x5B76583Cu, 0xE280B659u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x4B57AD8Fu, 0x83EC79A9u, 0x8C9CF215u, 0xF5958F64u, 0x7F59E701u, 0xD8852CBEu, 0xE548EA9Du, 0xEEF76ACAu, 0xB41B40C5u, 0x0B748026u, 0x86B59B1Au, 0x2917B8E5u, 0x199D28BFu, 0xCC93E5E6u, 0xDB5417D4u, 0x16EE59DFu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x5A6EDBB1u, 0x0231BC46u, 0xAB7CAE66u, 0x546A4B7Fu, 0xD7CF4008u, 0x6FC19984u, 0xF8C69360u, 0x8EA8FE51u, 0x9BC58BA9u, 0xF941A482u, 0x5BBCE4D0u, 0xFD0DBC66u, 0xFBD31D2Eu, 0xF5ABD2D4u, 0x18773273u, 0xBA082B91u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x42EB0383u, 0x4AEC8A86u, 0x0A55F607u, 0x72C3D056u, 0x3991CFCBu, 0xC414C93Bu, 0xF60511DDu, 0x0C4A06FBu, 0x992330DCu, 0xDFF0B9E0u, 0x8BB8CBBAu, 0xE72AEC60u, 0xBD627592u, 0x913AF424u, 0x0BA4E159u, 0xDBC7FAE2u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xCA31B29Eu, 0xADFDCD10u, 0xEBB44E50u, 0xB5BD1C15u, 0x4F04FF90u, 0x9666F367u, 0xFDE3FA45u, 0xB087F803u, 0xDD4DF90Eu, 0xF87E0A23u, 0x704B6C80u, 0x4D89474Bu, 0x09569E31u, 0x5A0151FAu, 0x2EF69598u, 0x0393AE74u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7CFDC313u, 0xD0FFCB52u, 0x07C5C40Bu, 0x60CD7882u, 0x547238AEu, 0x3FF7265Eu, 0xADF50B63u, 0x6F4F391Cu, 0x75588E93u, 0x803B6F40u, 0x502C7B07u, 0x4B030529u, 0xB9F2DFC8u, 0xE5FD5588u, 0x4828BF03u, 0xEC23EDF9u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x0AC282EBu, 0xB8E53DA9u, 0xF72D32A9u, 0x6BC7BD70u, 0x60AC9EC8u, 0x9B706606u, 0xA72F71A8u, 0xB4ED18DAu, 0x67F98F18u, 0x87972C67u, 0x5D94305Du, 0xB6C970F8u, 0xADA3BD1Fu, 0xE2CC2539u, 0xE152C0BDu, 0x9881B089u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xCBFB6C7Du, 0x97F65AA7u, 0x28F204BAu, 0x62D58E3Fu, 0x4B668131u, 0xDE07A542u, 0xA25926B4u, 0xC3B9F97Eu, 0xC56ED1F1u, 0xDDCA63D4u, 0x74FE2BF0u, 0x3A5A5006u, 0x94DEFB33u, 0x4D832A39u, 0x98784060u, 0xD5527480u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x6550D240u, 0x73717072u, 0xBD0CE09Bu, 0x7F38C1A3u, 0x778B3E77u, 0x5D820647u, 0xBB102035u, 0xEDEC03F2u, 0xB9F3757Bu, 0xA3859C66u, 0x53DE2DBBu, 0xBB0773D0u, 0x3C4B9698u, 0xE3D21005u, 0x29F5C874u, 0x041A91B1u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xCF33206Bu, 0xF3D0FA1Au, 0x3ACEC9C2u, 0x336823F3u, 0x68215208u, 0x75B46574u, 0x3BECC506u, 0xA5D64105u, 0x50A66B8Au, 0x855AB3B6u, 0x643EABD2u, 0x70865A24u, 0xA0DEDCB2u, 0x2F7E4CB9u, 0x5E92B764u, 0x18475C28u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xDB1521ABu, 0x630A48B1u, 0xCF009F7Cu, 0xCC3BF321u, 0xC398D22Cu, 0xF5EA1CF8u, 0x71CCDB55u, 0xA1F335C2u, 0x4CD8FD3Au, 0x4058E8A6u, 0x848198E9u, 0x1B94B18Bu, 0xEBA99D80u, 0x87422C12u, 0xAA591728u, 0x493F0E50u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x2D1A68BFu, 0x8237CCD8u, 0x35F5D775u, 0x77A26329u, 0x5C211DE8u, 0xB4D84BE7u, 0xAF0C453Du, 0x6B54473Fu, 0x26567850u, 0x56065F66u, 0x9BF8DCE9u, 0x8BF0CE58u, 0x91F4A050u, 0x7FCFD5CBu, 0x37EDEC96u, 0xE122C349u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x62C63319u, 0x9F6008B8u, 0xE9ACFB81u, 0x65163E41u, 0xC5D420BEu, 0x2B564213u, 0xDC18E3B4u, 0x8A5F75C1u, 0x8E371B20u, 0x980FC216u, 0x3449015Au, 0xBCDA1DF1u, 0x02910D2Fu, 0x7B97DDA0u, 0xF4F8750Eu, 0xCA379E8Cu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x265001DFu, 0xF0E72C66u, 0x780C3D5Eu, 0xCA083A66u, 0xBDA9F841u, 0xCB541DB9u, 0x30C53CDBu, 0xC892B0C0u, 0xE7FAB88Fu, 0x6703B635u, 0x822196DEu, 0x248A0388u, 0x1E77993Au, 0x4C271929u, 0xF66A3B09u, 0x3BFD5AF8u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x30F7FADFu, 0x35AE454Du, 0x1E9F4B1Cu, 0x1B6F160Du, 0xBA106BBAu, 0x42019D3Bu, 0xAF87E66Du, 0xAE1C970Eu, 0x4662F44Eu, 0x0553A822u, 0xE7CB3656u, 0x1715D6E6u, 0xB8B4B67Eu, 0x5F85D014u, 0x8E26E32Fu, 0x7B569C5Du};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xE69E31E4u, 0xC32FFDE4u, 0x4A2A59F4u, 0xCD29E48Du, 0x8DD1DDA5u, 0x492E128Fu, 0xE9083721u, 0x38F7A682u, 0x0C8F388Bu, 0xC93AE602u, 0x6383BE9Cu, 0xB2C400A3u, 0x2E6A91F2u, 0xBEBEB606u, 0x8A3FD607u, 0x64AB77DDu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xAB032193u, 0x586CD7C4u, 0xE570AAA3u, 0x58F50FCAu, 0xE6F693CDu, 0x40FF8C56u, 0xCEBFB41Fu, 0x3AB33A77u, 0x58AE72F2u, 0x11C19F75u, 0x707E0E8Fu, 0x81BE5143u, 0x14C2213Du, 0xC74D8296u, 0x8EB11951u, 0xA7B54A4Eu};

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
      __asm__ volatile(".word 0x77db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x77ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc3, acc2, acc0 */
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
      __asm__ volatile(".word 0x77db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x77db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x77db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc1, acc1, acc2 */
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
      __asm__ volatile(".word 0x77eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc2, acc2, acc2 */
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
      __asm__ volatile(".word 0x77cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc1, acc0, acc3 */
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
      __asm__ volatile(".word 0x77db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x77fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm acc1, acc3, acc0 */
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
      __asm__ volatile(".word 0x77d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumin.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
