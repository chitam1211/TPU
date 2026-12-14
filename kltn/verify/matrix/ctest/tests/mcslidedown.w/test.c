/* =============================================================================
 * Test C lenh : mcslidedown.w
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mcslidedown.w md, ms1, imm3
 * Ngu nghia   : md[:][j] = ms1[:][j+imm] neu j+imm < 4, nguoc lai 0
 *               chi dung 2 bit thap cua imm3; md, ms1 cung loai
 * Danh sach case:
 *   01 [normal] dich 1 cot: tr1 <- tr0
 *   02 [normal] dich 2 cot: acc1 <- acc0
 *   03 [normal] dich 3 cot: tr3 <- tr2
 *   04 [edge  ] imm = 0: md = ms1
 *   05 [edge  ] md = ms1 (tr2 dich tai cho 1 cot)
 *   06 [edge  ] tile M=N=K=1 khong anh huong: acc2 <- acc3, imm = 1
 *   07 [edge  ] imm = 5 -> 2 bit thap -> dich 1 cot
 *   08 [edge  ] md la tile, ms1 la acc (khac loai) -> encoding khong hop le, phai bi bo qua
 * Ghi chu     : Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

__asm__(".include \"matrix_insn.inc\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */
uint32_t ct_out[1025] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xAA39ED65u, 0x609B7974u, 0xEB7FE499u, 0xE84EC1CAu, 0xD370FF35u, 0xEF857AE2u, 0xD6AA0F33u, 0xFDB21ABEu, 0xEEF1F669u, 0xD28AB905u, 0xBC67D748u, 0xE84E7F2Bu, 0x01015A20u, 0x4238766Fu, 0x2D71BE66u, 0x5F15FCE3u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x1F82E777u, 0xE4A9437Eu, 0x8B736B09u, 0xB0ED6A13u, 0x70A7282Eu, 0x099621E2u, 0x3C10C4E1u, 0x2A8299F2u, 0x04040BE4u, 0xE7482B26u, 0x43F54FF7u, 0xDFE80991u, 0x075D51AFu, 0xA184A341u, 0x1D72399Du, 0xD0D0950Bu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xBB491807u, 0xCA47FF26u, 0xBBE14D28u, 0x41426B32u, 0xFD69E07Du, 0x13CD361Du, 0x46BE6FC7u, 0x187EC727u, 0x2D0B84F6u, 0xFEBB8209u, 0x8F7A63EBu, 0x44D70C94u, 0x3132E914u, 0x1C0A9F66u, 0x9C44A29Au, 0xA11F6379u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x337E1A2Eu, 0x494EBE38u, 0xF863DE5Bu, 0xB0E7015Fu, 0x6EC32D1Eu, 0x16BC666Cu, 0xB44C6756u, 0x6F2CDB18u, 0x02F07D69u, 0xFD22488Cu, 0x16B8EE36u, 0xF3842893u, 0x8DDDED20u, 0x21A57411u, 0x12DC1C84u, 0x1C8E060Bu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x94EBAF81u, 0x4F847D93u, 0xEF20EA6Au, 0x9C3278A5u, 0x1CABA371u, 0x1C129A5Eu, 0x4E828A22u, 0x39638C17u, 0xFD865C16u, 0x0524CC49u, 0x4859C8CFu, 0xD06D88DDu, 0x47A0119Au, 0xD9CA6450u, 0xAE802D00u, 0xB8743BE1u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x0A4AF026u, 0x2340501Au, 0xACCA7271u, 0x4A85685Eu, 0x4B997248u, 0xFE4EA0B6u, 0x13F116C8u, 0xA2239614u, 0xB9E86D18u, 0xBC81D335u, 0x3C43E8C9u, 0x9C408653u, 0x32B3FB1Fu, 0x22C5C519u, 0x0CAFDD0Fu, 0x9B4BA169u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x38086467u, 0x2B25BFA3u, 0xE85521ECu, 0x758EE450u, 0xD659A562u, 0xC7C7EE23u, 0x35370E8Bu, 0x4B63DD05u, 0x554C14D3u, 0x4974C02Au, 0x581A6100u, 0x81270BE1u, 0x8B294C33u, 0x3B08A5F1u, 0xAA5EC41Fu, 0xFFE40FACu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xA6701C14u, 0x91A8EDCAu, 0x9106D194u, 0x55308488u, 0x3E9658F1u, 0x89382714u, 0x84EF3688u, 0x5EDF90ECu, 0x740B9E85u, 0x0A60FB98u, 0x3FA2A207u, 0xF8C8727Eu, 0xC5878A94u, 0x3B7AD9E3u, 0xBB4EBBE7u, 0x252E4423u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xD7343B0Au, 0x80827A3Bu, 0x54BBBB72u, 0x810D7D9Au, 0x4814F51Bu, 0x8EFECA2Bu, 0x43E2EDDEu, 0xC681E342u, 0xA972900Bu, 0xB43A8E02u, 0xA4FC00E9u, 0xE3FC35F9u, 0xE3ABDC71u, 0x2CEB4AACu, 0xC2FD9F53u, 0x36A2EA81u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x674ED581u, 0x7075A5C0u, 0xE9DB65D6u, 0xF721366Du, 0x4375FB7Du, 0x82189991u, 0xC79F5E54u, 0x6B6B76E3u, 0x15C1E7CAu, 0xA47A4B88u, 0xD3A4F09Du, 0xBDD88123u, 0xA33DF9E9u, 0x27053CDDu, 0x386CCD96u, 0xF40F16BFu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x8C0C6BA1u, 0x34A5CA32u, 0x8A92BC54u, 0x248F956Bu, 0x5C325654u, 0xA7E51BA4u, 0x56F665B6u, 0x3FE25B05u, 0xDD37AD63u, 0x3574BF4Eu, 0x64782E40u, 0x699173CDu, 0xC1E3A30Cu, 0x79B92AF3u, 0x92D9C2E8u, 0xD0688822u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xF0D60813u, 0x252C3FB1u, 0x915A178Au, 0x9904B4F2u, 0x5A92BD7Du, 0xC8C4D760u, 0xDBD5BCA3u, 0x8C16F626u, 0x97DA98F0u, 0x51B3DCE4u, 0xE4AD99F1u, 0xD9811A74u, 0xC1597F82u, 0xBAE38B17u, 0x2DF4041Du, 0xF0F885B5u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xA1705251u, 0xB268E45Eu, 0xCCA55D8Bu, 0x9F356B4Cu, 0x2A4823DCu, 0xFD6D45B6u, 0x07C6C049u, 0x74F0D63Au, 0x63F35B83u, 0x4FC71436u, 0x2746CF38u, 0xEE51F4C5u, 0x0B738F10u, 0x016D746Fu, 0x3AB6E2B9u, 0x41AC5975u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x4C607B25u, 0x14460DB0u, 0xC40A8B64u, 0x0EFAD7D3u, 0x96102F37u, 0x99AB263Bu, 0x451EF29Eu, 0xAD68A0A0u, 0x3387023Du, 0x9A3DFFC2u, 0xA86C4647u, 0x414CF60Bu, 0x786E635Eu, 0xDEB48B69u, 0x63522842u, 0xC4450E49u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x931BF2E7u, 0x5A8491CFu, 0x3D312A5Fu, 0x1ECA052Au, 0xCE35FE87u, 0x4C71A156u, 0x8112DFB3u, 0x5027B451u, 0xFE7217A1u, 0x42465D21u, 0x5CF845AFu, 0xE4F3F096u, 0xDBC89307u, 0x8A03C573u, 0x2DB0534Fu, 0x9ECB36DBu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x5C7DD0E2u, 0x91535632u, 0x002E8C6Eu, 0xB8132754u, 0xF2463052u, 0x3B6F49E5u, 0x1F765E26u, 0xA67B5137u, 0xABD5085Bu, 0x73E95DFCu, 0xC70CAE0Cu, 0xB948AFC3u, 0x604E1D64u, 0x278BE610u, 0x9D70AC2Cu, 0x8FF591CBu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xD679567Fu, 0x18B63656u, 0x8A7DD0F2u, 0xDF44700Eu, 0x211C3BDBu, 0x42E6BB70u, 0x8083E6C5u, 0x0FDDEA63u, 0xCE7F2685u, 0x258F3D62u, 0xA45D6E4Fu, 0x3AF5ACF7u, 0x4888249Du, 0xF6EAE819u, 0xE3495E30u, 0x2677A366u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x1418B525u, 0x910F2D76u, 0xC5528393u, 0x9B05743Cu, 0x67B70002u, 0xC377F192u, 0x6CAF3100u, 0x4AE6D328u, 0x1EA2D810u, 0x01874629u, 0xAA0DC863u, 0x7DA0C736u, 0xB4D24DAFu, 0xD196F0D2u, 0x2F116A7Cu, 0xDFB3A322u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xA7725D96u, 0x8669CD3Au, 0x61A447DEu, 0x1F15C53Cu, 0x1FD87E1Au, 0x956256D3u, 0x8672D91Cu, 0xCE4730D8u, 0xF1B6CDC3u, 0xF0904E31u, 0xF83AECB5u, 0x1890457Fu, 0xB43D9867u, 0x00FF7CE3u, 0x2C21BB9Cu, 0xEB2FE385u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xA7CF58BBu, 0x4C25719Eu, 0xD2621FA5u, 0x1E03AEFEu, 0xDDEFC5F5u, 0xAC74A829u, 0xE769C2D4u, 0x0599D4BCu, 0x6820ED78u, 0xC1D68C7Du, 0x7B8E85F3u, 0xD91D4DE2u, 0x9DD8694Bu, 0x3355972Du, 0x45BB4676u, 0xE41C38F0u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x5DBA7956u, 0x8A00E675u, 0x197D5FA3u, 0x5C5A2401u, 0x8EB6D447u, 0x31C13FCDu, 0x703A6E92u, 0xD4FA6FAEu, 0xAB251A7Bu, 0x17711A37u, 0x12BB711Bu, 0xDC630839u, 0x2AB7B768u, 0x77297BEAu, 0x70944685u, 0x8CACD579u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x2BEA1C55u, 0x4EDB7222u, 0x626A14B2u, 0xEB595FCAu, 0xC1776992u, 0x6818E2D4u, 0xBB915894u, 0x67956B79u, 0xF8CC330Eu, 0x667DE399u, 0xB691CBA0u, 0x17DDBFEBu, 0xED29C42Fu, 0x48B64A2Fu, 0xEBB92D0Eu, 0x4CDA4475u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x65D35A14u, 0x56F6BCDDu, 0xEACCAEAAu, 0xE9CA08CCu, 0x8E295316u, 0x1163AE56u, 0xECEBF03Eu, 0x1728A5B9u, 0x0CC41819u, 0xEDFBA772u, 0x4795BCCCu, 0xD6257C46u, 0xB7796260u, 0xA2C7D4E9u, 0x35FADA60u, 0x7E0D1BDFu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x8F4151E2u, 0x19859DECu, 0x7A490760u, 0x84727D75u, 0x1C33A223u, 0x45511DE0u, 0x451199C6u, 0x16EBB97Du, 0xC1167E76u, 0x283D2FB9u, 0xD0BFF31Cu, 0xE6E473F4u, 0x5BCA38CAu, 0x16DC2D6Fu, 0x67D40F14u, 0x803F1A26u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x8FE3A66Bu, 0x633703EEu, 0xB877A764u, 0xEEF0FFD9u, 0xBE755C7Eu, 0x9967FB37u, 0xA6E01C1Eu, 0x3235F6AFu, 0x68CF6538u, 0x31352427u, 0xE7EDB56Cu, 0x098909A7u, 0x39ABA499u, 0xD8055F5Bu, 0x6C1188F8u, 0x44A3096Eu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x9D185004u, 0xCA6CCF9Du, 0x66851623u, 0x9690593Eu, 0xD05020C5u, 0x9AE2093Eu, 0xBE720630u, 0x1A6EB749u, 0x7F71253Du, 0xC38F9332u, 0xA626AFEBu, 0x0E970A2Eu, 0x1D6A71F7u, 0x40F81995u, 0x97212ECDu, 0xFD13C3AEu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x086CE471u, 0xD1847DFBu, 0x040761E1u, 0xB54A5D72u, 0x09BD093Du, 0x6EC057FBu, 0xB374719Fu, 0x94F7321Au, 0x0AA37BDFu, 0xB3E90F07u, 0x640ADBFFu, 0x0A924FA6u, 0x2FD51927u, 0xEE1D2589u, 0xFF21325Au, 0xEAF13805u};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0xD3F28A56u, 0x32B1B367u, 0x7F332CF4u, 0xD2EA4FBFu, 0xE72C43A9u, 0xCD4F4419u, 0x032ABBAEu, 0x678791E1u, 0xD115C3D5u, 0x1E23D0C9u, 0x3B9FC3FAu, 0x79339B28u, 0xB6E4B24Eu, 0x2A89D5A3u, 0x4814DB9Du, 0x5E471410u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x370141A0u, 0xCD576575u, 0xCD1C3AC1u, 0x0AF6C671u, 0x842BB975u, 0xCB846B0Cu, 0x54430FBBu, 0x45E0BDB2u, 0x0DB5FDA6u, 0x2A4F6662u, 0xC369890Au, 0x174088C2u, 0xE0E2F15Eu, 0xB885A071u, 0x70DFB677u, 0x78BEF5A3u};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0x886C09FAu, 0xFBA4AB3Bu, 0x971E12DAu, 0xF2B80E45u, 0x99FD4E67u, 0xE00147CFu, 0xCBF76B3Au, 0x26153F0Eu, 0x4DEFE1A7u, 0x84D9ED70u, 0xEF7E7C85u, 0x638F6573u, 0x591A2FE0u, 0xE4336230u, 0x6A7D1610u, 0x14BE33BBu};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0xD93C1D96u, 0x0CDC7C2Du, 0x797F3604u, 0x0D792E51u, 0x4981585Cu, 0xA869B08Cu, 0x48B55814u, 0x84A749D7u, 0xCE74906Bu, 0x2E1CC797u, 0xBF127482u, 0x856E6FA8u, 0xE8D87EBBu, 0x36EE207Du, 0x69AD9206u, 0x56BE564Cu};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0xA82E9EB3u, 0x261A04C8u, 0x08AA43C7u, 0xE9B24FACu, 0x0E63A63Bu, 0xC0321262u, 0x7AAB7137u, 0xAF62A63Bu, 0xCE330100u, 0xAEED2B7Fu, 0xF86515BBu, 0xDE4E83EAu, 0x4C36E719u, 0x3DDC842Eu, 0x5D9BDFD9u, 0x3E03E99Du};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x336717F5u, 0xB1144A3Bu, 0x85671D04u, 0x9B637A5Eu, 0x71762BE1u, 0x3FB6B6A1u, 0xEEB08D13u, 0x12DC0194u, 0x5C91AF7Bu, 0xAAD68943u, 0xEAFF71D6u, 0x9DEFB982u, 0x22C99E31u, 0x2E293BAEu, 0xBBE38BB6u, 0xBED74746u};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0x802C80C7u, 0x2B9442C9u, 0x344940E5u, 0xD383060Au, 0xBBE605DBu, 0x16466DE0u, 0x13DAD101u, 0x474D0C83u, 0x3BF7E84Du, 0x9AC29E49u, 0xFF7BDAE1u, 0x775D3999u, 0xF92CB50Du, 0x205AEEA6u, 0xDCE2FE63u, 0x64CEF1E2u};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x9E077888u, 0x18BAF41Au, 0x6B096405u, 0x0150A8A7u, 0xDD070C1Du, 0x3919ACE3u, 0xD39CE977u, 0x8B91DEC1u, 0xE8838626u, 0x6047B824u, 0x37335756u, 0x5A5B944Cu, 0x32A99088u, 0x92793217u, 0x4CFADB9Eu, 0x2FAA9023u};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x583BA755u, 0x45E64D45u, 0x78A3A734u, 0x3593F172u, 0xE0620AAEu, 0xBFF38B2Du, 0xCF52AADAu, 0x4203380Cu, 0x57C97B73u, 0x63FD2702u, 0x9AA28E9Eu, 0xDA27F8BCu, 0x0B67A90Fu, 0x83D8D500u, 0x9ADE6C6Au, 0x2BAC24A3u};
static const uint32_t d36[16] __attribute__((aligned(16))) = {0x97FC95EFu, 0xEA0120A5u, 0x0EF3FB31u, 0x1510ABE8u, 0x785353AFu, 0xF4C5E7C0u, 0xCD123C5Bu, 0x39FA239Du, 0xC7C28232u, 0x7BDF2981u, 0x9BB1F2AEu, 0x23D29801u, 0x92D824A5u, 0x791865DAu, 0x730FE213u, 0xF5A6561Du};
static const uint32_t d37[16] __attribute__((aligned(16))) = {0x63C5EAAAu, 0xB2A39DC1u, 0x901350C5u, 0xE443DF44u, 0x516850B6u, 0xFEFA1E12u, 0xA7B65FBBu, 0x94EBF01Au, 0x87DFC577u, 0x3F191BC5u, 0x529C6DB7u, 0x5CAC204Du, 0x79B6B6D5u, 0x14150F13u, 0x9A0C1509u, 0xC96E95B5u};
static const uint32_t d38[16] __attribute__((aligned(16))) = {0xEB1E720Cu, 0x617E9D3Eu, 0xEAF26E6Du, 0x11D320BFu, 0x06B493B0u, 0xC39CD642u, 0x064C7151u, 0x86BDCE1Cu, 0xFCEE192Au, 0x5B585150u, 0xBC786290u, 0xA83B6B39u, 0x4AABB4CAu, 0x1E5ADA96u, 0xF770619Eu, 0x01E711BFu};
static const uint32_t d39[16] __attribute__((aligned(16))) = {0x5C9C9A54u, 0x115D6908u, 0xC712002Eu, 0x4AB2585Au, 0xB279C490u, 0xE9E9F9BDu, 0x2422C6B2u, 0x5C3FB074u, 0x38F3FBE0u, 0xDE780313u, 0xB2422697u, 0xD87C6C87u, 0xA6ABA14Bu, 0xF56DF86Du, 0xA1F148ADu, 0x9C7E2439u};
static const uint32_t d40[16] __attribute__((aligned(16))) = {0x1B2C7203u, 0x6D27E1E6u, 0x9FE2A54Fu, 0x457199BCu, 0xA8AE33B2u, 0x4B8B9BF9u, 0x88EF4F32u, 0x6B0BD8EBu, 0x51516C65u, 0xF5D48F32u, 0x13CEE168u, 0x7F8607E3u, 0x7F96E4C1u, 0x2919C79Bu, 0xDB8F46BEu, 0x0AC34B01u};
static const uint32_t d41[16] __attribute__((aligned(16))) = {0xFBE18BEDu, 0x10FDCC45u, 0x6B827D68u, 0x34B2E09Cu, 0x39261175u, 0x3561CC1Du, 0x82FEA26Fu, 0x463EC137u, 0x374638C1u, 0x821296BAu, 0x214E46C3u, 0xFA30EFB0u, 0xE1126F7Eu, 0x6F620189u, 0xA4F4910Fu, 0xD8606B9Eu};
static const uint32_t d42[16] __attribute__((aligned(16))) = {0xA14B4CEFu, 0xB0C52548u, 0xF4F7F18Fu, 0x4D99EDD1u, 0x61792F5Fu, 0xE3AEF046u, 0xF4348D68u, 0x746CEECEu, 0xE92BFC0Cu, 0xB71126A3u, 0x376EB7A8u, 0xB9A3D701u, 0x571C0E43u, 0xA0C66471u, 0xB98FEBE5u, 0x68591AEDu};
static const uint32_t d43[16] __attribute__((aligned(16))) = {0x758E6DC3u, 0x1D98783Eu, 0xA88A7373u, 0x7D5A0713u, 0x27D45343u, 0xC38D2BBFu, 0xF7F8FFF2u, 0x2C64FA33u, 0xEC36B70Bu, 0xF1C59C9Au, 0xB4E72118u, 0xA27BC6FBu, 0x94731D82u, 0x1099BD65u, 0x51801E0Eu, 0xC4BA5CD2u};
static const uint32_t d44[16] __attribute__((aligned(16))) = {0xD166A6C9u, 0x6F459E76u, 0x8C1C6065u, 0x0F0E6484u, 0xBFD7A374u, 0xD8154F0Du, 0x40FFC77Eu, 0xC7B2D7A8u, 0xAF066A1Du, 0x9B9F1E3Bu, 0xFAFF7620u, 0x79F10A93u, 0xF6EBAA37u, 0xD5695D47u, 0x959031C3u, 0x25DF4188u};
static const uint32_t d45[16] __attribute__((aligned(16))) = {0x4714BE36u, 0x36A9547Bu, 0x949F769Du, 0xCB1F7305u, 0x43A85384u, 0xD5575192u, 0xF694FACBu, 0x47F5D49Eu, 0x2BED7C6Eu, 0xAE7F3E01u, 0x104B7425u, 0x37064138u, 0x1C173E98u, 0x8C5F8AB8u, 0xB0A1B53Bu, 0x343683DDu};
static const uint32_t d46[16] __attribute__((aligned(16))) = {0x54029289u, 0xF485DA34u, 0x501D1EB1u, 0x11B161EAu, 0x58C42662u, 0x1C632915u, 0x48F0F9D7u, 0x7DBAA8D1u, 0x91BCA1A3u, 0x3D35638Cu, 0x60A32A2Du, 0xF64AD03Eu, 0x92CE819Bu, 0x3C6A96A0u, 0x4C7D261Bu, 0x6FA74E80u};
static const uint32_t d47[16] __attribute__((aligned(16))) = {0xBAA61740u, 0xEB8E88CAu, 0xAFF86CE8u, 0xDA53A057u, 0x6EFB9711u, 0x784364F4u, 0x821416D7u, 0x0037968Du, 0x63FA6009u, 0x5F4C7606u, 0xC0F86A6Du, 0x87F631C0u, 0xF85A43A4u, 0x8181BEE0u, 0x2D33E19Fu, 0x427DE970u};
static const uint32_t d48[16] __attribute__((aligned(16))) = {0xF96F5145u, 0x6532C28Eu, 0x96EAD4B0u, 0xFF202858u, 0x76C1D6CFu, 0x5CA747BEu, 0x44FCF6D9u, 0xCAABD42Bu, 0x77C1AB9Eu, 0x6373BA76u, 0x3EDD44B1u, 0x8E6C3E8Eu, 0x9FC0584Bu, 0x238BA7B7u, 0x1BEB7CFEu, 0x70CD8CC0u};
static const uint32_t d49[16] __attribute__((aligned(16))) = {0xC0D074B9u, 0xD22D8F53u, 0xCED0A310u, 0xC9BEF798u, 0x4609E1D0u, 0x1910A79Du, 0x8B403CB1u, 0x31852F09u, 0xBC35F615u, 0x30B40E45u, 0xE66638C8u, 0xF70A12B0u, 0x0004A0F2u, 0xE82CA1DBu, 0x6A3586A4u, 0x10526918u};
static const uint32_t d50[16] __attribute__((aligned(16))) = {0xBFAD28A9u, 0xB5C60B42u, 0x706A77CBu, 0x32A4685Cu, 0x6947069Cu, 0x397E2679u, 0x9C645EADu, 0x4A55402Du, 0x18961890u, 0x15873BDAu, 0xA0A24388u, 0x64D6AD54u, 0xB3F855D6u, 0x33498720u, 0x37EC810Bu, 0xB2F4E5A1u};
static const uint32_t d51[16] __attribute__((aligned(16))) = {0x85B8DAD9u, 0x9F3F46CEu, 0x0499191Bu, 0x04AAB656u, 0x1B2E1394u, 0xE37C40C2u, 0x7F48DD85u, 0x895CBAC4u, 0x0E6F255Du, 0x9412FD2Fu, 0x76728E1Du, 0x506A9235u, 0x882D545Bu, 0xEFE7E4AAu, 0x33BA8FCEu, 0x29166EEAu};
static const uint32_t d52[16] __attribute__((aligned(16))) = {0xD8943023u, 0x057DA32Fu, 0xC1B2C4F4u, 0x8BE7B6E2u, 0x5BA8F2AAu, 0x6CE96A47u, 0x97A6ED16u, 0x04C02143u, 0xF7A146ABu, 0x576D4637u, 0xD8B06BFAu, 0x9EC59B0Bu, 0xE6191162u, 0x0124700Cu, 0x3B17845Eu, 0x2B11BABDu};
static const uint32_t d53[16] __attribute__((aligned(16))) = {0xD971F16Bu, 0xFD23400Au, 0x0F363747u, 0xF463C327u, 0x9A9A5715u, 0x9ADBE02Eu, 0xE405B7DBu, 0xEB403EC9u, 0xC2FB6CE8u, 0xA6FD1E44u, 0x2613F7E3u, 0x0D8D2C4Cu, 0x7BAD855Fu, 0xB5D023A2u, 0xE889904Eu, 0x4817F113u};
static const uint32_t d54[16] __attribute__((aligned(16))) = {0x0382B02Cu, 0x2D5514F6u, 0x916E229Cu, 0xEEE559D0u, 0xECDAFACFu, 0xEBA7C863u, 0x0CFE3FCBu, 0xB33D8D81u, 0xAEB996FFu, 0xA8B58C4Au, 0xA93C39A7u, 0xDEA330E2u, 0x01DF3949u, 0x2458F535u, 0x99863FB1u, 0x1E05C05Cu};
static const uint32_t d55[16] __attribute__((aligned(16))) = {0x1D093B2Bu, 0xDC90870Fu, 0x6183F2B7u, 0xABCD3661u, 0x540CD8DDu, 0xA15AB5ECu, 0xF5C49442u, 0x524A10EAu, 0xD0A99A66u, 0xC65391A1u, 0x31B3C838u, 0x0E6F2014u, 0xF1207D2Eu, 0x4482D441u, 0xA8CD32B2u, 0x5FF9E55Cu};
static const uint32_t d56[16] __attribute__((aligned(16))) = {0x057AF2D5u, 0x3A032B58u, 0xDBD7DF4Du, 0xD5EC51B8u, 0x7D97877Bu, 0x4F7A62B9u, 0xE5E9360Cu, 0x8CA617F4u, 0xBBFD5576u, 0xDEA59BF5u, 0x68544526u, 0x96290208u, 0x1A0F627Fu, 0x335DBF31u, 0x3734DA0Au, 0x79EAFA12u};
static const uint32_t d57[16] __attribute__((aligned(16))) = {0x44675640u, 0x55B567B9u, 0xEBC7C736u, 0xF6D6DDAAu, 0x5246C785u, 0x4EAEC3F3u, 0x22E9E11Bu, 0xCD51ADFCu, 0x9957F40Au, 0x0E31A41Du, 0xA5FF5871u, 0x54081BB0u, 0xD88AC8EEu, 0xC075143Fu, 0x9480A32Bu, 0x5D931217u};
static const uint32_t d58[16] __attribute__((aligned(16))) = {0xF9FE33B7u, 0x7EB1B855u, 0xD5CB04F8u, 0xE3507283u, 0x36C551C5u, 0x97D3DA91u, 0x5C193B65u, 0x39F3A545u, 0xA3540FD9u, 0xE10933C2u, 0xBB90E97Bu, 0x1D729997u, 0x97BC7986u, 0xEFBE9CFCu, 0xF49A74F2u, 0x3C3776D5u};
static const uint32_t d59[16] __attribute__((aligned(16))) = {0x1874113Au, 0x9E9637B5u, 0x712F28FFu, 0x5A106F4Bu, 0x7BFB46F8u, 0x5DB08DD1u, 0xCC53AED7u, 0x37D12F0Au, 0xF28D8F51u, 0xD3740429u, 0xAEC1CC4Au, 0xB6A201D6u, 0x89F38CF2u, 0x6C236E6Fu, 0xE6241AD9u, 0xF094D266u};
static const uint32_t d60[16] __attribute__((aligned(16))) = {0x57976980u, 0x55168242u, 0x5218B891u, 0x0B42787Eu, 0x87CF8E0Fu, 0x1BC9AB7Cu, 0x94C109B1u, 0xAD22A58Cu, 0x632ECA45u, 0xCF892A0Bu, 0x2D7B64EFu, 0xD40B363Cu, 0x352B9843u, 0x91D030C8u, 0xF8E788F4u, 0xB020A5D9u};
static const uint32_t d61[16] __attribute__((aligned(16))) = {0x25B39C66u, 0x2B2F5183u, 0x16BF6419u, 0x480863ECu, 0xFBD4585Bu, 0xBA3ECD1Bu, 0xE92C1538u, 0x1D9BCE5Du, 0xDE1D8265u, 0x8AECAA3Du, 0xB8C998DCu, 0x30B66BCCu, 0xCF91B81Du, 0xC36F91CEu, 0x70F59B2Eu, 0xCF312EAEu};
static const uint32_t d62[16] __attribute__((aligned(16))) = {0x80D7E77Au, 0x07FECE1Cu, 0xF6590744u, 0xE2103984u, 0xBC3A8ADFu, 0xA1383D85u, 0xB196F456u, 0x0684C107u, 0xC95348D1u, 0xE5D08482u, 0x0A45253Fu, 0x84AA8C58u, 0x53BC4360u, 0xFE80B2DFu, 0x41E9B83Bu, 0x84620DE3u};
static const uint32_t d63[16] __attribute__((aligned(16))) = {0x76C257B4u, 0x00F9178Fu, 0x8D9CE8E6u, 0xD00D44F6u, 0x736D1034u, 0x35D1EE83u, 0xF249D9BDu, 0xE13BC210u, 0xFC5FC732u, 0x78F1C3D6u, 0x30F52EBEu, 0x89B9E786u, 0x917F1353u, 0xD5E4559Fu, 0x200F6F9Bu, 0xFED0F466u};

int main(void)
{
    /* ---- CASE 01 [normal] dich 1 cot: tr1 <- tr0 ---- */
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
      __asm__ volatile("mcslidedown.w tr1, tr0, 1" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] dich 2 cot: acc1 <- acc0 ---- */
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
      __asm__ volatile("mcslidedown.w acc1, acc0, 2" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] dich 3 cot: tr3 <- tr2 ---- */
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
      __asm__ volatile("mcslidedown.w tr3, tr2, 3" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] imm = 0: md = ms1 ---- */
    __asm__ volatile("# ---- CASE 04 [edge]");
    ct_set(0, d24);  /* tr0 ngau nhien */
    ct_set(1, d25);  /* tr1 ngau nhien */
    ct_set(2, d26);  /* tr2 ngau nhien */
    ct_set(3, d27);  /* tr3 ngau nhien */
    ct_set(4, d28);  /* acc0 ngau nhien */
    ct_set(5, d29);  /* acc1 ngau nhien */
    ct_set(6, d30);  /* acc2 ngau nhien */
    ct_set(7, d31);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mcslidedown.w acc2, acc3, 0" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] md = ms1 (tr2 dich tai cho 1 cot) ---- */
    __asm__ volatile("# ---- CASE 05 [edge]");
    ct_set(0, d32);  /* tr0 ngau nhien */
    ct_set(1, d33);  /* tr1 ngau nhien */
    ct_set(2, d34);  /* tr2 ngau nhien */
    ct_set(3, d35);  /* tr3 ngau nhien */
    ct_set(4, d36);  /* acc0 ngau nhien */
    ct_set(5, d37);  /* acc1 ngau nhien */
    ct_set(6, d38);  /* acc2 ngau nhien */
    ct_set(7, d39);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mcslidedown.w tr2, tr2, 1" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] tile M=N=K=1 khong anh huong: acc2 <- acc3, imm = 1 ---- */
    __asm__ volatile("# ---- CASE 06 [edge]");
    ct_set(0, d40);  /* tr0 ngau nhien */
    ct_set(1, d41);  /* tr1 ngau nhien */
    ct_set(2, d42);  /* tr2 ngau nhien */
    ct_set(3, d43);  /* tr3 ngau nhien */
    ct_set(4, d44);  /* acc0 ngau nhien */
    ct_set(5, d45);  /* acc1 ngau nhien */
    ct_set(6, d46);  /* acc2 ngau nhien */
    ct_set(7, d47);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettilemi 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileni 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileki 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mcslidedown.w acc2, acc3, 1" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] imm = 5 -> 2 bit thap -> dich 1 cot ---- */
    __asm__ volatile("# ---- CASE 07 [edge]");
    ct_set(0, d48);  /* tr0 ngau nhien */
    ct_set(1, d49);  /* tr1 ngau nhien */
    ct_set(2, d50);  /* tr2 ngau nhien */
    ct_set(3, d51);  /* tr3 ngau nhien */
    ct_set(4, d52);  /* acc0 ngau nhien */
    ct_set(5, d53);  /* acc1 ngau nhien */
    ct_set(6, d54);  /* acc2 ngau nhien */
    ct_set(7, d55);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mcslidedown.w tr0, tr1, 5" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] md la tile, ms1 la acc (khac loai) -> encoding khong hop le, phai bi bo qua ---- */
    __asm__ volatile("# ---- CASE 08 [edge]");
    ct_set(0, d56);  /* tr0 ngau nhien */
    ct_set(1, d57);  /* tr1 ngau nhien */
    ct_set(2, d58);  /* tr2 ngau nhien */
    ct_set(3, d59);  /* tr3 ngau nhien */
    ct_set(4, d60);  /* acc0 ngau nhien */
    ct_set(5, d61);  /* acc1 ngau nhien */
    ct_set(6, d62);  /* acc2 ngau nhien */
    ct_set(7, d63);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x7c8a08ab  # mcslidedown.w tr1, acc0, 1  [phai bi tu choi]" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    return 0;
}
