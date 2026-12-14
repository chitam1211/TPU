/* =============================================================================
 * Test C lenh : mrslidedown
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mrslidedown md, ms1, imm3
 * Ngu nghia   : md[i][:] = ms1[i+imm][:] neu i+imm < 4, nguoc lai 0
 *               chi dung 2 bit thap cua imm3; md, ms1 cung loai
 * Danh sach case:
 *   01 [normal] dich 1 hang: tr1 <- tr0
 *   02 [normal] dich 2 hang: acc1 <- acc0
 *   03 [normal] dich 3 hang: tr3 <- tr2
 *   04 [edge  ] imm = 0: md = ms1
 *   05 [edge  ] md = ms1 (tr2 dich tai cho 1 hang)
 *   06 [edge  ] tile M=N=K=1 khong anh huong: acc2 <- acc3, imm = 1
 *   07 [edge  ] imm = 5 -> 2 bit thap -> dich 1 hang
 *   08 [edge  ] md la tile, ms1 la acc (khac loai) -> encoding khong hop le, phai bi bo qua
 * Ghi chu     : Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

__asm__(".include \"matrix_insn.inc\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */
uint32_t ct_out[1025] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x021E13AEu, 0xDEFCF654u, 0x64B3F5FCu, 0x5B3AE592u, 0xAD44D802u, 0x18FFB964u, 0x63703E37u, 0x1F7A7D40u, 0xBFF87D00u, 0x4BD8ADC9u, 0xB59572BEu, 0x9FE70033u, 0xAB714386u, 0xFD697956u, 0xDEB41910u, 0xE4CB0170u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x17C62ABAu, 0x928B57CDu, 0x33BA256Cu, 0x4C9BD085u, 0xACAB62DEu, 0x0A8DC583u, 0x9CCDDCC2u, 0xD399C8DAu, 0x281BC549u, 0x42DF4741u, 0xA800662Eu, 0x97F73146u, 0xC5032A61u, 0x2BA85800u, 0x86070DA7u, 0xA6D65410u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xA456A83Bu, 0xAE726C0Du, 0xA057349Au, 0xF62F6171u, 0x3DC69908u, 0xA616F1A6u, 0x49D900E6u, 0x182EA562u, 0x3260E26Au, 0xE9DD5FD1u, 0xA050B265u, 0x2A33719Bu, 0x533AFE39u, 0xE67D26E8u, 0x9874CFD1u, 0x2B53FD40u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x76EF9736u, 0xD3EA4736u, 0x481C048Cu, 0x9477DCD9u, 0xE64E4C83u, 0x87AF466Eu, 0xC37A2C01u, 0x84EC8113u, 0x337C0910u, 0xE0DBC1B1u, 0x3254D42Au, 0x57A3F7E1u, 0x8BC7BBC4u, 0xDE96DC27u, 0x1838D487u, 0x36ABC694u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x05ABD17Du, 0xB9FBB232u, 0xD354083Du, 0x61A9E50Bu, 0x7BA73F8Bu, 0x11EE0C2Du, 0x8BDA2007u, 0x88BD605Eu, 0x49B54CE2u, 0x43476F19u, 0xDEF0B3D4u, 0x71AE7983u, 0xFA272B76u, 0xEA390BB7u, 0x9CD463F4u, 0x9AEF2424u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x26B67A01u, 0xD4D42EF6u, 0xB02ED550u, 0x80F03BB9u, 0x2C9878A5u, 0x1A9A94C6u, 0xE29B256Eu, 0xC12873CAu, 0x28B73097u, 0x1422CA63u, 0x65AD51B1u, 0x7C4D4816u, 0xA8AB56C4u, 0x069BE3F4u, 0x189B5A06u, 0xF6B5967Du};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x14DF8FBDu, 0x9D7322CAu, 0x177346F2u, 0x57BFEE2Bu, 0xBC43E816u, 0x30F5CC1Du, 0x405CC1A6u, 0xD79519E5u, 0x3845B492u, 0x737F897Du, 0x6DD0A6BAu, 0xC3693D6Fu, 0x02312AFBu, 0x3139F49Au, 0x24239712u, 0xF2989E7Bu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x613FF646u, 0x27DD87BFu, 0x8FE548F4u, 0xF41CF5FAu, 0xBC5CE740u, 0xFA92DAB1u, 0xC1D5A52Du, 0x2BBD86F3u, 0x6DF77196u, 0xD0FC0530u, 0xE0FF7BDFu, 0x56E95620u, 0x2B67302Eu, 0x2AB8278Du, 0x89C7346Au, 0xDD966D67u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7A644754u, 0xB366ADCFu, 0x68FAC279u, 0x11584649u, 0x1D11864Bu, 0x34E3DB62u, 0xDDF917A3u, 0xB9B73FF9u, 0xD315A32Eu, 0x20BCEBF5u, 0xF29662A7u, 0xD08A0E2Eu, 0x7E864EB7u, 0x78F1BFFEu, 0x0640C315u, 0xF0513123u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x6CD7310Bu, 0x9F01BE44u, 0x898A133Du, 0xDBC1A245u, 0x6AEA21D0u, 0x395AA5F5u, 0x12AB6222u, 0x97C84016u, 0x42C23AF7u, 0xD3F5B243u, 0x199412E3u, 0x10C3F2A9u, 0xA815F2CBu, 0x822DD781u, 0x886EB44Fu, 0xB1D5A963u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xA1516CA9u, 0x2FF13B28u, 0x45AADD62u, 0xF6BC3326u, 0x60F3525Fu, 0x702CCD64u, 0x68D9685Cu, 0x6F267B90u, 0xA9368A3Au, 0xE8837435u, 0x96A25F38u, 0x401F109Cu, 0x7B9945B4u, 0x42B12D24u, 0x3C31D9C8u, 0xFC5CFBE6u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x77D4F9BDu, 0xA71B7C5Eu, 0xE4A77107u, 0xC1447724u, 0x906362DDu, 0x51E6469Fu, 0xFD1611AFu, 0xEA0D3FEBu, 0x794A22C1u, 0x13AFAF4Fu, 0x296C245Fu, 0x79D60C3Au, 0xBBD1762Cu, 0xE30C78F9u, 0xEDD85376u, 0x014A6533u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xF7B43D1Eu, 0xB7C15F7Cu, 0xB0DAA8F2u, 0xCA57B489u, 0x13784611u, 0x53A38E4Cu, 0x6AFE879Au, 0xD161323Du, 0x30815D45u, 0xDC1BB18Fu, 0xFB460E74u, 0x6372D7B6u, 0x8EB79F71u, 0xE6B92798u, 0x36B94707u, 0xC8365AE1u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x19B87DBEu, 0x69BD4EBFu, 0xFD811373u, 0xB507B6ADu, 0xCFD0FDD0u, 0x34D47E02u, 0xC64E015Du, 0xE3CE76FCu, 0xDF046DA0u, 0x9D3E79CBu, 0xC0281DFCu, 0xB10C2EE1u, 0xAB92471Cu, 0xC08EB959u, 0x588AC8D3u, 0x0FFCCED2u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x84CEE2ECu, 0x216761C2u, 0xCA2BCAE3u, 0x1616BDAAu, 0x535EF10Bu, 0xDF2D4D8Fu, 0xFE8EB9DDu, 0xC2ABDC79u, 0x294D1465u, 0x9E16268Cu, 0x17CB5031u, 0x06AD8B64u, 0xBF49E5D1u, 0xA85786BAu, 0x1034EDA5u, 0xAB438D14u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xCB33DA72u, 0xE89AF113u, 0xCA0C86D8u, 0x99F0FBCBu, 0xAA51A89Au, 0xC3EC626Au, 0x331E8C26u, 0x998E974Bu, 0x7BF65267u, 0x31E5A827u, 0x0D7740B0u, 0x6F83703Cu, 0xAC861430u, 0x865388B3u, 0x91E9E0B2u, 0x5D475D8Du};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x045603CBu, 0xE8BDFEBEu, 0x32602534u, 0x9805C3B9u, 0x8642F19Bu, 0x18FBA83Du, 0xACA34A66u, 0x5A6642B0u, 0x199C7BC5u, 0x60897D28u, 0x2750A023u, 0x4427A6ADu, 0xA71F7240u, 0xF8E46B89u, 0xE61DDBD9u, 0x160AFB02u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xBFFA129Fu, 0xEDEB33DBu, 0xC6F17FA6u, 0xBCEAA5E4u, 0x0BD3529Du, 0x361C24EEu, 0xAF125A8Bu, 0x0E7C5579u, 0xE1DAF52Au, 0x89CCDD9Au, 0x3A03D6F5u, 0x3495AC50u, 0x06DCA5F2u, 0x7A9DE6CAu, 0x5E6B2015u, 0x2C8805F5u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x38C68B4Cu, 0xFE32EC77u, 0xD84FC78Eu, 0x2E5D2046u, 0x12A8CE28u, 0x70D216A9u, 0x00653A9Fu, 0x6E3520A7u, 0xDDCA0A53u, 0xCC849E75u, 0x085EA728u, 0xB591992Eu, 0x9A22FC1Bu, 0x5AD48053u, 0x40CF43EBu, 0x5A8C8EF4u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xC67B9694u, 0xF2050D83u, 0xABF81406u, 0x28BC696Eu, 0x95B2123Fu, 0x3AE7832Cu, 0x000C788Cu, 0xD9BC8811u, 0x19662E9Au, 0xBD1AE4FAu, 0x290AC4AFu, 0xDD43A8ABu, 0xA7922A0Cu, 0x3A1CF57Bu, 0xA9AAAEE9u, 0x10A54BAFu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x72A47818u, 0x47069BC6u, 0x8AD21386u, 0xE445BEC1u, 0x8A91FFC8u, 0xB3B191B2u, 0x1DBF2789u, 0xA37DD9DDu, 0x58D274F8u, 0x6BBE72DEu, 0x4F7121BDu, 0xEEEFF20Du, 0xC3948786u, 0x8FBE114Du, 0xA7BCAD01u, 0x6E16E1DFu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x14A4DA55u, 0x56962A63u, 0x7EEE1584u, 0x6F8CD1C0u, 0x78F22F1Du, 0xE3A15FB9u, 0x457754B3u, 0xE8232AACu, 0x1923A507u, 0x6A55BAD3u, 0x723D62A4u, 0xF891A00Cu, 0x7BCD01E7u, 0x75778B3Du, 0x3B9F4BCCu, 0xD71EE54Cu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x07DE42BFu, 0x776643E6u, 0x07E1ABA9u, 0xA9482C3Eu, 0xEB3879C9u, 0x7639B7A5u, 0xC1BA1FCEu, 0xAB97E026u, 0x177C1580u, 0xDD54A6BEu, 0x14922C94u, 0x42C1DE04u, 0x7F92960Bu, 0x4C147273u, 0xD65D9B0Au, 0x0A7C9610u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x8E928B16u, 0xE04C05C1u, 0xFB8B713Du, 0x06422695u, 0x71273921u, 0x959D1FADu, 0x82A9F65Du, 0xE932D82Au, 0x30B93B73u, 0x1930283Cu, 0xB7349954u, 0x38803008u, 0x0F8F1F0Au, 0x3C8D3DE1u, 0x16978A43u, 0x1094A5ABu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x1322B273u, 0x271D6B33u, 0x6D7EC84Au, 0x7375C101u, 0x6271E7E9u, 0x12C5C6ADu, 0xDBC9A3A9u, 0x155D444Au, 0x2E814609u, 0x650DF8E1u, 0x208B0072u, 0x28E12960u, 0x076D492Du, 0x3938AE92u, 0x2F50ADACu, 0xB77EB41Eu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x28D45256u, 0x3E6B2617u, 0xC62305B1u, 0xB4DEC254u, 0x42C9F389u, 0x19A7E86Eu, 0xE4199746u, 0xC27229FBu, 0x9FF0F0ECu, 0x05C6C827u, 0x5AEA3338u, 0xA3FFD134u, 0x9E0EFDFEu, 0xD6AB52CAu, 0xE78F4B84u, 0x8EB8F9B7u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x889C89FCu, 0x246E7651u, 0xADA1347Cu, 0x1B7C16A6u, 0x506EF5D2u, 0x40A253FFu, 0xD602EBC5u, 0x0A66E3B2u, 0x4B849698u, 0x8A4DAACFu, 0xF41040FEu, 0x43DE0380u, 0xEB5013F8u, 0x811BF0DDu, 0x802332E5u, 0x50D322D5u};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0xB9481499u, 0xF517E039u, 0x87CEE147u, 0xBE7083EBu, 0x96453AC9u, 0x0A135BF8u, 0xAE417DC5u, 0x93D7B1C2u, 0x1E9A9717u, 0x312E269Bu, 0xEB64F984u, 0xC2C9708Du, 0x80E831C8u, 0x8F993C85u, 0xCF1E0A8Bu, 0xA760D918u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x454299C9u, 0x629EBDCFu, 0x7CBF2C7Bu, 0x29821C25u, 0x3428486Au, 0xA8B3EE92u, 0x231176CEu, 0xECE0CF1Bu, 0x406F2130u, 0xC7FC74D5u, 0x57C9152Cu, 0x740E8F76u, 0xC8A5489Bu, 0xB8D0D113u, 0xEC5224A1u, 0xB4225C92u};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0x970AFE8Bu, 0xF3F662F4u, 0x4902F056u, 0x1869CBFCu, 0xEC4FDE0Eu, 0xD925CAA5u, 0xFBEF78FDu, 0x0448D5CCu, 0x92BCFBD4u, 0x4CBB8524u, 0x2B59B86Cu, 0x88C7A465u, 0x7F61F2CEu, 0xBD86F447u, 0x70943591u, 0x19AE0835u};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0xE005B8F1u, 0x4F1ADA7Au, 0xF144FA61u, 0xE4F99CE6u, 0x2310432Du, 0xEA4579BCu, 0xBB81471Fu, 0x393416E9u, 0x7205B2DCu, 0x994CF58Du, 0x5ED5A902u, 0xA7322DE5u, 0xE2E8D3DAu, 0x1F0C67C1u, 0x6C33D817u, 0x1E602BB0u};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0xFCAF9696u, 0x294A3B9Eu, 0xB4ED8E03u, 0xA5EF6B48u, 0x23C3D8DAu, 0xC0814C64u, 0x4A5DD2EEu, 0x4DE00F4Du, 0xC89A16BFu, 0xF0377969u, 0xCE8D4297u, 0x55297ADFu, 0xF02FC803u, 0xF8E071C4u, 0x1C99273Au, 0xA8F520BCu};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0xE2781E41u, 0xA5A76BD1u, 0x32AB06DEu, 0xEFF38FCFu, 0xEE1B71DEu, 0x98794985u, 0x17286E09u, 0x1EB17845u, 0x120DEA08u, 0xF3A5DF60u, 0x312DC668u, 0xE86D14DDu, 0x11743E6Eu, 0xEC44A512u, 0xDFECF820u, 0x01854352u};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0x446003ADu, 0x41947E90u, 0x43C36CB5u, 0x3C13BD31u, 0x291D378Eu, 0xB0DA2DECu, 0xE42C2DE6u, 0x418FB85Fu, 0x3BB39D8Bu, 0x6D90AAE5u, 0xB162EAD8u, 0x9118C127u, 0x04C714B6u, 0xA90E2366u, 0x794A20C2u, 0xE38E3E63u};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x2E388F7Cu, 0x333C53F7u, 0x6EC484FBu, 0x0E53FBC8u, 0x0CA3C61Au, 0xFE34A631u, 0x01C8ED28u, 0x3536880Fu, 0x17CADFF3u, 0x0C99CEB6u, 0xD7E2EB27u, 0x2D786863u, 0x3D55B616u, 0xD8F5D05Cu, 0x734436B4u, 0xB116FF29u};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x4FD85D26u, 0xAB5B6AC9u, 0x32984EB7u, 0x7DC1CFF6u, 0x7D035CADu, 0x9F064317u, 0x4B91AB49u, 0x3D8D6FE9u, 0x35B2CCC3u, 0xFA2CF043u, 0x2EB16BF6u, 0x7546D809u, 0x45D442F1u, 0x72EC3F84u, 0xC4677610u, 0xD5078E94u};
static const uint32_t d36[16] __attribute__((aligned(16))) = {0xF830DA51u, 0xE0534000u, 0x364017EBu, 0x0B32BD49u, 0x84E72B9Du, 0xA9AA6BDAu, 0x01BD3111u, 0x8709DABAu, 0x0A5DD5CFu, 0x31ADC7EAu, 0x632E2926u, 0x81E1F6BDu, 0x74A658A9u, 0xD0D0F04Fu, 0xEEE6A11Au, 0x6EBF7ACBu};
static const uint32_t d37[16] __attribute__((aligned(16))) = {0xB8D86A51u, 0x5838537Eu, 0xCD4C51ADu, 0x956E4DCEu, 0xBC538B39u, 0x7BA6BFDCu, 0x4E494980u, 0xDEF5563Du, 0xFA51441Au, 0x7EF0B533u, 0x1969349Cu, 0x98D262A8u, 0x3E89D926u, 0x27D3CCF1u, 0xFF680369u, 0x7ADD9025u};
static const uint32_t d38[16] __attribute__((aligned(16))) = {0xF077DD0Eu, 0xB0CE8C2Cu, 0xB570D727u, 0x1581D8A9u, 0xD9173F8Cu, 0xE1C58401u, 0x8DFA411Cu, 0x96852D8Au, 0xBBAF7B82u, 0xB979CFECu, 0x36182213u, 0x042C64BAu, 0x6685755Cu, 0x5DDDF0C8u, 0x089F8166u, 0xDE65CBF2u};
static const uint32_t d39[16] __attribute__((aligned(16))) = {0x50895982u, 0x1A8F62B3u, 0x295EBF38u, 0x1B1253CEu, 0xFF7D6876u, 0x4A6CF85Eu, 0xDF1B1523u, 0x4050E7D0u, 0x7AAB17BBu, 0xAD3AAB6Au, 0x2971F05Eu, 0x28163D38u, 0xC6F48FA4u, 0x5608FF57u, 0x0050757Eu, 0x9AA04EF9u};
static const uint32_t d40[16] __attribute__((aligned(16))) = {0x96B057F2u, 0x81A0264Eu, 0x482D6103u, 0xB5665F78u, 0x5418C1DCu, 0xD3D18A58u, 0x5410232Au, 0xBE80580Eu, 0x1C2892A6u, 0x2AC62E2Au, 0x39EEBC84u, 0x889F438Eu, 0xAA666679u, 0x474F26F3u, 0x68067EE4u, 0x710DE931u};
static const uint32_t d41[16] __attribute__((aligned(16))) = {0x9A0144DAu, 0x17E39892u, 0xA22A8C96u, 0xF91F73F0u, 0xB6F6B410u, 0xE51E54BBu, 0xAC407BDAu, 0x60A499C1u, 0x079C83C8u, 0x5FC8E596u, 0x7F0152BCu, 0x4E4F3ED0u, 0x00D00DD6u, 0xA8C239C2u, 0xABE5F40Cu, 0x3C14DAF1u};
static const uint32_t d42[16] __attribute__((aligned(16))) = {0x13CD5376u, 0x3B703C15u, 0x654FB138u, 0x236E2B83u, 0x0AF05556u, 0x57E53D02u, 0xCD43A848u, 0x3D68CC54u, 0xE10541FCu, 0x296415CCu, 0x2406F92Fu, 0x49A457D1u, 0x807D7074u, 0x1AC56F6Bu, 0x2333E7EFu, 0x66027BB0u};
static const uint32_t d43[16] __attribute__((aligned(16))) = {0x78863E20u, 0x7A5DF21Fu, 0x73DCEB9Du, 0xC919213Eu, 0xA3C66753u, 0xF8D41452u, 0xB9ACABBCu, 0x3179928Du, 0xF5BBDB2Fu, 0x3128C531u, 0xA2A863C9u, 0xD14A3C16u, 0x6A2CAD14u, 0x469C4474u, 0xFBC2E962u, 0x7E047708u};
static const uint32_t d44[16] __attribute__((aligned(16))) = {0xF986B866u, 0xDB6D1702u, 0xBEFD6D63u, 0x9E31DE7Du, 0x08FF9AB3u, 0x3CB337F8u, 0x58DA2767u, 0xA8B5D019u, 0x9ABE7AF7u, 0xC031C91Eu, 0x621BCAE0u, 0xE4B31086u, 0xCEF505CAu, 0xBF95E20Bu, 0x6A7EBF5Eu, 0x95C2FE9Cu};
static const uint32_t d45[16] __attribute__((aligned(16))) = {0xB340AB99u, 0x3ECCF1F6u, 0x95348587u, 0xBCE8F1CDu, 0xC8973EB0u, 0x1B48543Bu, 0x3CB00E56u, 0x31A301C3u, 0x1AE6D8ACu, 0xE471034Bu, 0x8B73F573u, 0x88D5AE57u, 0x6BA496E7u, 0x22ED674Bu, 0x3D6824E1u, 0xDF121488u};
static const uint32_t d46[16] __attribute__((aligned(16))) = {0xB424B5D1u, 0xCCF712AEu, 0xA7738F2Au, 0x8AA680D4u, 0x78DCDE8Cu, 0x54F254ADu, 0x859D8313u, 0x4B12F529u, 0x085E14CBu, 0xDAF7848Eu, 0xC4A18B8Cu, 0xC5595F66u, 0x8FABBE32u, 0x61127DAAu, 0xEEEBEDB4u, 0x137D434Au};
static const uint32_t d47[16] __attribute__((aligned(16))) = {0xFC8D7162u, 0x1CE54048u, 0x8C6464E5u, 0x150E63F8u, 0xAC866F30u, 0x168D2981u, 0xABE2A04Eu, 0x38DFA0CBu, 0x7A57CF6Bu, 0xF122D26Du, 0xDBDE5784u, 0xB525D325u, 0x35B81C8Eu, 0x18CC75F8u, 0x26F8D2CDu, 0x2B6B87C2u};
static const uint32_t d48[16] __attribute__((aligned(16))) = {0xD59D9180u, 0xA0C5AE87u, 0xF6FC296Cu, 0x2D87CAA6u, 0x865363BDu, 0x12AEDDECu, 0xF19E8FC9u, 0x028E343Bu, 0x539B6385u, 0xA4EC3AEBu, 0x9E548892u, 0x888325C6u, 0x35F77BE8u, 0xF2EF6907u, 0xB8601F67u, 0x8E5FF0A3u};
static const uint32_t d49[16] __attribute__((aligned(16))) = {0x8B3869C5u, 0xF9BCA747u, 0x67FD18DEu, 0x4AFC14D7u, 0x93BBA0CFu, 0xFB330821u, 0xA6492831u, 0x92F2DFE3u, 0x7CC8F9AEu, 0x096EA2BEu, 0x896EC65Cu, 0x09B7EFA2u, 0xE14E085Fu, 0xC43F5E7Eu, 0x6AEB7493u, 0xC091D4CDu};
static const uint32_t d50[16] __attribute__((aligned(16))) = {0x385A36ACu, 0x5F70280Bu, 0xD8A0D307u, 0xD22FB7BDu, 0x91494CB5u, 0x1F313242u, 0x523471BCu, 0xB3AC3CC6u, 0x58EEEB59u, 0x4F0034BCu, 0xE53BFAD1u, 0x350C973Eu, 0xD277D381u, 0x5ED8125Bu, 0xA5CCB546u, 0xD2186DBFu};
static const uint32_t d51[16] __attribute__((aligned(16))) = {0x94117939u, 0x3C1AE6C7u, 0xA7A65BCAu, 0x1482A4A9u, 0xE47A983Cu, 0x741F8D62u, 0xE7C7EB16u, 0xE28D9835u, 0x062B63BBu, 0x00D49E7Cu, 0x45B64FD8u, 0xE89DABC7u, 0x767CE0C2u, 0x389044BFu, 0xBF6A6630u, 0x55738A30u};
static const uint32_t d52[16] __attribute__((aligned(16))) = {0x26BE878Bu, 0x0EFE8DC5u, 0x59C52C15u, 0x50AC9B2Au, 0x05E9F53Eu, 0x12A6D735u, 0x9932280Bu, 0x2A97161Cu, 0x2FF9B9CCu, 0xDE993EBFu, 0x61ECECC8u, 0x4AC80D27u, 0x8C470FD7u, 0xE95CB3B3u, 0x5866A937u, 0xA2A0A533u};
static const uint32_t d53[16] __attribute__((aligned(16))) = {0xB2983B14u, 0x3B2049FDu, 0x1C9D8E9Bu, 0x4DA35926u, 0xDB952B9Eu, 0x5CF4FCEDu, 0x010662ABu, 0xFB94EBD7u, 0x9B607990u, 0xD6913829u, 0xA6D2DF9Eu, 0x1CF21EA5u, 0x76DA4205u, 0x0E61E54Eu, 0x5D2E8294u, 0x2BAA6D2Cu};
static const uint32_t d54[16] __attribute__((aligned(16))) = {0x11EAE675u, 0xDDB5F9A3u, 0xE10F7309u, 0x68667D89u, 0xC9FDCC18u, 0x082A2932u, 0x13016675u, 0x409A1378u, 0x63D1B4BEu, 0x928D3F72u, 0x2BEEBDBBu, 0x62F5F6D9u, 0x6C8B57A3u, 0xEE125B1Fu, 0x430C344Du, 0xE2B840A1u};
static const uint32_t d55[16] __attribute__((aligned(16))) = {0xF60DECABu, 0xA592E51Eu, 0x2B9CB400u, 0x9AC00C2Fu, 0xBAFB915Cu, 0x81AA6551u, 0x54A45ACAu, 0x5452DAE8u, 0x6E028479u, 0xDEAF6E5Au, 0x41B9F61Du, 0x0A77B9F8u, 0xD0968099u, 0x587ABFCDu, 0xCCC04133u, 0x5228AAD1u};
static const uint32_t d56[16] __attribute__((aligned(16))) = {0x1F9D9805u, 0xCEC34EC8u, 0x90295458u, 0x5FACD01Au, 0xC16C6E66u, 0x3F983BA3u, 0xBB311F67u, 0x92AA40EEu, 0xE011374Bu, 0x4FE5599Bu, 0x7880A59Du, 0x755A0789u, 0x0709DB21u, 0x9C4DD873u, 0xB810AC5Eu, 0x20AB67BFu};
static const uint32_t d57[16] __attribute__((aligned(16))) = {0x0E005F67u, 0xCF16B421u, 0x910287D8u, 0xF6985866u, 0x0093ECA2u, 0x07029F20u, 0xA9D63951u, 0x4826FE32u, 0x4626ED0Du, 0x037EBA57u, 0xECD16F42u, 0x47EB4B7Bu, 0xD51B8ECEu, 0x7C638997u, 0xB67B5C31u, 0x0866F3CAu};
static const uint32_t d58[16] __attribute__((aligned(16))) = {0x94D6A8E7u, 0x109F2580u, 0xE7C5C5D1u, 0x691C2660u, 0xA0918A77u, 0x89178857u, 0x0D1F6D40u, 0x84A6BD04u, 0x00B13026u, 0x7A5384BAu, 0xECDA523Fu, 0x0C58F3F3u, 0xF830C7E0u, 0x600688E6u, 0xCC82DCC9u, 0xBE9327CBu};
static const uint32_t d59[16] __attribute__((aligned(16))) = {0x1CE5AE14u, 0xAF4C0F42u, 0x48FC7E3Bu, 0xF4ACD89Du, 0x7DE4BF5Au, 0x3085D051u, 0xBEB19C13u, 0xB55721A6u, 0x741157B5u, 0xCB1892CCu, 0x4A8C431Au, 0xE4CB111Fu, 0x46C9CF7Du, 0xFE634689u, 0x14BF35A9u, 0xA05643ECu};
static const uint32_t d60[16] __attribute__((aligned(16))) = {0x3F550E46u, 0x2B5FDCFAu, 0x38BE60B2u, 0x30CDE43Bu, 0x35B43E5Fu, 0x7B29634Bu, 0x1491D342u, 0xEF2B8E5Fu, 0x8A2E77F0u, 0xE3C90D53u, 0x49E7E7C9u, 0x83B7FCBBu, 0x437BA494u, 0xD7319074u, 0xAE062D34u, 0x18433F25u};
static const uint32_t d61[16] __attribute__((aligned(16))) = {0xE7F98B86u, 0xC4BAD301u, 0xA047A0FBu, 0x05C7DA3Au, 0xEB838044u, 0x91031C6Cu, 0xB2886AF1u, 0xF96547A7u, 0xEAF0D3E2u, 0x181DF469u, 0x722FAD64u, 0x45CA08F2u, 0x22758B83u, 0x7DF7AC00u, 0xCAC55213u, 0x6B2773F0u};
static const uint32_t d62[16] __attribute__((aligned(16))) = {0x700BD0E9u, 0xC955CE40u, 0x14DBFAECu, 0xCB865CB2u, 0xBF79048Du, 0x3BFDEC97u, 0x0BEFAB8Fu, 0x4385696Fu, 0x21A70F5Fu, 0xF208D120u, 0x685BECD3u, 0x35693944u, 0x514D7B2Bu, 0xEBCC2B87u, 0xC20FD36Bu, 0xE3AA19E2u};
static const uint32_t d63[16] __attribute__((aligned(16))) = {0x1CD30BBBu, 0xAD7A16EBu, 0xB47DB08Cu, 0xE3B82456u, 0x0C7CAB70u, 0x716DA317u, 0xE057FBB3u, 0x5C5EA8EBu, 0x1E627C6Du, 0x811D6485u, 0x0B19E97Cu, 0xDB869CCFu, 0x3E701F5Eu, 0x757D632Du, 0x3E82FECFu, 0x43F9E14Au};

int main(void)
{
    /* ---- CASE 01 [normal] dich 1 hang: tr1 <- tr0 ---- */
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
      __asm__ volatile("mrslidedown tr1, tr0, 1" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] dich 2 hang: acc1 <- acc0 ---- */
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
      __asm__ volatile("mrslidedown acc1, acc0, 2" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] dich 3 hang: tr3 <- tr2 ---- */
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
      __asm__ volatile("mrslidedown tr3, tr2, 3" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mrslidedown acc2, acc3, 0" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] md = ms1 (tr2 dich tai cho 1 hang) ---- */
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
      __asm__ volatile("mrslidedown tr2, tr2, 1" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mrslidedown acc2, acc3, 1" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] imm = 5 -> 2 bit thap -> dich 1 hang ---- */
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
      __asm__ volatile("mrslidedown tr0, tr1, 5" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile(".word 0x5c8200ab  # mrslidedown tr1, acc0, 1  [phai bi tu choi]" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    return 0;
}
