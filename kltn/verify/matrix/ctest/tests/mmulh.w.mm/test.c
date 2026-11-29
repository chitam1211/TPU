/* =============================================================================
 * Test C lenh : mmulh.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mmulh.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = high32(ms2[i][j] * ms1[i][j]) (co dau 64-bit)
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x1928E903u, 0x71FAB77Eu, 0x7B79C2C9u, 0xE151783Du, 0xD9F15005u, 0x63713FC1u, 0xADDC10EBu, 0xCF56A906u, 0xBDBBED4Cu, 0xD769E3AAu, 0x24985028u, 0x488337E0u, 0x1F9BA367u, 0xC14477D4u, 0x3AADA2ADu, 0xDA08DB42u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x33B7BD36u, 0xD9994DC6u, 0xEF325950u, 0xCEDCD164u, 0x34C017B8u, 0x4095BEBAu, 0xCA2CFA05u, 0x2F314771u, 0x9452DDF0u, 0xE7D09DD6u, 0x0F83A42Eu, 0x00F98F6Fu, 0xC0E95776u, 0x842A8F00u, 0x1DBAD2E1u, 0xC34A59A9u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xC7AC9D58u, 0x35BB78F4u, 0xD283D48Du, 0x335248CCu, 0xD9A7B7BAu, 0xCFE82B3Bu, 0x99AC6CC4u, 0x2945DFCDu, 0xADB59B93u, 0x11068DFBu, 0x9C5805CBu, 0x72457F0Fu, 0x5ABDE64Du, 0xEBED25A1u, 0xF6CA66EDu, 0xAA26D5FEu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x4E6157F5u, 0x63D6B77Fu, 0xD864FB2Au, 0x6B383DECu, 0xACE82AA0u, 0x79818174u, 0xD3967A6Du, 0xCA8C6F46u, 0xCF0A1F78u, 0xD7BF0C02u, 0x807A7837u, 0x1CAA635Eu, 0x8A1C3537u, 0xD9F923D9u, 0xF2B027BAu, 0x396FD788u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x03E77ED8u, 0xB425FC31u, 0x9ED085C1u, 0x9CD3B19Bu, 0xA798E572u, 0x59859CFAu, 0x8CCE86ACu, 0x53E10465u, 0xE3957888u, 0x22D0C734u, 0x7C28732Du, 0xB9BE46AAu, 0x763E247Fu, 0x4B20B58Bu, 0xB2C5F111u, 0x8AFB5602u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x6C180872u, 0x8E250CF4u, 0xA9F11D64u, 0x11512AA7u, 0x5A70DC0Bu, 0xB0092B95u, 0x6D492ACCu, 0xE6C14DD9u, 0x922DC79Eu, 0x5991C2C0u, 0xAA181D6Eu, 0x08BA34CBu, 0x9EC9215Fu, 0xC030A4B0u, 0x2423E8FDu, 0xFD242F39u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x74A91FB7u, 0x30A20E81u, 0x70977BE1u, 0x0E54B5FDu, 0x36792325u, 0x4E600FC8u, 0x31AD8F20u, 0xB362F7E7u, 0xA37F708Cu, 0xCDC64691u, 0xED72F833u, 0x66F291FFu, 0x8D69B36Eu, 0xEA215B40u, 0x4271E49Au, 0xC41FACF4u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x4C183290u, 0xA1C59E9Au, 0xAC9E59C8u, 0x1B75CA6Du, 0x7DF684B9u, 0xAFA863C2u, 0xC946421Au, 0xB4D931DBu, 0xC4E3E915u, 0x70F18957u, 0xF6AE5ED1u, 0x6AA2B6B5u, 0xBF72CB3Cu, 0x09211278u, 0xE5A20CDCu, 0x7049B640u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x087403EBu, 0x4DCA5D45u, 0xD078F117u, 0x74B9AA29u, 0xB3B2D233u, 0x2DC8B5C9u, 0x3974ED09u, 0x43067182u, 0xAF6D6E52u, 0xC9C61EFFu, 0x614C1839u, 0x56950D49u, 0xCA8775C4u, 0xE6420187u, 0x7DDA3FC4u, 0xEE26AC7Bu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xC2411DEBu, 0x02C3C052u, 0x232FC850u, 0xD18FFF12u, 0xAE92B6FAu, 0x714FBBEDu, 0x175FE231u, 0x7AF2BDADu, 0x573782D8u, 0xB752E6E6u, 0x4AF3C095u, 0x1141D46Du, 0x51C5AE9Eu, 0x8FB0226Eu, 0x1B5DF915u, 0x94994D4Cu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x6921CF49u, 0x896B1CA3u, 0xAAD728B7u, 0x167A3567u, 0x1B4733FBu, 0xC3019502u, 0x566B35D9u, 0x14C75B76u, 0xC05D1622u, 0x838800A3u, 0x7C2056B8u, 0xD61A3048u, 0x9ED5269Au, 0xBD2E412Au, 0xFC7F7352u, 0x05D8C2D9u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x9CC31E79u, 0x4DB06252u, 0xB6C45F47u, 0x2F308A10u, 0x3CC1A578u, 0x9A866033u, 0x8E5C1905u, 0xAFD52B5Fu, 0x0867513Du, 0xA5AC41F6u, 0x871C70F8u, 0x6BB4E9EFu, 0xA07C188Fu, 0x25C1C5F5u, 0x6DA905BDu, 0x457B43E2u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x8652D6EFu, 0x52D3D591u, 0x5788647Fu, 0x0700AE5Cu, 0xFC2EAEFCu, 0x9C133C1Fu, 0x0FE14D1Du, 0xF258001Du, 0x37FA4000u, 0x25A6125Bu, 0xE6FA09E0u, 0x32FD015Bu, 0x3188211Eu, 0x6311848Cu, 0x5353D806u, 0x63FC1DEFu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xCF5AA98Eu, 0x81037EB3u, 0xB6E233EAu, 0x3495CCD0u, 0x5A2E0B0Au, 0xEC8F6316u, 0x093C0BFAu, 0x8DB4B1D5u, 0x2DF425C9u, 0xFCE2A3D8u, 0x06703E44u, 0x5362B2F6u, 0x73986642u, 0xB964E50Bu, 0xB4848714u, 0xA71358F6u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xC88734F0u, 0xF68E6D10u, 0xD94378F9u, 0x42E87564u, 0x93D88B84u, 0x2E25D6F1u, 0xD17B1BF2u, 0xF307F6BCu, 0x996066D3u, 0x78AD32BEu, 0x211261E3u, 0x60B97CF9u, 0x24697655u, 0x8B06C349u, 0x185D22FEu, 0xCCBEE4E2u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x13F72C04u, 0x04903E2Du, 0x1E80A7D0u, 0xF82A15E3u, 0x6E1E327Du, 0xEB708F08u, 0x93A14986u, 0x24E07FF0u, 0xC615F892u, 0xFC8440B2u, 0x134C8E84u, 0x7E77B00Cu, 0xFE8B1767u, 0x6C768C30u, 0x08EB7DC9u, 0xD94BD8C2u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x2F88C4ECu, 0xD67FD832u, 0x33705B12u, 0x9CCB5DEAu, 0x7C7F51D6u, 0x7137B781u, 0x42CE40DEu, 0xC2757289u, 0xC98371B8u, 0xD48BF69Eu, 0x2679ECD7u, 0xC3484A78u, 0x7F221A11u, 0x3BBB7860u, 0x5F50979Eu, 0x4A3CD0D9u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x95823677u, 0xD73FCC70u, 0x79061DB7u, 0x53D9570Du, 0xBAC5566Au, 0xD9C2F0EBu, 0x1425833Bu, 0xB0D1AF22u, 0x9A6404B5u, 0x8ED8F46Fu, 0x595B8EEEu, 0xC8099174u, 0xB92174FEu, 0x66152A78u, 0xFB24B853u, 0x0EFE4F95u};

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
      __asm__ volatile(".word 0x37db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x37ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc3, acc2, acc0 */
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
      __asm__ volatile(".word 0x37db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x37db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x37db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc1, acc1, acc2 */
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
      __asm__ volatile(".word 0x37eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc2, acc2, acc2 */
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
      __asm__ volatile(".word 0x37cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc1, acc0, acc3 */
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
      __asm__ volatile(".word 0x37db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x37fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm acc1, acc3, acc0 */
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
      __asm__ volatile(".word 0x37d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmulh.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
