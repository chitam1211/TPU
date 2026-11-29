/* =============================================================================
 * Test C lenh : mmin.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mmin.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = min_signed(ms2[i][j], ms1[i][j])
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x1DA25AE9u, 0x7A09A40Au, 0xB158F956u, 0x7A618BAAu, 0x4A097FE4u, 0x97C0B9CCu, 0x863394B8u, 0xFC9B50BAu, 0x50740202u, 0xA2245C70u, 0x714FBC0Bu, 0xC2794DCBu, 0xAB9B0F8Eu, 0xCEDB4DACu, 0x49BD3DB6u, 0x83A77DBEu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xE8E39462u, 0x8A5C0947u, 0x7E58295Cu, 0x238A6FC6u, 0x8C3AB645u, 0x7250FE2Cu, 0x57C21EB1u, 0xB2A7CF51u, 0x63ADE575u, 0x01ECC3AFu, 0x436201DCu, 0x56844F79u, 0x036B5D63u, 0x1233FA39u, 0xA2A0C428u, 0x34959982u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xD54B340Eu, 0x0174A3D8u, 0x76BFF776u, 0xCD79A985u, 0xB4DACA19u, 0x2CB69B51u, 0x87490592u, 0x27C1C2F9u, 0x70591B0Eu, 0xD4AFDD5Du, 0xC37D9994u, 0x1BF85484u, 0xA15E41E5u, 0xE0790DC8u, 0xACD80A53u, 0xE0CC0769u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x817D6D14u, 0x89E8E4DAu, 0x1D265269u, 0x357C6B2Bu, 0xEC5BB1DFu, 0x1F73C884u, 0xC7438618u, 0xEB68AD9Fu, 0x18776958u, 0x71484E8Fu, 0x5A1D2071u, 0xDC8C96D8u, 0x040DD6AEu, 0x6DB3A4E7u, 0x06B79AA0u, 0x764E5B1Du};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x186E48FAu, 0x855E901Du, 0x9605A8CEu, 0xF5CD9224u, 0xD6523E6Du, 0xBF0C9E3Fu, 0xF06237F0u, 0xA5788DD1u, 0xFC38869Du, 0xF697EE78u, 0xF820978Du, 0x69130EB7u, 0xD5644E0Bu, 0x56A11904u, 0x53E7EEFAu, 0x31B285DDu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xDB2DDCDCu, 0x5673815Cu, 0x1FF21D3Fu, 0x028485E6u, 0x0109F973u, 0x3DF26673u, 0x226F7970u, 0xF481D7F4u, 0xD0A2BA17u, 0xC5B91F72u, 0x5611B0F0u, 0x25F1EA1Fu, 0x4F8CFF44u, 0xC9522433u, 0xA1B141ACu, 0xCB3E2F20u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xEFC71693u, 0x8D9C1FFBu, 0xB36B1D2Fu, 0xA406B9C6u, 0xCCC15F4Eu, 0xF08A169Au, 0x204CFA17u, 0x2756B1B0u, 0x730FAFD6u, 0xC37F7BE8u, 0x11FDE34Cu, 0x64EE3CB0u, 0x76A36EA6u, 0x31340A4Au, 0xA8A2B663u, 0xE9E745ECu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xFF5F93BAu, 0x89FA8B7Cu, 0x53C6384Fu, 0x91EEC21Fu, 0x3B0D9ADDu, 0x774CAA63u, 0x9D825B37u, 0x2D423B7Cu, 0x28903E64u, 0x15A6C2E4u, 0x46BF8910u, 0x42FCB077u, 0x133686D8u, 0xC05A2C3Du, 0x37F553DCu, 0x8530B92Bu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x6B052BCAu, 0xB61BCCE9u, 0x56D70D95u, 0xD60B1CFBu, 0x291B58DAu, 0xA09D9878u, 0x7674EFECu, 0x038C5353u, 0xE8F89129u, 0x7C1C8054u, 0xA30E9224u, 0xC48F7182u, 0x3836D8E7u, 0x317DCD16u, 0x1C96400Bu, 0x862D3BFBu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x362A004Du, 0xF82CA0EFu, 0xB9D1EF08u, 0xD2AD6065u, 0x407F9EFDu, 0x30FC30D3u, 0x35E87B9Du, 0x1EAC3B0Cu, 0xA072038Fu, 0x1F377960u, 0x1E503948u, 0xA8574762u, 0x9CCBABF8u, 0x756869A7u, 0xF9C02B00u, 0xB9779717u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xFF730613u, 0x2E618AFFu, 0x3A03DB59u, 0x949F30E1u, 0xC76F31ACu, 0x250000A9u, 0x268C5255u, 0xBB43D4F6u, 0x10979ADFu, 0x68EEA610u, 0xD54E7A7Du, 0x5E35D492u, 0x7144AB03u, 0x42338A6Au, 0x73BC0875u, 0x99EC105Du};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xCF73204Cu, 0x8F67C01Du, 0xB82FE2C3u, 0xCF0E8AE7u, 0x39B4DB29u, 0xAA765F59u, 0xDBE7EBDEu, 0x359E92BFu, 0xC1A52078u, 0x48ADAA4Bu, 0x561E030Cu, 0x27009015u, 0x953FF4DDu, 0x2EF40473u, 0xCD74D421u, 0x00DFDEDFu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xDB185F91u, 0x986EC4DCu, 0x97600AA6u, 0x42C04996u, 0x0CD21CE5u, 0x92A82249u, 0x4984F66Du, 0x578F37A6u, 0xFA3C15E9u, 0x37B183CEu, 0x176D2090u, 0xB07625DFu, 0xD3C55726u, 0x6C64BF72u, 0xF994C94Bu, 0x7C6D58C1u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x14C5A08Du, 0x254F525Du, 0xB4481431u, 0xB688BF96u, 0xBBF238D1u, 0x4F04B2B7u, 0x532A6888u, 0x83964A57u, 0xD84CD0BDu, 0x7690DA40u, 0x3BEC6D9Cu, 0x04F0A741u, 0xBA0367F9u, 0x319E23D5u, 0x23910B50u, 0xB5CAA6F3u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xEDCEE6CFu, 0x72E35615u, 0x3B88757Bu, 0x0BB63D5Du, 0x39E758E9u, 0xF3315613u, 0xFEC72A01u, 0xD14897B7u, 0x4D898DD0u, 0x9A71FA87u, 0xB6C3D20Au, 0x0513900Au, 0x147B1F29u, 0x39B5B416u, 0x06F643E3u, 0x3C2A87C7u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x9BEB6B84u, 0x4F2C8612u, 0x011F7A54u, 0x387D8016u, 0x7B47E12Du, 0xBA771F24u, 0x5A24E752u, 0x0E4D05D5u, 0xA8C75D57u, 0xEC4FD9EFu, 0xF88E59A9u, 0x098458CBu, 0xFC39E12Du, 0x6E9C46A8u, 0xA3C96980u, 0x4E4EFF5Fu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xA8E50FEEu, 0xB1716DD8u, 0x994B7D64u, 0x091135FEu, 0x5E9D354Fu, 0xDF2CB0C6u, 0xF216B107u, 0xB3FD6558u, 0x42FD03F0u, 0x158945BBu, 0x90B9A422u, 0x42107227u, 0xB0112CBBu, 0x38BFE34Eu, 0x12DBE493u, 0xA5E24E31u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xF3697AA1u, 0xC918B858u, 0x6CCAC995u, 0x4BD8D171u, 0xBA274A4Bu, 0x43A984AEu, 0x715050C6u, 0x7969209Bu, 0x8674FCC2u, 0xA285052Au, 0x2B341F22u, 0xA550A884u, 0x3BA63A4Du, 0x2881CF06u, 0x6161293Du, 0xDAA660A5u};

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
      __asm__ volatile(".word 0x67db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x67ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc3, acc2, acc0 */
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
      __asm__ volatile(".word 0x67db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x67db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x67db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc1, acc1, acc2 */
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
      __asm__ volatile(".word 0x67eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc2, acc2, acc2 */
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
      __asm__ volatile(".word 0x67cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc1, acc0, acc3 */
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
      __asm__ volatile(".word 0x67db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x67fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm acc1, acc3, acc0 */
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
      __asm__ volatile(".word 0x67d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmin.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
