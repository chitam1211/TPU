/* =============================================================================
 * Test C lenh : mumax.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mumax.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = max_unsigned(ms2[i][j], ms1[imm3][j])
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x8E789F8Eu, 0xB99187B4u, 0xD272BEEAu, 0xE70E726Cu, 0x07120203u, 0xE4547A90u, 0xD565C0B1u, 0xF65F026Du, 0x29FD43C5u, 0xFA497735u, 0xADA4F3C4u, 0x762CF452u, 0xC80F122Au, 0x962C967Au, 0x17E69A8Fu, 0x63C9B0A5u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x93FB1C2Bu, 0x789132CCu, 0xD1AB3FCAu, 0xD9C332DFu, 0xDA71B610u, 0x22419DF2u, 0x4BDA38ABu, 0xA74584E9u, 0xD67B72DEu, 0x6CA87E07u, 0xF82E1050u, 0x60FFC0DCu, 0x9E053BB0u, 0xAD775754u, 0x9E9EDE2Du, 0xE0CEE9CCu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x871B5B6Du, 0x257FE005u, 0x6584DA98u, 0xB6361397u, 0xFBEF3D72u, 0xE206EDD5u, 0xBD0B5E1Au, 0xAB026AD7u, 0xD2C4BBFAu, 0xB8DDE6D0u, 0x6F5DAA9Eu, 0xCA451F09u, 0x3BA72D6Du, 0xCAC0E3D3u, 0xE289911Fu, 0x55529C39u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x20ED2CDFu, 0x5223622Du, 0x7CB838F9u, 0x312CE567u, 0x01DBBF01u, 0xC1773A91u, 0xD9BCECC6u, 0x45C3FEAFu, 0xDBE7228Cu, 0xAED652E4u, 0x0696CD3Du, 0x0763FE72u, 0x4262E0D4u, 0xEC3E4EFBu, 0x8263DFD9u, 0x8EADE077u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x0A0FBAD0u, 0x4131BEFDu, 0x3E4C6964u, 0x4AC356A1u, 0x0D9AA463u, 0xF07278EDu, 0xBF1DA9AEu, 0xE4CAA1E7u, 0x59A4101Au, 0x0D81D38Eu, 0xA545BAFFu, 0xA299E5DBu, 0xE7615BFEu, 0x7301476Cu, 0x81A42B12u, 0x4258335Au};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x753731BCu, 0x7D835672u, 0x96B3D002u, 0x11217514u, 0x62A8C6C9u, 0x4ACCD47Bu, 0x966A788Au, 0x9A29745Au, 0x5540688Du, 0xC4B9749Eu, 0x2261B541u, 0xFBCAF14Eu, 0x577ED18Fu, 0xD8FA66E5u, 0x429E16DFu, 0xD085DB5Au};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x3C95A872u, 0x0D0D8E9Du, 0xD306EBFFu, 0x149A143Cu, 0x8BAB7FACu, 0xE63D2D3Eu, 0xB84B9D02u, 0xEBB72D91u, 0x091F6699u, 0xCADFA7E8u, 0x01085450u, 0x9377DBE9u, 0x54C3021Bu, 0x5BDD41FCu, 0x204A60B6u, 0x2047E581u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xC9C37B15u, 0xAE157270u, 0xF2F7CC0Cu, 0xE366F216u, 0x7DAA55EDu, 0x1BE0359Du, 0x765EE951u, 0x95CD761Au, 0xC3F029D3u, 0x060C05A4u, 0x39DCBD45u, 0x549203FCu, 0xD807D98Eu, 0x42E003B1u, 0x4AE967DAu, 0xDEAD25C5u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x771C6A6Fu, 0x916255DDu, 0xBF13652Cu, 0x2D2FFD25u, 0xDEADF095u, 0x44CC5AEBu, 0x53621834u, 0x303DDDA3u, 0x5DBAB566u, 0x69EA2C53u, 0x705E0C6Au, 0x92708909u, 0x7BABF23Bu, 0x59ADB816u, 0x8C34B671u, 0xF3C8BDD7u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x3A5C9D1Eu, 0xDFCD2B14u, 0x38A7E3A6u, 0x34549445u, 0xE027D31Fu, 0x302204B2u, 0xA64E5CF9u, 0x508FF988u, 0x64A2590Bu, 0x91AF3416u, 0x4E148EB0u, 0x3CA59786u, 0xAED04D32u, 0x19D637A8u, 0x8279C489u, 0x95900F43u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xE327C1BFu, 0xB4D69E6Bu, 0xBAD5DDEAu, 0x6698CA75u, 0xFD522A8Eu, 0x52E8CA95u, 0x9EC1FCBDu, 0xFC47C446u, 0x3DC3B46Cu, 0xCA5658E7u, 0x8EC8AC83u, 0x8709901Bu, 0x2368FB8Du, 0xBBFEDC9Cu, 0x87D7EFCCu, 0x447EB59Du};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x885187CDu, 0x6E10A444u, 0x43B3AB93u, 0x48ADD789u, 0x9705ED92u, 0x42B2C70Cu, 0x5290D505u, 0x64D6F36Eu, 0xBEAA975Au, 0x2E67E9B4u, 0x54305CE5u, 0x9C5B1747u, 0x60A9C675u, 0xFFDB3838u, 0xE6A48941u, 0xFD0619ACu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x00D3CB39u, 0xD14D6FD7u, 0xFDDC10CAu, 0x56278DD2u, 0x1DD3351Du, 0x1C6FE4D5u, 0x8BEF2A6Bu, 0xA42E7152u, 0xBFF4A5BBu, 0x194E8F92u, 0x85386CACu, 0x3D0D5EE1u, 0x136F4E53u, 0xF2959B00u, 0xD4E710D3u, 0x49704250u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x7F5756D1u, 0x77B27813u, 0x696AC399u, 0xB420839Bu, 0x3CE97817u, 0x7A5E15B2u, 0x05D1DD06u, 0x8C223EBDu, 0x38EE3939u, 0xF8107D1Fu, 0x1448E531u, 0xF0DD5FE1u, 0xAF62FBB6u, 0x2D4B1E7Du, 0x6D2BAFD0u, 0x0101011Eu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xD216D555u, 0xD22A5AC2u, 0xAD883973u, 0x93CFF4A6u, 0xE515E9F1u, 0xF27232A2u, 0x31F85E55u, 0x185071B5u, 0x936E35D6u, 0x390D9D44u, 0x0E923D57u, 0x4BA73743u, 0x40287832u, 0xEFCBF125u, 0xEBFD1202u, 0x3FD9F7B1u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x467D278Du, 0x281F7322u, 0x2F63541Bu, 0x44BB73CDu, 0x4A8E2C52u, 0x6CBDC167u, 0x57748E12u, 0x343DB6ADu, 0x797898A5u, 0xC5E20552u, 0x19869E17u, 0x60C4FE4Bu, 0xC58232FFu, 0xBA70EA65u, 0xB2930E47u, 0xADBAFBB2u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x454BEAF0u, 0x6E84388Bu, 0xC7A88B71u, 0x5511BC7Cu, 0x039E99CCu, 0xCB91A71Fu, 0x7FA36ADAu, 0x194740C4u, 0xD35EC3D0u, 0x3AB50675u, 0x2ED5246Cu, 0x23FF4903u, 0x2D540774u, 0x3F1AD408u, 0xF266FAAEu, 0x7981579Au};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0xFD9444D7u, 0xF5DFD97Cu, 0x83AB01F2u, 0xD04F5363u, 0x9B4F405Fu, 0xA2F099A7u, 0xB8C69978u, 0x5D763993u, 0x67DE39F0u, 0x05E11EFEu, 0xF055836Eu, 0xE003F23Fu, 0x4025CE0Eu, 0xBD885D4Bu, 0x8FA47149u, 0x666055F8u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x4AA6EAE4u, 0x533074ACu, 0x1F2A91B1u, 0x794BBCECu, 0x98E9AB9Fu, 0x2F4CADF1u, 0x070C04B3u, 0xBAEF2DA6u, 0xA70ED79Fu, 0x6EA9583Au, 0x265F67BDu, 0x766FFFE6u, 0xC0D3D4BDu, 0xE1BC4C96u, 0x7AF24748u, 0xE0D3EDF6u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xA26DE62Cu, 0x72FE59A4u, 0x3D988975u, 0x01C70877u, 0x01072E3Du, 0x8448105Cu, 0xE8C92BD4u, 0xB9C469A7u, 0x25FA204Cu, 0xC4922AF6u, 0xDCAC8780u, 0x535C23F7u, 0x80550FA5u, 0x32680610u, 0xB517875Au, 0xD77597DCu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xC9A865FDu, 0x9BF369ECu, 0xF65BE775u, 0x0F26D475u, 0x70D0B2A6u, 0x7B6F1E7Fu, 0x1B761F50u, 0x9DC10B71u, 0x5FD14A4Au, 0x0F919C2Du, 0x66923B18u, 0x7BB4EE44u, 0xE878DD59u, 0x50000AABu, 0x5EBA74AAu, 0xFB538722u};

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
      __asm__ volatile(".word 0x545b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x556a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x55db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc3, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x54db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x55db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x545b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x54db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x554b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x545b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x547a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x5453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x565b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mumax.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
