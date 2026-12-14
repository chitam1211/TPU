/* =============================================================================
 * Test C lenh : mcslideup.w
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mcslideup.w md, ms1, imm3
 * Ngu nghia   : md[:][j] = ms1[:][j-imm] neu j >= imm, nguoc lai 0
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xA7E942BAu, 0xEC02E26Du, 0xC754510Du, 0x252D4913u, 0xA3AFBC70u, 0xB4B97A8Bu, 0xE4CA57D5u, 0x0CFE5763u, 0xC3119D37u, 0xDA6011C7u, 0xDDE81911u, 0x6B69E2B5u, 0xCCBAD895u, 0x84DD463Au, 0x746A791Cu, 0x92556B1Bu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x9031E8B2u, 0x597AB70Fu, 0x53ED461Cu, 0xA4AB0AE1u, 0x6EF17B1Bu, 0x4CF32D9Cu, 0x93809817u, 0x4335BABEu, 0xB196529Fu, 0x709793A8u, 0x032626D2u, 0x71EFB49Cu, 0xEE5C8EFEu, 0xE494EF12u, 0x7C65395Eu, 0x7FBD376Eu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xE513B602u, 0x558561DAu, 0x5B661FE3u, 0xAFD551A3u, 0xF9855A21u, 0xA74448D9u, 0x6F212579u, 0x6A4C4733u, 0x5C4529B9u, 0x2A698171u, 0xC1013433u, 0x67266AD9u, 0x9CB46516u, 0xA4E3E758u, 0xF87393C0u, 0x0C77C29Au};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x8F0F4182u, 0xBDDD5A75u, 0xEDF36523u, 0xDCD1D291u, 0x5150F2A5u, 0xE8BD4E7Du, 0xC281F6C3u, 0x33022E2Fu, 0x0E789113u, 0x430EDF19u, 0xCD8920F8u, 0x45AE0235u, 0xB0067C7Fu, 0x7ACC1A51u, 0x8F9D7C0Au, 0xCFEB6E52u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x45F90609u, 0x746851B3u, 0x420E4BF3u, 0xD98BDCBAu, 0x422EDC08u, 0xBB0CF95Du, 0x6A2E8B0Cu, 0xF7590EABu, 0x4EBAF03Du, 0x874D5D9Fu, 0x6ABADB79u, 0xB01F53DAu, 0x30444090u, 0xFC60B38Au, 0xF88E06AFu, 0xD2E7DBEFu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xCDF6FE6Cu, 0x9CAC8478u, 0x96ECD8FFu, 0xA68D64D3u, 0xBC7E64A5u, 0xAD344ADDu, 0x6B03AB65u, 0x171F1A24u, 0x204B2522u, 0x43D066B6u, 0x48FB1D83u, 0xAAEA5075u, 0x01CBCBACu, 0xE3FF145Fu, 0x44AB6B81u, 0xB23F99FBu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x569F44AFu, 0xCEBBF065u, 0x50494B46u, 0x6C7F1F6Bu, 0x2786EB8Cu, 0xF5E5409Cu, 0xB61DC037u, 0x9919CBB5u, 0xA196F201u, 0x44EE062Eu, 0x11E22923u, 0x0D87BAF3u, 0xC4432C52u, 0x4CD1A551u, 0x6020B4ACu, 0xFEB4E4EFu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x0DA4C0D5u, 0xEACD6DB9u, 0xAE924BC5u, 0x09849081u, 0xEF2C9FD2u, 0xBF5764D5u, 0xCB2EC356u, 0x7F3EBE43u, 0xCBE4EC68u, 0xFA1F91E3u, 0x61DD2534u, 0x6A7D6935u, 0xAD34EAF8u, 0x36140815u, 0xD24860B9u, 0x894D9147u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x763A4687u, 0x8AAF02E8u, 0x007D10CFu, 0x59A5AD35u, 0x94EF2759u, 0x66901D65u, 0xE7E0B218u, 0x65D51BDCu, 0xF2FFC8ACu, 0xCDBAC7EFu, 0x8B2DBCFAu, 0x07C870A3u, 0x117AAB17u, 0x822D9DCEu, 0xC8B80C11u, 0xE59A65F1u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x2562EDE8u, 0xC048D8EBu, 0x2382546Cu, 0xC0A5BC95u, 0xEB5E1429u, 0xD1DD683Eu, 0x95ED6299u, 0xCD03CD74u, 0x427F309Au, 0x035D8EB9u, 0x16CA0CCAu, 0x70AEAF11u, 0xA34B60C2u, 0x869160E4u, 0x8399D37Eu, 0x181BA514u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xF36A4092u, 0xA43B45E2u, 0x97A9E78Cu, 0x2888670Fu, 0x2FBE8BA0u, 0xCD1E1DB7u, 0xC41FF0D2u, 0x7C4293ADu, 0xC457A4D8u, 0x7E3C53BFu, 0xE0DE5162u, 0xD6CD290Du, 0x5D8E1009u, 0x480A8E35u, 0x90CC65B8u, 0xC061C018u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xE0AF908Au, 0x8EBB8621u, 0x1671D499u, 0xADB1BBE0u, 0x37BDFC1Au, 0xE3E567EAu, 0x5E462B50u, 0xF6FFD77Eu, 0x35306EC1u, 0x45343D9Du, 0x009478B3u, 0x80E54C25u, 0x49EAB707u, 0x94769F39u, 0xFB4BB22Eu, 0xCF01F073u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xBC489FF4u, 0x2E7E79D0u, 0x92AA3C23u, 0x3740B73Au, 0x3F0DCAE2u, 0xC8CAAD86u, 0x10746205u, 0xF74642C6u, 0xDED334BAu, 0x95F2E098u, 0xEA8A5F20u, 0x5FE0F33Cu, 0xA53CD49Fu, 0x9FF62328u, 0xCF29A040u, 0xD5EFBEFBu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x7D33B4CAu, 0x166A73F7u, 0x0C2CB641u, 0xF3995DA0u, 0xF5C868DAu, 0xA594FC79u, 0xEC6ECB64u, 0x7423CF23u, 0xCDF55675u, 0x82AA0862u, 0xB4D828AFu, 0xE8AB3F4Cu, 0x49084507u, 0xFE6F7D61u, 0x09E95F4Bu, 0x2A99EEB8u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x46C80378u, 0x88265F3Cu, 0x2BCEE385u, 0xB3161ECEu, 0xB8E8653Au, 0x66C00D71u, 0x05C3CCBAu, 0x62739AFEu, 0x8C4FE227u, 0xA9167F9Bu, 0xD78C7658u, 0x49F44D04u, 0x2B23ED4Fu, 0x089BA5B8u, 0xF5ED47F1u, 0x51E468BAu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x8D538E24u, 0xF1F331C7u, 0xEC1C0AB8u, 0x5D7B058Du, 0xE7311D06u, 0x917EDAA9u, 0x9E9EC867u, 0xBE0CE206u, 0x20F12212u, 0xB9ECA4C6u, 0xF90DE30Bu, 0xC14FFDD4u, 0xA0AE8A1Fu, 0x5225C945u, 0x278ACCA8u, 0x78D85BF6u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xEA47D5D0u, 0x8209D5EAu, 0xE73C9282u, 0xC4D13CE5u, 0x5AE11A99u, 0xEBD3D695u, 0x1A5BBA17u, 0xE86F2BC1u, 0xD7E81156u, 0x51005608u, 0x5DA27C8Cu, 0xE1B35126u, 0xE260021Fu, 0x9B71648Fu, 0xFF82758Eu, 0xF685343Au};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x15716F64u, 0x8EC24F00u, 0x3A80D204u, 0x17279617u, 0x55E5CD41u, 0x276D2FAFu, 0x1F64B141u, 0x0EF36217u, 0x02077E0Du, 0x1D873E64u, 0xEFF61A7Fu, 0xDD886EE7u, 0xC1D7272Cu, 0xFC74D255u, 0xF3F6EBB0u, 0x7BE2FBD8u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x0CD00782u, 0x4551167Bu, 0xFF86D827u, 0xE65723F3u, 0xC0A06EB1u, 0x6DD67873u, 0x06D141AAu, 0x9DA19549u, 0x1CB6991Cu, 0x074D6DC0u, 0xABA90768u, 0x9424F29Bu, 0x9C1CBA50u, 0x91B38B40u, 0x3C1B50DFu, 0xBA1A680Cu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xA46DA4D1u, 0x0ED2253Bu, 0xC4F4E8A8u, 0x1F994ACBu, 0x90D5B4E6u, 0x3271427Eu, 0xC6D8F29Bu, 0x1488D06Du, 0x0766F20Du, 0x7D4DFEF6u, 0xA46B1BD8u, 0xD7B36D46u, 0xCF713ECBu, 0xA93735DDu, 0x7535BFABu, 0xAE64F74Fu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xD2BFC3DDu, 0x6DC5F953u, 0x7D00D16Eu, 0x5100B4B3u, 0x682DF404u, 0x9F409DF5u, 0x6AD0552Du, 0xDD2808D0u, 0xDBCEF55Du, 0x47FCEC49u, 0xAD9023DAu, 0x0BDAC162u, 0x4EC13DEEu, 0x2B9E7DA8u, 0x5E3E76DFu, 0x758B5286u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x7B5428B9u, 0x354A627Cu, 0xC7ECFD5Du, 0x4D4AEEA7u, 0x3BBBECBBu, 0x1D3FCF24u, 0x02742974u, 0xEFB9DD77u, 0xFD89A2CBu, 0x75971895u, 0xD2914988u, 0x86302AB3u, 0x66EF9492u, 0xF1A593E2u, 0xCF581FA5u, 0x1A3665BDu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x2906521Cu, 0x0A293BCFu, 0x2E61E7F0u, 0xB1EF000Eu, 0x628C2D07u, 0xD6DF6EDCu, 0xFD75495Du, 0x2813B0A9u, 0x6EB321C8u, 0xEE2B0A3Du, 0x4CC89798u, 0x0FBF1DB5u, 0xEB143891u, 0x1AB9A6C2u, 0x69BB0867u, 0x4BF3BDEDu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x0B1AE8AFu, 0xA09DFF59u, 0x07CC4089u, 0xFB050DABu, 0xEA18979Cu, 0xAA8BEA1Cu, 0x5B2E0D43u, 0x20EAE5C0u, 0x4F66DFD9u, 0x8D00E759u, 0xA3D857E5u, 0x568A6B44u, 0xEBB14588u, 0xDC2F7BA3u, 0xAD8DBB33u, 0x62DB708Fu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x9A591DB5u, 0xBA9E49C6u, 0xED37FF98u, 0x47A63A52u, 0x31C4B40Eu, 0xCB7D3E81u, 0x6BD20586u, 0x15FD76B7u, 0x24409B22u, 0x0F1E1DBEu, 0x39C8CABEu, 0x9B120CFFu, 0xDFB8F66Eu, 0xB2A565C2u, 0x06A19EFCu, 0x6F1EF83Cu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xC1CE2841u, 0xD3C5941Bu, 0xB2073BCEu, 0x8E9D23BCu, 0x59A3EF92u, 0xE4CAEE5Au, 0x826D4CFCu, 0xBDAF319Eu, 0xB75C7CE2u, 0x244D06FDu, 0xE5208605u, 0xB50852E6u, 0x451AD6C0u, 0x47F6DBD7u, 0x77EA4DC1u, 0xCCC410FCu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x6BB3880Eu, 0x7624218Au, 0x69194F96u, 0x3DA744DEu, 0xAE3EE1ACu, 0x5197C136u, 0xF824FF34u, 0xC8DD57F1u, 0xEF744728u, 0x59151DA5u, 0x2C62F6B3u, 0x9C696E6Fu, 0x5ADE5B5Du, 0x440AFA59u, 0xCD3FB80Bu, 0x24750874u};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x042DD762u, 0xFC142A19u, 0xFD3E8805u, 0x541513CFu, 0x0278E920u, 0xF82DEB73u, 0x69C62594u, 0xE8DC8D56u, 0xBE6FFEC1u, 0xC13594F5u, 0x3285D17Du, 0x65F30780u, 0x98A0C710u, 0x2246DAAAu, 0x2ADAC208u, 0xCF50793Fu};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x158BFF82u, 0x215E4AC2u, 0x47DD56C2u, 0xB6D8CD4Cu, 0x45549E01u, 0x1DD98929u, 0x8AC65AF0u, 0xBE95D21Eu, 0x1EB9E9D2u, 0x11376EEAu, 0xC59CC555u, 0x207314B9u, 0xD16B72E8u, 0x990417A8u, 0x069CE018u, 0x370DBEB7u};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0x42D370DDu, 0x2B1B6319u, 0xEEC4005Bu, 0xC3822661u, 0x4E72C5D8u, 0xDC64C3D5u, 0x66CF0419u, 0xD9936C48u, 0x9A1BC560u, 0x0274569Bu, 0x14C708EDu, 0xA59519B0u, 0xBFAF9A12u, 0xF31C595Eu, 0x3BA00538u, 0xDC46E28Cu};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0xEDE9B873u, 0xA4788480u, 0x50676948u, 0x8068CEE0u, 0xA9E0D3DFu, 0x6F4FAC47u, 0xE3404696u, 0xEE9AFAD3u, 0x0F3F0EA3u, 0x5074901Cu, 0x91B79D27u, 0x7FE1A858u, 0xE264626Du, 0xA6880C52u, 0xA73F1903u, 0x3EF751DBu};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0x8CC8207Fu, 0x991EFD2Cu, 0xEDB1B172u, 0x0DD2241Du, 0xCDFB8522u, 0xC12B2621u, 0xEB10F416u, 0xBCB8BEFBu, 0xD6D4B6ECu, 0xA099E3BBu, 0x194C9FD5u, 0x06308F56u, 0x68104D8Au, 0xE0B3F364u, 0xF0BEB97Fu, 0xCFE07623u};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x99F3A574u, 0x211B66DCu, 0x0A9FBB54u, 0x22DFF903u, 0xEC6F36E1u, 0xC4CC9827u, 0x517A8F54u, 0x35C5E772u, 0xBF8F31F3u, 0xD1A82158u, 0xE96E59BCu, 0xBB1CC7FFu, 0x99186299u, 0x00DA88B1u, 0x4E6B1008u, 0xCDA6C3D7u};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0xDEBFD445u, 0x00F877BFu, 0x1CB3746Fu, 0xC8AB9714u, 0xBE654BA6u, 0x3F56D60Bu, 0x128B1DBBu, 0xBE80179Cu, 0x87D26CC1u, 0x9BC426B4u, 0xC2B4F3E1u, 0x42BCBF0Bu, 0xDC384BADu, 0xD2AE7B31u, 0x2EF90109u, 0xBF10EE8Bu};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0xE0545403u, 0xDE0C14F0u, 0xC885C68Fu, 0xD3CDF10Bu, 0x8F5F2998u, 0x16FE07BBu, 0x50C8A6C0u, 0x8D8FF6B6u, 0x47953279u, 0x3EBDBD44u, 0x8524198Au, 0x66571096u, 0x8BDEB833u, 0x2C5D74F4u, 0x891E45F4u, 0x48E25E4Bu};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x4FAEF350u, 0xD8E4F56Bu, 0xFC6BEA2Eu, 0x05FBD892u, 0xDAD004CEu, 0xB7428B6Cu, 0x2322F0C5u, 0x8303D8ECu, 0xC5FA248Du, 0xC39910F8u, 0xABA62E79u, 0x785191F0u, 0x75A2E314u, 0xCCC48B70u, 0x0871D250u, 0x4E7C35A0u};
static const uint32_t d36[16] __attribute__((aligned(16))) = {0x313C7A05u, 0xEDBA41EFu, 0xE7EC0B71u, 0x8034559Eu, 0x0D9F514Fu, 0xF69FAD84u, 0xB0C12CAFu, 0x167D6603u, 0x8DDECEB4u, 0xE11B9C31u, 0x2D08D842u, 0xBFA4A767u, 0xE3859979u, 0x09C46441u, 0x60FD6BABu, 0xFF002F8Fu};
static const uint32_t d37[16] __attribute__((aligned(16))) = {0xC0062D89u, 0xAE0B9D51u, 0x602D96FDu, 0x66427869u, 0xB2667E79u, 0x304F9584u, 0xFA50D9D2u, 0x65D920F3u, 0xCE555C5Cu, 0x684BB9D2u, 0x665BC14Bu, 0x6F7110C3u, 0x08E8B3FDu, 0x580003DFu, 0x6A2941F5u, 0x8C228281u};
static const uint32_t d38[16] __attribute__((aligned(16))) = {0x4BC7A439u, 0x544207E4u, 0x01EDAC6Bu, 0x61532E4Fu, 0xA7CA58B3u, 0xBF550542u, 0xE39AE568u, 0x08987B42u, 0x5691DF8Fu, 0xBBEADD9Eu, 0xA223200Au, 0x62BA3B96u, 0x3563EB3Cu, 0xD91A8D73u, 0xE24EA508u, 0x6B5E3EF7u};
static const uint32_t d39[16] __attribute__((aligned(16))) = {0xBC0F739Eu, 0xF32FA7F3u, 0x259C5EB0u, 0x02DDD608u, 0xAFA86992u, 0x15993C9Au, 0xFCE0D544u, 0xF7FA9B74u, 0x3AA7BFAEu, 0x8654B74Eu, 0x70E71272u, 0x81489D33u, 0x0822DF20u, 0xAB5B7351u, 0xB3D6405Fu, 0x0D4D0F0Au};
static const uint32_t d40[16] __attribute__((aligned(16))) = {0x9FFFC93Du, 0xFFFA0A3Fu, 0x2D79E9B6u, 0xFC25C131u, 0xE77867C4u, 0x4901D162u, 0x9843845Eu, 0xF513F49Au, 0x66C89F2Eu, 0x89F401C4u, 0xF0E9944Fu, 0xEA6A649Bu, 0xC2ADA8D9u, 0x03095F8Au, 0xC30238FCu, 0x7F231148u};
static const uint32_t d41[16] __attribute__((aligned(16))) = {0xA0B475EBu, 0xD54AF60Bu, 0x77C8B430u, 0xA9F75E34u, 0xFD318F9Du, 0x6F1FEADCu, 0xED8EAE30u, 0x1FF78C5Eu, 0x015B481Bu, 0x7F8D4BB6u, 0xA2D3E25Du, 0x1EEE0E75u, 0x9CF67CB5u, 0x12B4AFD6u, 0xE8865097u, 0x7238A99Fu};
static const uint32_t d42[16] __attribute__((aligned(16))) = {0x6B67E7AAu, 0x6E7B9C86u, 0x65BE3D5Fu, 0x13A04479u, 0xC65CDDABu, 0xC2627915u, 0x7CB8F763u, 0xBDFE3D64u, 0x9190B956u, 0x65E9593Fu, 0xB6878C35u, 0x1C67DCDAu, 0x6529491Cu, 0xD7FEE232u, 0x4BBB1DD6u, 0x8FC29339u};
static const uint32_t d43[16] __attribute__((aligned(16))) = {0x3702123Du, 0xE59A7C28u, 0xDF4E45CBu, 0x5F81C441u, 0x2E47B948u, 0x6A12286Du, 0x893BD031u, 0x05FBE233u, 0x1ED95C5Cu, 0xFB471650u, 0xD8BC53E4u, 0x5603D066u, 0x458DF0E5u, 0x713B2CD4u, 0xAE19B978u, 0x05656321u};
static const uint32_t d44[16] __attribute__((aligned(16))) = {0x66A98C13u, 0x90ED0049u, 0x4F81E98Cu, 0xBEAF30B6u, 0x235124CBu, 0x996FCA98u, 0x8B92CE66u, 0xC64B12ADu, 0xB26865E6u, 0x219ABCBEu, 0x6B14F717u, 0x8D826B2Au, 0x17AEEAF3u, 0x8787F877u, 0x475B21CCu, 0xB9BB9C1Eu};
static const uint32_t d45[16] __attribute__((aligned(16))) = {0xEA05AE54u, 0xE004F267u, 0x69DA0E63u, 0xB33DB2BDu, 0xD7D7092Cu, 0x98B136EAu, 0x1C9F5F3Eu, 0x7F1408E2u, 0x10C97C93u, 0x6BA0631Eu, 0x46AD3837u, 0xCF376EB5u, 0x92C80D5Du, 0x7647FB45u, 0x398768D3u, 0x3058820Fu};
static const uint32_t d46[16] __attribute__((aligned(16))) = {0x0B12F7C0u, 0x4BE04A91u, 0x28A5EBCBu, 0x58CE363Eu, 0x5A2A9D90u, 0xC19DB41Au, 0x5D46026Au, 0x998B4090u, 0x23FFFA10u, 0x2B51AAF6u, 0xFE9304F2u, 0x08083188u, 0x4309B671u, 0xC30251F2u, 0xFA009E7Bu, 0xD68F3CB8u};
static const uint32_t d47[16] __attribute__((aligned(16))) = {0xBCCAD21Du, 0x4561AEA2u, 0xBAC483E8u, 0xF79F92F5u, 0x2B906F45u, 0x7ACE8549u, 0x02F6F9DEu, 0x0CF6B9CBu, 0x5113B79Au, 0x1723FF89u, 0x1B60720Cu, 0x0342BF48u, 0x3AE9A11Du, 0xAAB7DB3Eu, 0x49194320u, 0xD205167Au};
static const uint32_t d48[16] __attribute__((aligned(16))) = {0xE09C1F81u, 0x7D9B1A97u, 0x8A550884u, 0x6C938884u, 0x81774803u, 0x7B1B3119u, 0xD464D7B2u, 0x71F1A771u, 0x8E3BFF3Du, 0x6123F206u, 0x5D3CD787u, 0x17A6867Du, 0xC5E57332u, 0x9173541Au, 0x86BEBDA5u, 0x72F1A85Cu};
static const uint32_t d49[16] __attribute__((aligned(16))) = {0xBEE3DF2Du, 0xDAB3A9ACu, 0x20AD1B8Eu, 0x6C175F10u, 0xACDDC31Du, 0xB7F14D62u, 0xBF5DBD25u, 0xECED47AEu, 0x60DD41DAu, 0xC95D5EF9u, 0xD385BA5Bu, 0x87FD6F39u, 0x26634A5Du, 0x6B2FAB17u, 0xA8C6889Cu, 0x63E0EFDDu};
static const uint32_t d50[16] __attribute__((aligned(16))) = {0xF4581650u, 0x616841D4u, 0x75220778u, 0x4BF7C10Du, 0x06916525u, 0x4E6D2F31u, 0xADD9BBC5u, 0xBA360C23u, 0x063BB3C5u, 0x78E4076Du, 0x1D10D7D6u, 0x5E96D598u, 0xB383DC85u, 0xA4A5D41Eu, 0x38782B89u, 0x7BF8DE95u};
static const uint32_t d51[16] __attribute__((aligned(16))) = {0x9A3A4859u, 0xC3959A3Cu, 0x9E6D8768u, 0x5437571Cu, 0xD16E751Bu, 0x18946A96u, 0xCBB9DC15u, 0xD2597338u, 0xC03FB26Au, 0x9B6A4694u, 0xDA204C6Fu, 0x7EC57A90u, 0x92824503u, 0x4E08B753u, 0x5D8B6CF4u, 0x0FAA066Eu};
static const uint32_t d52[16] __attribute__((aligned(16))) = {0x14BC1286u, 0x885F734Du, 0xC7B77147u, 0xC603C59Cu, 0x72B521D7u, 0x7337F522u, 0x30352E8Au, 0xD7BF6363u, 0xE8B234DFu, 0xA24D66D8u, 0x94048756u, 0xB08B69A2u, 0x9E314915u, 0xBD463042u, 0xAE8BFF15u, 0x9B7FF95Eu};
static const uint32_t d53[16] __attribute__((aligned(16))) = {0x2386E00Eu, 0x1156B0F5u, 0xC292F808u, 0x836919C7u, 0x34F8596Fu, 0xA5203DB3u, 0xD393EEA3u, 0x74A52782u, 0x5760A602u, 0x755A9A37u, 0xC6991199u, 0x43E713FDu, 0xC15BC58Bu, 0xEDEC7DBCu, 0x3FC89C32u, 0x3F2D585Bu};
static const uint32_t d54[16] __attribute__((aligned(16))) = {0xF744AE4Bu, 0x39B537D8u, 0x17834159u, 0x0780988Eu, 0xDD1D9534u, 0xC0BCD527u, 0xFBAF3218u, 0x2D43C9DDu, 0x96F8AE82u, 0xA768E079u, 0x67677704u, 0x3D3AD5C8u, 0x4BE5AEA6u, 0x58DC8C67u, 0x6C2617E8u, 0xE9B3F0B7u};
static const uint32_t d55[16] __attribute__((aligned(16))) = {0x7535E0B1u, 0xD3A71833u, 0xB66DF1B3u, 0x20492ECDu, 0x9D96FF05u, 0xB36F5B19u, 0x733C94EBu, 0x1BFC8D78u, 0x1A87C69Eu, 0xE4F4E09Cu, 0x2163B297u, 0x3F085B0Cu, 0xFC79FEA2u, 0xF95E1D40u, 0x6C55079Fu, 0xDE58D502u};
static const uint32_t d56[16] __attribute__((aligned(16))) = {0x32E468D3u, 0x74CD30D7u, 0x3FE9D3CDu, 0x42AB0DC5u, 0x5457C97Eu, 0x621043F8u, 0x95B648A0u, 0x8CF45147u, 0xA63A9DC1u, 0x66B381A0u, 0x8C9E89F7u, 0x89EF40A5u, 0xBAE9485Bu, 0xE5DD8205u, 0x35B13976u, 0x633C6742u};
static const uint32_t d57[16] __attribute__((aligned(16))) = {0xC60F0C19u, 0xAF2EF3D9u, 0x202A2C70u, 0x2DFBEAC6u, 0x043FE10Bu, 0x61E41AA7u, 0xE3FECF47u, 0x26AAD82Bu, 0xDF6D42B2u, 0xE39D3CD9u, 0x14323C41u, 0x3AA06E29u, 0xE3A25BB6u, 0x56985E88u, 0x76790EF4u, 0x06768337u};
static const uint32_t d58[16] __attribute__((aligned(16))) = {0x8524D61Du, 0x787CA56Bu, 0xFAA29306u, 0x9D18BB1Fu, 0x282064C2u, 0x4DC4E1CBu, 0x331DDDF4u, 0xD56715ACu, 0xA04FA80Bu, 0x1D574236u, 0xA9708DB6u, 0x9810597Au, 0x41BF4F7Fu, 0x3C48DF7Au, 0xFC60F9F0u, 0xCB0D7AE2u};
static const uint32_t d59[16] __attribute__((aligned(16))) = {0x0482F46Eu, 0xD13FBF8Bu, 0xC577CF94u, 0xC578734Cu, 0x4800797Du, 0x6A8C6D3Au, 0x67D7FCCAu, 0x0EF13732u, 0xBD9FF9B3u, 0x9A28574Cu, 0x8E743070u, 0xE1EEC275u, 0xF439DBD6u, 0x5C265A3Du, 0x5851959Eu, 0x85FCDFEFu};
static const uint32_t d60[16] __attribute__((aligned(16))) = {0x8431B9CFu, 0x74ADE103u, 0xE362957Bu, 0x78F5FA1Au, 0xD89DB2BBu, 0xCABD9FF9u, 0x260EDE82u, 0x6873C2DBu, 0x3875A1D1u, 0x36823A44u, 0xFEC4311Cu, 0x5FA59E9Bu, 0x145EE779u, 0x30F6C8DBu, 0x388F4031u, 0x4A05AD5Cu};
static const uint32_t d61[16] __attribute__((aligned(16))) = {0xE305B411u, 0xAF02650Fu, 0xA6705EB4u, 0x8C2278BCu, 0xBB539112u, 0xB1F1EF6Cu, 0x418ABE2Fu, 0x27D53D2Fu, 0xB13662ACu, 0xA1C2BBC6u, 0x3E78FB8Cu, 0x6F9CAC13u, 0x5F5624A2u, 0x10BA0CF7u, 0x2392D1FDu, 0x2FC6E922u};
static const uint32_t d62[16] __attribute__((aligned(16))) = {0x8284670Du, 0x1E34FF9Fu, 0x4FC7F03Fu, 0x0761E13Au, 0x15841806u, 0x9278634Bu, 0xF4BF71BBu, 0x627E16C1u, 0x1028B8D0u, 0x145969BDu, 0x1D5FBAA9u, 0xF06FD353u, 0x4A9676BFu, 0x40DE0CD7u, 0xD2DAFA37u, 0xCD0C5110u};
static const uint32_t d63[16] __attribute__((aligned(16))) = {0x8723CF37u, 0x3BB065CCu, 0xD25B0C22u, 0x8BE166DBu, 0x264A053Du, 0xAE8A6B3Eu, 0x56C19841u, 0x160E7D79u, 0x7DE84C98u, 0xFCB0FEB8u, 0xEDBA7E26u, 0x13968881u, 0x2F4DBB08u, 0xC36DF182u, 0xD6AE5650u, 0xD24277CCu};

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
      __asm__ volatile("mcslideup.w tr1, tr0, 1" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mcslideup.w acc1, acc0, 2" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mcslideup.w tr3, tr2, 3" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mcslideup.w acc2, acc3, 0" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mcslideup.w tr2, tr2, 1" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mcslideup.w acc2, acc3, 1" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mcslideup.w tr0, tr1, 5" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile(".word 0x8c8a08ab  # mcslideup.w tr1, acc0, 1  [phai bi tu choi]" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    return 0;
}
