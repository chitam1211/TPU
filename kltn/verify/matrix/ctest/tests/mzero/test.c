/* =============================================================================
 * Test C lenh : mzero
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mzero md
 * Ngu nghia   : md[i][j] = 0 voi moi i, j
 * Danh sach case:
 *   01 [normal] xoa tr1 (thanh ghi khac ngau nhien, giu nguyen)
 *   02 [normal] xoa acc2
 *   03 [normal] xoa tr0
 *   04 [normal] xoa acc3
 *   05 [edge  ] xoa thanh ghi da bang 0 (acc3)
 *   06 [edge  ] tile M=N=K=1 khong anh huong: van xoa ca 16 word cua tr2
 *   07 [edge  ] mzero2r (imm3 = 001) chua ho tro -> phai bi bo qua
 * Ghi chu     : Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

__asm__(".include \"matrix_insn.inc\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */
uint32_t ct_out[897] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xACAAA1F3u, 0xED02BAECu, 0x7EB2A713u, 0x32690665u, 0x1AD79D72u, 0x9665BFFDu, 0xA3EF1A52u, 0x1C3F386Du, 0xD9DDC94Cu, 0xDAF8CA92u, 0x7613EC30u, 0x7F2C0C94u, 0xABBB1C85u, 0xE3ABCC10u, 0xA798261Eu, 0x9DFF94FCu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xF6A8C7ACu, 0x1BF6E7EDu, 0xE2D3EF51u, 0xA8DD04D8u, 0xBF19EF3Eu, 0xDA5459F4u, 0x7F9603F5u, 0xED0563E1u, 0x28DFEF96u, 0x6A46B2ADu, 0x0F5739D2u, 0x9D4B4EE7u, 0x52F261B6u, 0x1EBDA488u, 0x7E3F44ECu, 0x5BB7A0CEu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xCBD80B32u, 0x0D5CD596u, 0x61AB49FEu, 0x5500C2E6u, 0xA3BCA842u, 0x4418C5CCu, 0x676E0522u, 0x15060595u, 0x3D36047Eu, 0xAD38CFABu, 0x648EEA3Cu, 0x54271E19u, 0xB63DE870u, 0xBDBFE14Bu, 0xB47118BCu, 0x6FD1831Au};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x3E176891u, 0xBD71A13Eu, 0x4FCFA22Fu, 0x6C55FCB4u, 0x9422A5AEu, 0x5649275Eu, 0x4EDB9F22u, 0x2F5AE00Fu, 0x45DC97BDu, 0x49D5EBAAu, 0x3F25C2BDu, 0xBA1C3270u, 0x78E55329u, 0xC176A7C4u, 0x08E9D247u, 0x8662CE8Eu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x785198F5u, 0x55DA7E19u, 0x94F21900u, 0xEDA1B95Au, 0xA2CDBFAAu, 0x6F5FA64Fu, 0x4DE71E16u, 0x6B836263u, 0x3D1FD739u, 0xC3D76A21u, 0x38A6AFFBu, 0x75058F30u, 0xC919E83Du, 0x9C199FD4u, 0xBA5AC26Au, 0x64A408EDu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xB12BA6C2u, 0xFCEBAFBFu, 0x9D55AF9Cu, 0x56D2BF8Fu, 0xDEF1A1E6u, 0x2C438F1Eu, 0x49AD4EFEu, 0x70AB0F23u, 0x47E18DA4u, 0x4A959D0Du, 0x9CB7872Cu, 0xBA516DC2u, 0xCBDD6B24u, 0xCCB3691Cu, 0x0585A0EFu, 0x1049E38Au};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x82BD52BBu, 0x8F62CC6Cu, 0xB595F067u, 0x5BAF6586u, 0x8F0D288Fu, 0xAE392C11u, 0xABDA2ACAu, 0x41B6FDF1u, 0x56F42067u, 0x079D99DAu, 0x59BAE492u, 0x77125553u, 0xDF2AFE94u, 0x1946FFFDu, 0x6EAA14A4u, 0xCAE83EFAu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xCE02D7B4u, 0x89D77D8Au, 0xCF45E097u, 0x517E4A10u, 0x377E6B53u, 0xD6DAFAE3u, 0x3DC0ACA8u, 0x2C13316Eu, 0x7285819Au, 0xE5B96C6Cu, 0x1B0A651Du, 0x9ADC67E8u, 0xFD216EE8u, 0x19039D5Au, 0x98F5BFA4u, 0x6A838B93u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xCD41885Bu, 0x3EBFC3A2u, 0xA94ED993u, 0xCA965DAAu, 0xB1999147u, 0x4434873Au, 0xABBD6DA1u, 0x100BF33Bu, 0xC0F5B53Eu, 0xF4607669u, 0x29C175B1u, 0xED2CC4CAu, 0x534F57B4u, 0x89302505u, 0xFBBE9B4Cu, 0xD5D27353u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xA7422A15u, 0x8341C691u, 0x2A4DC3F1u, 0x1258ACA0u, 0x9CBB51B1u, 0xE767522Eu, 0xCD17A9C8u, 0xED90D208u, 0x04EF02DCu, 0x6250035Au, 0xFBAD6327u, 0x00CEE42Fu, 0xEEAB9A36u, 0x2C1C5E6Au, 0x0A9CC591u, 0x5A85CF4Fu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x99553311u, 0x7B80357Du, 0xBB032AF1u, 0xF338741Eu, 0x8665FA6Du, 0x8334FCA1u, 0x50CB7E41u, 0x8C4F9D16u, 0x84466192u, 0xA4EA3A60u, 0xD2F4F706u, 0x8BC1C4A1u, 0x92DA1243u, 0x6ECCEFE2u, 0x87250551u, 0xADA1768Du};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x0260A85Fu, 0x790C5760u, 0x25338120u, 0xA601577Bu, 0xA70C9DAAu, 0xD6791331u, 0x34FF4F84u, 0x7C64B62Cu, 0xE87C0F03u, 0x1431A6AFu, 0x88E71EC0u, 0xC2861BE4u, 0xC0A7F0ADu, 0x945A2BBEu, 0x14416E6Eu, 0x32695D23u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x25BE47B4u, 0x408973A9u, 0x6FA61789u, 0x2C0AACD3u, 0x8B79ADD4u, 0x7140BDEFu, 0x4E4EDC85u, 0x04FA5306u, 0x23BEEA3Eu, 0x77108472u, 0x31E522C6u, 0xCBD99823u, 0xA37A3D1Bu, 0xA63319B3u, 0x9E114E99u, 0xFCE24C63u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xC361503Au, 0xCFDBF549u, 0x6D1685BDu, 0x540048FAu, 0xEE18AAEAu, 0x8F648D36u, 0x328ED2AEu, 0x3961E5D0u, 0x9D17869Bu, 0xFDB9BB00u, 0xCA2AB39Au, 0x4E7D516Du, 0x1A655D72u, 0xD93CAC8Bu, 0x03544BA6u, 0x64FB0DC8u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xDE9AFBA7u, 0x39994C89u, 0xA2E02047u, 0x151329E9u, 0x16D6B711u, 0xB0182DB9u, 0xA49D956Du, 0xE50C0766u, 0x6F131994u, 0x5FC7886Eu, 0x0968A589u, 0x7E619973u, 0x5082D673u, 0xF0C39D8Bu, 0x749084ABu, 0x4CC6913Fu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xE8A6FD7Bu, 0xB1814453u, 0x81BB426Cu, 0xAB49CB4Au, 0x981293FFu, 0xFCE2C707u, 0xF24E8341u, 0x46EBD75Fu, 0x152884C9u, 0x02B0150Eu, 0x7D2E8658u, 0xCC9A3EF9u, 0x749B990Du, 0x0E2FE1FAu, 0xE3EB406Du, 0x03CB861Au};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x659B5FD0u, 0x74671755u, 0xC7F4536Du, 0x7C257F63u, 0x93B98A12u, 0x7132CB8Eu, 0x53BF3502u, 0x4C47F7C3u, 0x647FE3AAu, 0x7FEC898Eu, 0xCC250321u, 0xCEF91FA3u, 0x6EA52FDDu, 0xA0D38076u, 0xD38972C6u, 0x5850ECD1u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x2C471247u, 0x35409078u, 0x9492D314u, 0x0827E918u, 0x3847F53Au, 0x55FF5A76u, 0x5BC99B0Fu, 0x3490448Bu, 0xAD0C7A69u, 0x6ADF182Cu, 0x8EBADE0Du, 0xBCD57E0Au, 0x5F0CDE63u, 0xEC578830u, 0x70A0D5EEu, 0x3729A5C3u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x1B04D4DDu, 0x98D61D05u, 0x86F6CD9Eu, 0x4A74A901u, 0x75BB5EA2u, 0xA38036AAu, 0xAC65FC91u, 0xC69B9437u, 0x7A014315u, 0xDEA852DFu, 0xB5A9B6F3u, 0xB989F6ADu, 0x2CD75A9Au, 0xAE1903AAu, 0x46DEE976u, 0x4FE08B21u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x87D473D4u, 0x469BE148u, 0xF57965C1u, 0x8564EB34u, 0x116C5DCEu, 0xD35FAA93u, 0xBFF7A8EDu, 0x136420F5u, 0xFDD5576Au, 0xB64A9E4Cu, 0x1CD9C895u, 0xC6CC2206u, 0x9C9B36C8u, 0xD4E363A3u, 0x06EE97B4u, 0xCC6FA0A6u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x5F66D395u, 0x3D420AAAu, 0x2E00F06Fu, 0x0E74AE95u, 0x7AAF76AEu, 0xCA594880u, 0xF3681881u, 0x39DEB801u, 0x71B9722Fu, 0xEADFA38Eu, 0x3257C9E1u, 0xB811B19Eu, 0x20B28A24u, 0x6AB67BDBu, 0xF08FA4DDu, 0x2A743F2Au};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x6EA9B1A6u, 0x9BA945D9u, 0x67E27D95u, 0x7DD7E2D2u, 0x7745A6C6u, 0x27245411u, 0xE547884Au, 0xCC31C73Eu, 0x5A604034u, 0xD2C698EEu, 0x8926CA21u, 0x2D4A9EC0u, 0x25F2501Fu, 0xEEB42180u, 0x7DD73F65u, 0x0340FAC8u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xE1E81AF8u, 0x0F3A9EB0u, 0xE73C4532u, 0xA158E662u, 0x1924EEF9u, 0xE95AA62Fu, 0xC75FA8CFu, 0xD078D47Du, 0xF7CFDEC9u, 0x787DBE6Bu, 0x0D39D7F9u, 0xA5C7FF53u, 0x8255CB0Eu, 0xFD5D56ADu, 0x87605AEBu, 0xC6D4F857u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x64B2D568u, 0x13D018ADu, 0x2761F66Cu, 0x4DB50A27u, 0xC09514AFu, 0x5C237715u, 0x4B53DDD9u, 0xFB42E09Bu, 0x228ACBE1u, 0xF97B1C97u, 0xE3A1782Bu, 0x70392547u, 0x43A9ECBDu, 0xF003FF53u, 0x68FF5161u, 0x123202C4u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x55DCB357u, 0x1EB885D1u, 0x70E7530Au, 0x48572A39u, 0xFC41B707u, 0xC97697C7u, 0xCB4DD7B9u, 0x3BF6B97Eu, 0x35270D9Eu, 0x6C47B834u, 0x5C806693u, 0x56ECAD79u, 0x5C6DF95Eu, 0x8747D303u, 0x61391D8Eu, 0xE2BE58D9u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xF389E161u, 0x58B988AAu, 0xBE114144u, 0xE4C9FF58u, 0x5E360BD5u, 0x3300F841u, 0x586197D8u, 0x7C817FDCu, 0x3A96797Bu, 0xF1EB3DA1u, 0x0FD9311Eu, 0xAEFEFC44u, 0xA0945AF3u, 0xE084B671u, 0x5717754Bu, 0x63101F5Cu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x724A7EFFu, 0xE2C25D60u, 0x4349A39Eu, 0x526F4220u, 0x35212567u, 0xF8CAF74Eu, 0xE9850605u, 0x95BA66D3u, 0x8AFBEF72u, 0x63E865BFu, 0xDD8F6702u, 0xF1B7E653u, 0x0DA5FA4Cu, 0x5292146Cu, 0xFC0B6048u, 0x9530CD4Cu};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x8AAA67B6u, 0x53C39EECu, 0x989791ADu, 0x62ED2685u, 0x59CB43D5u, 0xE445F546u, 0xEEB78CC7u, 0x66CE405Du, 0x2A8B23E8u, 0xB643A6CCu, 0x8BFF2CF2u, 0x2A52739Eu, 0xBAADD630u, 0x32A41E7Eu, 0x03E7B03Cu, 0x8120D8A0u};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0x73BE5948u, 0xF50C162Cu, 0x8FE969F0u, 0x9229EEF8u, 0x765A7D9Au, 0x9C3DD27Du, 0x51FEC143u, 0x4FA1F7C3u, 0xA3914830u, 0xA5CA9DADu, 0x7596F87Eu, 0x5435479Eu, 0x2A6CD40Du, 0x73C4799Au, 0x35B177A6u, 0x16F4BB33u};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0x51D95DE3u, 0xEA3C525Bu, 0x2D3A3EC5u, 0x6876D072u, 0x3DB20F47u, 0x5777007Du, 0x9F10F0F1u, 0xCD434753u, 0xFB013E3Cu, 0xF10FA97Fu, 0x341F56E1u, 0xB9EC76F3u, 0x152E8DABu, 0x414F9F68u, 0x630A5E08u, 0xBDA77661u};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0x49066452u, 0x8D7C8595u, 0xB06028BCu, 0x8DC99F5Au, 0x8294CD7Au, 0x1DBAB3E0u, 0xAA6A3138u, 0xD6D716B2u, 0x930ED50Cu, 0x97B60C95u, 0x2A4E7CB3u, 0x81FF15D1u, 0xA888CA89u, 0x5920FCCAu, 0x0C83DF0Bu, 0x034ECD96u};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x01E8D7A6u, 0x10D060DCu, 0xB8A60935u, 0xF0BA2F8Bu, 0x3B4D39FFu, 0xB72440ABu, 0x2FB41054u, 0xF98DD298u, 0x3435A59Eu, 0x56EEAF46u, 0x37B07EDDu, 0xB072EED7u, 0x33FE351Au, 0xD29E995Bu, 0x0245DABFu, 0x90598B60u};

int main(void)
{
    /* ---- CASE 01 [normal] xoa tr1 (thanh ghi khac ngau nhien, giu nguyen) ---- */
    __asm__ volatile("# ---- CASE 01 [normal]");
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(1, d1);  /* tr1 ngau nhien */
    ct_set(2, d2);  /* tr2 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_set(4, d4);  /* acc0 ngau nhien */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mzero tr1" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] xoa acc2 ---- */
    __asm__ volatile("# ---- CASE 02 [normal]");
    ct_set(0, d8);  /* tr0 ngau nhien */
    ct_set(1, d9);  /* tr1 ngau nhien */
    ct_set(2, d10);  /* tr2 ngau nhien */
    ct_set(3, d11);  /* tr3 ngau nhien */
    ct_set(4, d12);  /* acc0 ngau nhien */
    ct_set(5, d13);  /* acc1 ngau nhien */
    ct_set(6, d14);  /* acc2 ngau nhien */
    ct_set(7, d15);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mzero acc2" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] xoa tr0 ---- */
    __asm__ volatile("# ---- CASE 03 [normal]");
    ct_set(0, d16);  /* tr0 ngau nhien */
    ct_set(1, d17);  /* tr1 ngau nhien */
    ct_set(2, d18);  /* tr2 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_set(4, d20);  /* acc0 ngau nhien */
    ct_set(5, d21);  /* acc1 ngau nhien */
    ct_set(6, d22);  /* acc2 ngau nhien */
    ct_set(7, d23);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mzero tr0" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [normal] xoa acc3 ---- */
    __asm__ volatile("# ---- CASE 04 [normal]");
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mzero acc3" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] xoa thanh ghi da bang 0 (acc3) ---- */
    __asm__ volatile("# ---- CASE 05 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mzero acc3" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] tile M=N=K=1 khong anh huong: van xoa ca 16 word cua tr2 ---- */
    __asm__ volatile("# ---- CASE 06 [edge]");
    ct_set(2, d24);  /* tr2 = 0xFFFFFFFF */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettilemi 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileni 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileki 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mzero tr2" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] mzero2r (imm3 = 001) chua ho tro -> phai bi bo qua ---- */
    __asm__ volatile("# ---- CASE 07 [edge]");
    ct_set(0, d25);  /* tr0 ngau nhien */
    ct_set(1, d26);  /* tr1 ngau nhien */
    ct_set(2, d27);  /* tr2 ngau nhien */
    ct_set(3, d28);  /* tr3 ngau nhien */
    ct_set(4, d29);  /* acc0 ngau nhien */
    ct_set(5, d30);  /* acc1 ngau nhien */
    ct_set(6, d31);  /* acc2 ngau nhien */
    ct_set(7, d32);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0c80022b  # mzero2r acc0  [phai bi tu choi]" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    return 0;
}
