/* =============================================================================
 * Test C lenh : msae32
 * Nhom lenh   : Load/Store tile (store, ma tran A, e32)
 * Cu phap     : msae32 ms3, (rs1), rs2
 * Ngu nghia   : mem[base + r*stride ...] <- reg[r][...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = M, so cot = K (e32), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: M=4, K=4, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: M=3, K=3, base=+0x340, stride=24
 *   04 [edge  ] K=1: moi hang chi 1 phan tu 32-bit
 *   05 [edge  ] M=1, K=2: tile 1 hang x 2 phan tu
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de)
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] M = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] K = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han M=9 -> illegal, khong truyen du lieu
 *   11 [edge  ] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen
 *   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : Vung nho 2 KB: moi case 1 vung trong ct_out, lap day 0xA5 truoc lenh, kiem tra ca 2 KB.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[7681] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xE33E0EEAu, 0xE54B94B9u, 0x588939B6u, 0xC54CA2ECu, 0x1C325B9Bu, 0xBF1989CDu, 0x790703C8u, 0x67883527u, 0x27179F13u, 0x6916B8C1u, 0x3ACA3855u, 0x7F682E46u, 0x4F6757C2u, 0xFFEB255Cu, 0xD6DB1E6Au, 0x35910583u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x0094A1BBu, 0x4D0B8D98u, 0x55E5D351u, 0x03A579DDu, 0x001D7BD2u, 0xF0263011u, 0x21EAA5EAu, 0x655D85F6u, 0x46126393u, 0x9DBBFEDCu, 0x14981954u, 0xA7ED7FD0u, 0x45F798E2u, 0x6EBF87B6u, 0x1FE5E72Au, 0xF22D3654u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x528F2D54u, 0xE3BCB88Eu, 0x58D53DDEu, 0x82D59EFDu, 0x4FE12224u, 0x6FE24C8Cu, 0x1578ED80u, 0x05C0FBEAu, 0x28E2B4CAu, 0xFA8601B4u, 0x91148415u, 0x8169096Bu, 0xA61E6A0Bu, 0xA202E629u, 0xC37BF546u, 0x45CE4E91u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xD2C96D04u, 0xC7263D21u, 0xCBB277AEu, 0x643B3516u, 0x527F4AFBu, 0xBA7A2EF6u, 0x0BF50771u, 0xA31B8138u, 0x1F588BFAu, 0xCC1218D0u, 0x7ABE10DBu, 0x75837045u, 0x2CF635E7u, 0x3F0F5CD9u, 0x31935D15u, 0xE9E20ABEu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xD7DCCEBCu, 0xFE2CAC40u, 0xAA075443u, 0xB8609A71u, 0xB5A746B5u, 0xF1518BD4u, 0xA54AF166u, 0x8B0E40B0u, 0x7442B71Bu, 0xE5CC1C7Du, 0x6F8482A1u, 0x4099DB5Fu, 0xAD8995F5u, 0x8135023Au, 0x780878DBu, 0xF16C74D2u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x4AA03E9Du, 0x5F32C5CEu, 0x3167BC03u, 0x54A2E81Bu, 0x34E7594Cu, 0xDC16CFD8u, 0x988086C8u, 0xCA589942u, 0xE3377F14u, 0x7579D5D4u, 0xE6D0E4A8u, 0x3D927881u, 0xC6387716u, 0x9FBFD417u, 0xB29B4063u, 0x1E9A2819u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x08B5FBB4u, 0x19E4B384u, 0x535C3E1Eu, 0x5D336065u, 0x3176FCCEu, 0xB4CF511Fu, 0x62239650u, 0xD69CDE4Fu, 0x4ECE53F6u, 0x2F02D343u, 0xE233ED32u, 0x61B58D67u, 0x04FCC6C1u, 0x19803CC7u, 0x9CB3C856u, 0x433D56E4u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x071AA163u, 0xC90CF9E8u, 0x596F1A32u, 0x63DF8891u, 0x7C1812F8u, 0x1DACEF2Cu, 0x288F4BA6u, 0x76C2705Bu, 0xDE0A8AF0u, 0x06FA024Eu, 0x37901A76u, 0x49329902u, 0xEB45F628u, 0x44A7C952u, 0x6022F5C4u, 0x811BCC01u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xE5693D79u, 0xA3F7863Cu, 0xC1E2A034u, 0xDE9CDBF4u, 0x4E8216B0u, 0x2CFD4E9Eu, 0xD6D51398u, 0xA73B5050u, 0x2E8CD14Fu, 0x393B2777u, 0x7DC23825u, 0x7268917Du, 0x7A0454BAu, 0x40E885DFu, 0x3F7D6708u, 0x9DD51459u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xD049D1F3u, 0x7A923727u, 0xBED0E815u, 0xDF0B068Eu, 0xE8B9EC83u, 0x6E90F576u, 0xFCC0890Au, 0x0A9F0B11u, 0x76EA1699u, 0x4A9661A1u, 0x7352A9C0u, 0xC896AE5Cu, 0x895D7FD2u, 0x845DA41Cu, 0x2748D370u, 0xF7F25220u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x0CBF0C8Bu, 0xF96D2262u, 0xCDB9DD53u, 0xA56439FFu, 0x689ADDE9u, 0xDFE59186u, 0x61550C48u, 0xE294291Eu, 0x87C34089u, 0x688881A7u, 0x4F53783Au, 0xE90C5F5Du, 0x212B41FEu, 0x51172895u, 0xFE124725u, 0x811B528Du};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x63FEDFC0u, 0x4E48C42Eu, 0x39C46E7Au, 0x2B07F6AAu, 0x4CA8F2C4u, 0xDA14D70Au, 0x36A95BADu, 0x739B9A97u, 0x2FE881EEu, 0xC44EF5B7u, 0xF74003B0u, 0xC04EBC70u, 0x23E62230u, 0x99EF6177u, 0x8BDC721Cu, 0x74EEA27Du};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x1F731F56u, 0xCD2FC9B3u, 0xC68D78A8u, 0xE0B6AC9Cu, 0xEADDA289u, 0x3728789Fu, 0x389C3448u, 0x71A097A5u, 0x3C062699u, 0x1CE29B34u, 0x99BC2016u, 0xAB3C7F18u, 0xB0B5911Eu, 0xA5B75232u, 0x39DB29D2u, 0xF32FE2DEu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xB11C08A5u, 0x6F12C4EBu, 0xA7378677u, 0xA8FEBAF6u, 0x67A07CBBu, 0xD53111B6u, 0x3F47DD3Cu, 0xAC1DF644u, 0x4D913B47u, 0x8AACF623u, 0x96F61C98u, 0x976439DFu, 0xBB73D52Cu, 0x3447FE71u, 0xB3DADA49u, 0x7A715461u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x8C04EBE1u, 0xE50B71BAu, 0x652823FEu, 0xD2B20A85u, 0xF664F720u, 0xE5BA0852u, 0x4D18E863u, 0x6154F403u, 0xEEAE6FB0u, 0xC90A6BF1u, 0x1A3FA793u, 0x9AC4F40Eu, 0x1EE60065u, 0x5FEA39D4u, 0x3BED831Du, 0xD842C019u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xB6FFDB3Bu, 0xF2EBC277u, 0x2816C68Fu, 0x4ADF4ECDu, 0xFF6DAEE3u, 0x3D05DCC6u, 0xF11E18E0u, 0x70E7F85Au, 0x1044672Fu, 0x575A0EE7u, 0x1169FC3Au, 0xFB0B05E2u, 0x525A83C6u, 0x8CFAFC04u, 0x82E9EBD0u, 0x142EFB61u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x7A6AA377u, 0x8458DAB5u, 0x29B0B192u, 0xF8F9638Au, 0x89812506u, 0xB6C1CE6Fu, 0x08C3A59Au, 0x229F3D40u, 0x542E7BDDu, 0xC61401ADu, 0xDB1DB791u, 0xA01D9262u, 0xAFCA7A47u, 0xD3146858u, 0xB80A961Eu, 0x6BA5C64Eu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x73BD69FFu, 0x4B97C762u, 0xA1C2D94Fu, 0xEFEF3367u, 0x1E1628BEu, 0x255E426Bu, 0x6F6E4C29u, 0x7920B8CAu, 0xF2C3A6AFu, 0x7CD50251u, 0xCE251DA3u, 0x64BBF626u, 0x6595888Eu, 0xB0AEA2E2u, 0xFFBAC70Bu, 0x92E581BCu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xC4A2CE8Du, 0x7FEBFF93u, 0xB50D1EBAu, 0xC5E2A4BCu, 0xC18C020Du, 0x073E292Cu, 0x05BF97A4u, 0x8E516383u, 0xBB721FFEu, 0x78E67F6Du, 0x4836CD76u, 0x5B96455Bu, 0xDD46AF41u, 0x0F77AC1Cu, 0x6E87C5D8u, 0x9C9D44B6u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xB951CBCAu, 0x7566AE2Cu, 0x53402280u, 0x79F40154u, 0xAD37B466u, 0x04921D47u, 0x140ADEA7u, 0x3C20000Fu, 0x746CCB1Au, 0x11E79901u, 0x6CE4EFE3u, 0x5A5993EDu, 0x338E959Eu, 0x3937EC96u, 0x1479FE23u, 0x6E160C8Bu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xAC7CDC16u, 0x7F21FDA1u, 0xB2DFD31Cu, 0x0D780371u, 0x734641DFu, 0xB9FB1E7Eu, 0x6A2272B0u, 0xF8502816u, 0x9535165Bu, 0xEF52CF01u, 0x9A887D63u, 0xB206DB0Eu, 0x155911A3u, 0xBD49E7E1u, 0xA626BEC8u, 0x301E7D05u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xA57EF9E5u, 0xB58B2F65u, 0x57522CF0u, 0xAE9DAE1Au, 0xAFE67B1Du, 0x56ED2805u, 0x4EBAD69Eu, 0x2614E9B6u, 0xB5E3A7ACu, 0xF4A5D530u, 0x682415E1u, 0xB750F794u, 0x10C9660Bu, 0x01862008u, 0x71BB511Au, 0xD68D18B0u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xF69C4DEFu, 0x2C55D9FCu, 0xF34A1DC5u, 0xC6CA8387u, 0xB98FA329u, 0x20D2F4E2u, 0x733DB49Eu, 0xE7D49D82u, 0x1F7BD22Eu, 0xB728B877u, 0x5BECEC62u, 0xA60B89C6u, 0x3FA07C44u, 0x68787CADu, 0x147A2103u, 0xB96369BDu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x75F05EAEu, 0xCE8476F2u, 0x82461B0Fu, 0xAAB472A4u, 0xACD8CEE2u, 0xD7B40379u, 0xD24B9ADCu, 0x8B513283u, 0xABEAB086u, 0xEA1B30AFu, 0xFABA8DC4u, 0xBFE6A57Du, 0xBCB5745Fu, 0x955DD4B1u, 0xD66CBB05u, 0xE73FAD1Bu};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: M=4, K=4, base=+0x100, stride=16 ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(3, d1);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 260u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200 ---- */
    ct_set(0, d2);  /* tr0 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_fill(&ct_out[641], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3076u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: M=3, K=3, base=+0x340, stride=24 ---- */
    ct_set(0, d4);  /* tr0 ngau nhien */
    ct_set(3, d5);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1281], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 5956u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[1793]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] K=1: moi hang chi 1 phan tu 32-bit ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(3, d7);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1921], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 8708u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[2433]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] M=1, K=2: tile 1 hang x 2 phan tu ---- */
    ct_set(0, d8);  /* tr0 ngau nhien */
    ct_set(3, d9);  /* tr3 ngau nhien */
    ct_fill(&ct_out[2561], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 2 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 11396u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x480, stride 16 */
    ct_dump(&ct_out[3073]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de) ---- */
    ct_set(0, d10);  /* tr0 ngau nhien */
    ct_set(3, d11);  /* tr3 ngau nhien */
    ct_fill(&ct_out[3201], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 14084u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x500, stride 0 */
    ct_dump(&ct_out[3713]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] base o cuoi vung 2 KB: +0x7C0..+0x7FF ---- */
    ct_set(0, d12);  /* tr0 ngau nhien */
    ct_set(3, d13);  /* tr3 ngau nhien */
    ct_fill(&ct_out[3841], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 17348u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x7C0, stride 16 */
    ct_dump(&ct_out[4353]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] M = 0: tile rong -> khong truyen du lieu ---- */
    ct_set(0, d14);  /* tr0 ngau nhien */
    ct_set(3, d15);  /* tr3 ngau nhien */
    ct_fill(&ct_out[4481], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 18180u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[4993]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] K = 0: hang rong -> khong truyen du lieu ---- */
    ct_set(0, d16);  /* tr0 ngau nhien */
    ct_set(3, d17);  /* tr3 ngau nhien */
    ct_fill(&ct_out[5121], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 20740u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[5633]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han M=9 -> illegal, khong truyen du lieu ---- */
    ct_set(0, d18);  /* tr0 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_fill(&ct_out[5761], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 24580u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 - base +0x600, stride 16 */
    ct_dump(&ct_out[6273]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen ---- */
    ct_set(0, d20);  /* tr0 ngau nhien */
    ct_set(3, d21);  /* tr3 ngau nhien */
    ct_fill(&ct_out[6401], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 27396u; register uint32_t b_ asm("t1") = 0x00000014u;
      __asm__ volatile(".word 0x066289ab" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr3, (t0), t1 - base +0x700, stride 20 */
    ct_dump(&ct_out[6913]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua ---- */
    ct_set(0, d22);  /* tr0 ngau nhien */
    ct_set(3, d23);  /* tr3 ngau nhien */
    ct_fill(&ct_out[7041], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 28420u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662842b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[7553]);
    ct_out[0] = 12;

    return 0;
}
