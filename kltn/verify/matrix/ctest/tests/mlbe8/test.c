/* =============================================================================
 * Test C lenh : mlbe8
 * Nhom lenh   : Load/Store tile (load, ma tran B, e8)
 * Cu phap     : mlbe8 md, (rs1), rs2
 * Ngu nghia   : reg[r][...] <- mem[base + r*stride ...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = N, so cot = K (e8), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: N=4, K=16, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: N=3, K=8, base=+0x340, stride=24
 *   04 [edge  ] K=5: hang co 1 word day + 1 byte le
 *   05 [edge  ] K=3: chi 3 byte dau moi hang
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] N = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] K = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han N=9, K=20 -> illegal, khong truyen du lieu
 *   11 [edge  ] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen
 *   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : Vung nho 2 KB: ct_src (du lieu ngau nhien, hang so).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1537] __attribute__((aligned(16)));
static const uint32_t ct_src[512] __attribute__((aligned(16))) = {
    0xDCDCB111u, 0x0FF0E5AEu, 0xA07535E7u, 0xC3ECDBC4u, 0xCED7477Au, 0x7FF8B332u, 0x054FD287u, 0xC9564060u,
    0xCCC61E3Bu, 0x1A5958FAu, 0x57D9499Bu, 0x7E013AABu, 0x5DDCEAAAu, 0x578A460Cu, 0x4298FA53u, 0x28333A1Fu,
    0x28C09DFCu, 0xE0A84092u, 0x01E9E83Cu, 0x998DDF2Eu, 0x69F5A88Cu, 0x9CA4D608u, 0x9940E2B8u, 0x69A500A2u,
    0x212D69AFu, 0x4F63E0F6u, 0xC1BD878Au, 0xB7A3564Fu, 0x6F4EDE86u, 0x84B57D15u, 0x067AB2CEu, 0x02603FABu,
    0x11CD3FFFu, 0x364B17D2u, 0xBDCC1F62u, 0xD0BA5B2Cu, 0xDCEB88F5u, 0xF1C983CFu, 0x57B3F739u, 0x507BFD5Bu,
    0x321221F5u, 0x42756381u, 0xA80D68DDu, 0xF699C8ABu, 0x9E9C3576u, 0x7250F321u, 0x3DAD92E4u, 0xF62D17FEu,
    0xD96EF014u, 0x88530CA1u, 0x6EFCC911u, 0xCC564E75u, 0x7F9E7CE5u, 0xCCDA1D74u, 0x7AEC3038u, 0xB20E0E18u,
    0xBE016E49u, 0xFB3A62D6u, 0x6E14055Bu, 0x68A7A193u, 0xB0FFFB76u, 0xF3B223DBu, 0x38997B70u, 0xEF52FC3Bu,
    0x62C54F03u, 0x797F53EBu, 0xC2C13CCFu, 0xA7BDE387u, 0xE66040DCu, 0xE089D84Au, 0xB61A8368u, 0x041FE67Cu,
    0xBFE25A09u, 0x7A47BD05u, 0x20F4E686u, 0xB1EA7467u, 0x95133509u, 0x90A22D1Cu, 0xD4E05E9Eu, 0xF75F27F8u,
    0x4E2B0CBCu, 0xECAC871Bu, 0x548E2CEDu, 0x45FF7AA3u, 0xAE29B16Eu, 0x612541EFu, 0x5199DA9Cu, 0x7BCB2D0Du,
    0x07A35B90u, 0x5F097AA1u, 0x41B70CEDu, 0xA43C91C7u, 0xF088C26Du, 0x41C1DB35u, 0x9B0E7A86u, 0xFE106F32u,
    0x40306C94u, 0x9A17D622u, 0xAED419DFu, 0x0D9D48E6u, 0xC1EC6B39u, 0xE56B787Du, 0x1500D2C8u, 0x0876ED68u,
    0x84F5BCFEu, 0xD1550E85u, 0x73B132EBu, 0xF35F735Fu, 0xE03390B5u, 0x804F159Au, 0x4458ABEDu, 0x094093F8u,
    0x36D051E0u, 0x43B9EF82u, 0xE3C45F2Cu, 0x1D75CB08u, 0xDD9FB29Cu, 0xECE328F6u, 0x29D7A2C3u, 0xCF5439A9u,
    0x1BE504D3u, 0x8E6BC1C6u, 0xEC4D3618u, 0x6963F867u, 0x4D59370Cu, 0xE7F7CDAEu, 0x1FA2AEC4u, 0xAA04ACBFu,
    0x6C60A880u, 0x315C50E3u, 0xED66D5ADu, 0xFF8BA5AFu, 0x90CB27ECu, 0x38E04366u, 0x5DB669B7u, 0x7A57F720u,
    0x6E9C15A5u, 0x4C445599u, 0x69B7475Au, 0x0FFBE087u, 0x41131D76u, 0x33FEA068u, 0xDEF097B1u, 0x15683344u,
    0x545CF406u, 0x4A4AE1C3u, 0xD609ED9Du, 0x310492F9u, 0x237C5174u, 0x5579AC6Au, 0x92A3AD40u, 0xA2BBC3D2u,
    0x7C83E5B3u, 0xFAB45541u, 0x94BBEB7Du, 0xB037A301u, 0x27A70656u, 0xEF3B148Cu, 0xB8C47433u, 0x65C4590Fu,
    0xE91F7628u, 0x82A53D82u, 0x268480ACu, 0x42BC1A54u, 0x69DB181Bu, 0xC5CB2586u, 0xA10E0AB3u, 0x580251C9u,
    0x7AF3B193u, 0xC76D400Fu, 0x82E64421u, 0x45F0F64Eu, 0xE1C2D069u, 0xA5C36656u, 0x05304DCEu, 0xF1827ABEu,
    0xEF66CC83u, 0x72D207BCu, 0x39122B66u, 0x4F8FE526u, 0x59C4D6FAu, 0x7211B8E5u, 0x5C805DB6u, 0x7D491C55u,
    0x0BABE884u, 0x1C44244Au, 0x230DE75Fu, 0x7A6FEB0Cu, 0x78C26429u, 0x5F958E76u, 0x66F5E1BBu, 0x43AD0BDBu,
    0x1B7FA788u, 0x7B0865D9u, 0xF4FD03F5u, 0x9E7338BFu, 0x6265C53Au, 0xF63F35CEu, 0x2FB06BECu, 0xBC18CD1Eu,
    0x54982791u, 0xEAAE422Du, 0xC547281Fu, 0x3F9E6EC5u, 0xC5F311D4u, 0x8C15F7E3u, 0x529ED855u, 0x707C89B1u,
    0x078056C2u, 0xC853318Du, 0xAC170297u, 0xC3B8DB6Eu, 0x4308A035u, 0x7671BAC1u, 0xB41F077Eu, 0x613243B9u,
    0xE07A22D3u, 0xB03752B1u, 0x77851923u, 0x947805D6u, 0xF6BD17F7u, 0x5A152C4Fu, 0x963C29C3u, 0xEF2E40B9u,
    0xFB20BB74u, 0xC3F31FECu, 0xCB560820u, 0x103FDA37u, 0x5EA32DB7u, 0xA39A71F5u, 0xC6726557u, 0xF6CA9AE1u,
    0x2A349912u, 0x08950F7Au, 0x09DC79BBu, 0x6011C6B8u, 0x1EEB9412u, 0x39125684u, 0xD5D328C2u, 0x0E83DEB8u,
    0x1EAB2D30u, 0x2390929Fu, 0xC4084302u, 0xD48B7B9Bu, 0x5E91E1ADu, 0x46E4FF56u, 0x53503D87u, 0x69FD0E62u,
    0x13ABB9C5u, 0xD8159EC3u, 0x75C9F44Du, 0x949773A6u, 0xFFD4416Eu, 0x5DC0E885u, 0x0A368F25u, 0x79F6042Du,
    0x54CF77C8u, 0x9D2B1F24u, 0x37A22C64u, 0xF7307AD3u, 0x37D38F27u, 0x845E2AD4u, 0xC4947012u, 0x456C5070u,
    0x218E4C4Eu, 0xDFCDE4A0u, 0x73A25D03u, 0xB3EAA38Fu, 0x5B62095Fu, 0x8B82AE0Eu, 0x60F97C93u, 0x77C1F857u,
    0x7F5F1D2Au, 0x4206D29Cu, 0xC783E552u, 0x985BEC09u, 0x10A5D9E3u, 0x5C26A4F1u, 0xD55AFE1Au, 0xB41A0928u,
    0x6C09F4EFu, 0xF13FB309u, 0x2751C11Fu, 0x01932B64u, 0xB312F4D8u, 0x5FD60AC8u, 0x6DFE79B9u, 0x511B8AAAu,
    0x7B199F7Bu, 0xDA2CD2F3u, 0xB17BAE06u, 0x9787E643u, 0xAD600745u, 0x2BF74339u, 0x98C1635Cu, 0x8AE3A1CFu,
    0xF723871Cu, 0x44DB574Fu, 0xD4B87108u, 0x8BE26580u, 0x055FBA15u, 0x8593BC7Fu, 0xBC0DE57Bu, 0x9886BFB2u,
    0x414CE233u, 0x18F8E3C0u, 0x68857607u, 0xDCBCABA9u, 0x6D112798u, 0x745C30A7u, 0x0462A975u, 0x215B6C37u,
    0xDF90C454u, 0x022DC35Fu, 0xF5AB096Fu, 0xCB139160u, 0x339950B1u, 0xB8379042u, 0xB62C7EA6u, 0xC9DA0AFDu,
    0x17C5B341u, 0x787EC26Au, 0x2C10215Eu, 0xCF11EB13u, 0x04001350u, 0x4D0EC917u, 0x1DCE633Eu, 0x1F13A607u,
    0xD4EAC762u, 0xA95DB1F2u, 0x8910283Au, 0x49E9EE8Eu, 0x928B0D60u, 0xF5F25DD8u, 0x9A557978u, 0x00DEC733u,
    0x9795E72Bu, 0x75D28037u, 0x792F1F94u, 0xF5017BCDu, 0x469E0680u, 0xE7CC4DC3u, 0x42A8CA3Cu, 0xABB92D8Eu,
    0x2E64CD16u, 0x978BA16Fu, 0x4553FA80u, 0x6BCDFE90u, 0x4B070452u, 0x85D49D7Bu, 0x43CEC433u, 0xC2AC6599u,
    0x5AC2CC16u, 0x468475EDu, 0xD9294816u, 0xF9C443B0u, 0xEFC7BBF0u, 0x04169629u, 0xD3F5DFD1u, 0x053954F3u,
    0x9A170253u, 0xC270A6ACu, 0x23E7E5E0u, 0x42BCC3FBu, 0x3D4B929Au, 0x58BB1DB5u, 0x51CD0D14u, 0x6C11893Du,
    0xEE7B3276u, 0xEB590A37u, 0xE93AA85Au, 0x6955ABCDu, 0x59ACBAE8u, 0xF1DA9A68u, 0x27DE6E08u, 0xA32D8AA4u,
    0xB905D2B4u, 0x0DC01DECu, 0x990AE48Fu, 0x010AF72Au, 0x35FAB73Cu, 0xCDAE8705u, 0x85D416EEu, 0xF7CF4D1Cu,
    0xDEB09FEDu, 0xE844F88Au, 0xCD8150F9u, 0xD46201C2u, 0xCBAD8501u, 0xE90AF201u, 0x7113686Cu, 0x1B0D4916u,
    0xA118DD00u, 0x8AD7AC6Eu, 0x1641622Cu, 0x0E271B96u, 0xA24D5C02u, 0xE945212Du, 0xF6D973B4u, 0x9D6F0DE0u,
    0x04523BF7u, 0xBE303BDDu, 0x815E2043u, 0xF8C8B686u, 0xC499EB76u, 0x995FE5F5u, 0x9B916BA2u, 0xAB8D41E6u,
    0x1D5942F7u, 0xA78FBBEAu, 0x1A4BFF45u, 0xA1BA73CBu, 0x375CDBF7u, 0x7DE2EAB2u, 0x9BDE5764u, 0xB9E9EB22u,
    0x93714900u, 0xD3D48C2Fu, 0x7E47D395u, 0x3C07B7ECu, 0xDF48D9DFu, 0x274C8CFCu, 0xD1B12887u, 0x2105A1CCu,
    0xB07A070Au, 0x3C6CAB5Du, 0x704F990Eu, 0x660DC321u, 0xEF3D4EDAu, 0xFBCBD373u, 0x2C488BCCu, 0xBFD61983u,
    0x678F9FE8u, 0x47971F15u, 0x78DF1B13u, 0xBDC66E66u, 0xD9D42961u, 0xF847C425u, 0x3675D094u, 0x8D21B330u,
    0x109A04E9u, 0xD541854Fu, 0x950298F5u, 0x48E726EEu, 0xA79875FEu, 0x9891D6C1u, 0xDBEB60E9u, 0xD9546928u,
    0xD2F5E99Du, 0x741B4239u, 0xAB62D343u, 0xB1B43159u, 0x2E495B03u, 0x05685267u, 0x6881770Eu, 0xDBA79EB8u,
    0x62B5C4B8u, 0x226A1FC5u, 0x54AE7BFDu, 0x1109FB5Cu, 0x01E102B4u, 0xD6D78707u, 0x28C16D06u, 0x4BED75A6u,
    0x4F741270u, 0x1841388Du, 0x89482835u, 0xC03786F9u, 0xC99D07B7u, 0xF115B883u, 0x7ABC4097u, 0x48A039F3u,
    0xCEE348D9u, 0xF0E0C611u, 0xC489D383u, 0x91A3FC2Cu, 0xE65E9004u, 0x3539C248u, 0x515F8DEEu, 0x19D1AA98u,
    0xBD91B0F1u, 0x7ADD080Eu, 0xE04CE795u, 0x6DCFC34Du, 0xFECEF7E6u, 0x830175BBu, 0x4C8BF1D5u, 0x0BB0DDF7u,
    0x04DF22FEu, 0x38CBEA96u, 0x117B3E26u, 0x082704F8u, 0x6D6B6FDFu, 0x2EC15F72u, 0xDF2D8386u, 0xB20568A5u,
    0xA5E1BC00u, 0x381DAAFDu, 0x5BC2ADBEu, 0x8F19F9A0u, 0x799E1084u, 0x30CAFCD5u, 0x44DC108Du, 0x7A5006F6u,
    0x09804C7Eu, 0x38F61554u, 0xAF9E47A8u, 0x30F67987u, 0x7C49B2F0u, 0x50533A67u, 0xEBFA35A7u, 0x018E4F4Eu,
};
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x8E143CC2u, 0x7694A050u, 0x0A2D411Fu, 0xB486F38Eu, 0x52688BD4u, 0x97DE7BA3u, 0xB668EF16u, 0x02E1ED14u, 0x804179ECu, 0x36141EACu, 0xD8EB7301u, 0xBD159184u, 0xC1F1CAF3u, 0x17383ADBu, 0x7D50A968u, 0xEE6B480Au};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xA4737313u, 0x76DED7BBu, 0x42F3A66Bu, 0x93D57425u, 0x545C2D1Au, 0x1B285292u, 0xE4E8D789u, 0xAEFD68B2u, 0xB681D24Cu, 0x1DD8953Au, 0x06824CBDu, 0x8BD21E09u, 0x104E7DA3u, 0x5275655Eu, 0xAC4DF62Bu, 0xA126B782u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x4D6B1CDCu, 0xEF6C7EA0u, 0x1C870A9Au, 0xD151A746u, 0xE43B857Bu, 0x5AFE9B0Cu, 0xBFCAB9BEu, 0x285489F0u, 0x699485B9u, 0x00AD14FDu, 0x530751DAu, 0xEE74BEFFu, 0x9F92C4E8u, 0x740D8814u, 0x5BB9F57Bu, 0x760B433Fu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x8A7A6769u, 0x0ED8B99Au, 0xE529A04Au, 0x10E09D0Eu, 0xC0624A52u, 0x28A05C28u, 0xB61000D1u, 0xC872FED8u, 0xC4607079u, 0x11E2EDE7u, 0x5D3A810Cu, 0xC03D1BBDu, 0x3FDB4D95u, 0xE54DF997u, 0x4BBBD1A6u, 0xD02431C1u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x14F5A84Bu, 0x0F43F4CAu, 0x0DD2078Cu, 0x37AEA4BBu, 0xF7EDC8A3u, 0x0E258B4Au, 0xBE2FF2ADu, 0x8EE26CA0u, 0x6B3AC139u, 0x412DF1D1u, 0xFC6F1F00u, 0xD45D576Bu, 0xC12E0D5Du, 0x549DF919u, 0x0494E1D6u, 0x10E8C978u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x780756A5u, 0xA98F80E9u, 0x9E08A4ACu, 0x4B41DD9Eu, 0x0A4577A1u, 0x0FDB5FEEu, 0xC2012724u, 0x088FC448u, 0x0FBEFF53u, 0x9B4FD69Fu, 0x9EB9BFD8u, 0xE8FE858Eu, 0xF4B44112u, 0xF201CD7Cu, 0x9F2BCEBCu, 0xF7068C37u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x770A2E5Au, 0x299184DFu, 0xA203D098u, 0xA743B319u, 0x88648102u, 0x4C066492u, 0x1B9B7564u, 0xE2330892u, 0xF824B483u, 0x3031355Cu, 0xF7F9388Cu, 0x0FB56422u, 0xF56D95DEu, 0x941A68BFu, 0xA2272398u, 0x63DDF3BCu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x565EBC0Bu, 0xF70254F6u, 0x6D61FCF5u, 0x8F5767D8u, 0xFD40992Eu, 0xFC74A3E3u, 0x93EEB815u, 0x9F38AB9Bu, 0x5E68620Eu, 0xC0E93F43u, 0x45425549u, 0x44A07F27u, 0xDD3C2078u, 0xC28F7407u, 0x83E812DFu, 0x082DEECDu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x4590F4F2u, 0x18519224u, 0x000C48BDu, 0x1A187B2Bu, 0x5E396ACDu, 0xA9EFBC0Bu, 0xA928DA4Bu, 0x9460D7AEu, 0x5393F495u, 0xC666AFC0u, 0x6DB093BBu, 0xAA701662u, 0x53BFC7FCu, 0xBF49722Eu, 0xA2FC540Du, 0xB47F7185u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xBD645FF8u, 0x6DBAA7F8u, 0x56CE818Du, 0xE9313260u, 0x537C88B1u, 0xD19BD568u, 0x48C7038Du, 0x25437CBCu, 0x0FF7D00Eu, 0x5089888Du, 0xB5DBF381u, 0xC0F82DD9u, 0x51769ED8u, 0x0008E7F9u, 0x71E680D4u, 0x05C60F8Eu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x11176EBAu, 0xBEDC3973u, 0xDBE50F34u, 0xD2EA989Bu, 0x01BC58F1u, 0xDC7ED905u, 0xF05F34AEu, 0x9C718729u, 0x50FCB847u, 0x82F4777Cu, 0x14221C04u, 0x56625269u, 0x386C7B1Fu, 0x7EB79E50u, 0xE3EE289Bu, 0x03EFC56Eu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xE25894B7u, 0x2F69025Au, 0x3F9E40C7u, 0x5F5F7BD8u, 0x7D3DC9E6u, 0x869E4537u, 0x4E4BFF52u, 0xDE47B1B0u, 0x63A328E4u, 0xF3901941u, 0xE84DCDCFu, 0x75640A17u, 0x63A17E12u, 0xEF05507Au, 0xC740980Au, 0x5A1BA847u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x75DE5520u, 0x0EEBF764u, 0xB01E954Cu, 0xB19E4780u, 0xAA24F963u, 0x46C615CAu, 0x0B50CB9Cu, 0x1916AA65u, 0xD9CFAD79u, 0x3AEA420Du, 0x48B4A152u, 0x6CF07612u, 0x4B97B7EAu, 0x047F2405u, 0xCFDDE594u, 0xC55D5F9Eu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xEE139ED5u, 0xA2984817u, 0x2C667FF4u, 0xED45D308u, 0x2E696633u, 0x48DD77F4u, 0xD5123091u, 0xD5AEA5A9u, 0xA6C9A574u, 0xB45F9A6Eu, 0x4AC2185Fu, 0x5B8055ABu, 0xEEEE2F1Fu, 0xC9FC1F8Du, 0x5146413Fu, 0xAE36BD45u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x3D2B52C6u, 0x96B29912u, 0xBF8C66EDu, 0x9A17A7FFu, 0x2F1C4E55u, 0xE8865527u, 0x8E2BE51Bu, 0x7345DF43u, 0xEFC154C3u, 0xC983C3E0u, 0x7FB52E9Eu, 0xCD3E3957u, 0xC403ECC0u, 0x830EAD27u, 0x6C72EB42u, 0x9EDDE0F4u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xA12EC14Du, 0x25F32073u, 0x5D1598B3u, 0xC1EB9E1Au, 0x00F9B91Du, 0x2DC6B64Bu, 0x1261EDD2u, 0xDFC7DD34u, 0xED2A6C56u, 0x62FC3557u, 0xCEACFD5Au, 0x0951E2E8u, 0x4CE8D2FDu, 0x74CB2169u, 0x60B4EF16u, 0x574478A9u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x55FC6954u, 0xD12620BEu, 0x6ABAE639u, 0xEFAF5078u, 0x78FFCADEu, 0x2B44BB9Eu, 0x8824CCECu, 0xAD33BBF9u, 0x008FC166u, 0xA8796FBBu, 0x2B73DAF6u, 0xB137ACC7u, 0x6A6D1C25u, 0x093F6AD5u, 0xAE544601u, 0x72D6604Eu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x54056643u, 0x6DC0DD23u, 0x76A48FE0u, 0xA306D540u, 0xA0882574u, 0xD88D5712u, 0x1551EFC6u, 0x7D770E09u, 0x783B85E4u, 0x2DCF306Au, 0xB861088Cu, 0x84B0E548u, 0xA0D82FBAu, 0xDAC8A631u, 0xCD8EDB77u, 0x120BBC85u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xEEA6B6E9u, 0x79FA8727u, 0xB272C376u, 0x96D03D0Eu, 0xCEE4FB9Au, 0xE4FD3D0Cu, 0xFB5B77C5u, 0xDC5CFBB1u, 0x725BF138u, 0x02AE4F43u, 0x329729FFu, 0x654A0EA0u, 0x6036A4D7u, 0x856EFCC3u, 0xEB124C69u, 0x79648624u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xD35781A6u, 0x050F9B1Cu, 0x509CEB7Du, 0x396FE0EEu, 0x980238EAu, 0x51C8A75Cu, 0x0879B85Cu, 0xBC644EB2u, 0xB66F6C40u, 0xDB61FC5Bu, 0x6E90A5DEu, 0xE2FF7C57u, 0x2A9BFC50u, 0x7930DCC3u, 0xB691B142u, 0x872C3EE5u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xCB1BD3FFu, 0x77D604CAu, 0x3DD0AB42u, 0x06CB7791u, 0xE59C1132u, 0x3B9A5F82u, 0x46FA2E84u, 0xB0FA9303u, 0x9FBAC223u, 0xC3B624C7u, 0xEF3F2BB5u, 0xBCE3F1D7u, 0x8A49B627u, 0x8973E541u, 0xF26BEF25u, 0x877773CFu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x0E6D9DAAu, 0x41231B63u, 0x80E3FD26u, 0xF5D82C25u, 0xD101153Fu, 0x6F37138Cu, 0x00C66355u, 0x9C178D74u, 0x93694B4Bu, 0xDCB4326Cu, 0xA9376446u, 0x768DC9E3u, 0x13CA17EBu, 0x72C36EBBu, 0x09C813B8u, 0x8E9F855Du};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x19393317u, 0xB9F42558u, 0x9A49B401u, 0xCF67D842u, 0xAC78D199u, 0x6065E587u, 0x3CF3DDDFu, 0x7D1FD553u, 0x51B667FEu, 0xC3348CDAu, 0x99D37F43u, 0x710FC7BFu, 0x9F999B05u, 0x9F3981CDu, 0x4E0D3655u, 0x11B3AF8Bu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x49801F62u, 0xBE03F7BDu, 0x863DEE13u, 0x12DE74F6u, 0xC17FD9E8u, 0x7B5E12FBu, 0xEBCF7A8Au, 0x69AD581Au, 0x51116823u, 0x5EE67E30u, 0xF99EA438u, 0x45AD8C9Bu, 0x4B9BF1BEu, 0x2609B92Au, 0xFFDE4C4Au, 0x1EEBC448u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x0D3975B2u, 0x2E7C84A2u, 0xB393379Du, 0xB207D81Bu, 0x9CCCC142u, 0xDFF33A97u, 0x052EB6FDu, 0xED34182Cu, 0xB49D8057u, 0x3BA5F2F5u, 0x8BA58215u, 0x275519EAu, 0x6017F953u, 0x753C04A0u, 0xA474989Au, 0x32E5F423u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x059DEEA6u, 0x9C60371Du, 0xD17BADD3u, 0x50605E3Eu, 0x78AE1700u, 0xA6704843u, 0xE6DBE9C2u, 0xD33B0A0Du, 0xEF7FC033u, 0x344ECA40u, 0x88B50EF9u, 0x91E69954u, 0x91AFAB83u, 0x53E2CF51u, 0x737ED6D1u, 0xBAA8FC29u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xD03C50CBu, 0x17C6C6F1u, 0x6416C807u, 0x1761E6E1u, 0x20645356u, 0x5A0317F4u, 0xE1B3D9FBu, 0x95773626u, 0x904261C8u, 0x478BB6A1u, 0x7899DF9Du, 0x1F4C0732u, 0xA50A8B12u, 0xDB34102Du, 0x80F75196u, 0x4F69418Du};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x0E78A0B7u, 0x21040AC6u, 0x111D466Cu, 0xE01F807Eu, 0x2437C4DFu, 0xA4005E8Bu, 0xD2045CF9u, 0x3937DB81u, 0xFA70DFCDu, 0xE742F1F3u, 0x5ECA9143u, 0x9C764FBAu, 0xD4079B2Au, 0xBADBD2EFu, 0x02C1B430u, 0x13F215F6u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x7278DA44u, 0x1534850Cu, 0xD18F00ADu, 0x8722CB5Eu, 0x12D75B5Au, 0x9D9F26A2u, 0xE3CB6238u, 0x56E8E7E6u, 0xB4CA8132u, 0x619A8B54u, 0x47C31893u, 0x1BA6E653u, 0xD40A9B05u, 0x83DA4BE5u, 0xDD345B4Cu, 0xC2367CD7u};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0x7055B2D7u, 0xAC6EA422u, 0x540DBCE0u, 0xC77D3899u, 0x87510A4Du, 0x5BD42595u, 0xE642706Eu, 0xE490F2A5u, 0xE44D1678u, 0x12A3AA67u, 0x81A4F606u, 0x618224D1u, 0x00D03998u, 0xA68EC768u, 0xC2F2E015u, 0xEDF8D304u};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0x39D86754u, 0x168CBE92u, 0x4FFAC24Au, 0x19FFF99Cu, 0xCEB1A49Du, 0xF5377AACu, 0x40DF461Au, 0x98FDC4ADu, 0xD70C7B8Bu, 0xCF30AD0Fu, 0xDA0E8582u, 0xCB98BE02u, 0x4C4F1501u, 0x7B6A44B4u, 0xE2BECCDBu, 0x840F43DDu};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0x95D6FD2Bu, 0xE3A8A0F2u, 0x591B4450u, 0xF91C3B39u, 0xC6AFA319u, 0x53B534B0u, 0xFC28E568u, 0x84750768u, 0x5228A616u, 0xE7540D99u, 0xFBB38677u, 0x88BED284u, 0xE262D33Fu, 0x805FA102u, 0x05E95C83u, 0x63131AF9u};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x375B7674u, 0x663B21D9u, 0x57EF11EFu, 0x6D43BA71u, 0xC095202Du, 0xFC76F29Du, 0xFD15F33Du, 0x8EE7D443u, 0x4D152B7Bu, 0x45A1F150u, 0x55A56814u, 0xD45A6EE1u, 0x0F974668u, 0xFE1BB39Cu, 0x2E1D7F90u, 0x213EA232u};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0xD34D54EFu, 0x908AB58Du, 0x8C7BAB1Cu, 0xCC47056Du, 0xA2D899BEu, 0x5EB9AB08u, 0x6E71B5E6u, 0xFDB8710Eu, 0xA6080C46u, 0x80EB3DB6u, 0x0D28A730u, 0x846B6A42u, 0x1D1E7B44u, 0xF5E9F6EFu, 0x544E8209u, 0x6133D836u};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x864D5864u, 0x85E0A345u, 0xFE0265E5u, 0xD7F69E4Eu, 0x0142E975u, 0xFB5FC16Cu, 0x0F7FA1C0u, 0xB238157Cu, 0xC8479EBAu, 0x0D63FAB1u, 0xAFFBCE21u, 0x24FF13B7u, 0x0FEFF6E3u, 0x400E8FB0u, 0x05D1582Cu, 0xC70103E5u};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x47B914ACu, 0xDB0CDD71u, 0x073DC50Eu, 0x75EAFA0Au, 0xA6926651u, 0x7067EB59u, 0x9AB5D796u, 0x307CE62Au, 0x41DF6659u, 0xEA7E5B10u, 0x5473D02Bu, 0x5AA8C95Du, 0xB803DE98u, 0x2B956FBCu, 0xF77E2F71u, 0xECC6B4F7u};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: N=4, K=16, base=+0x100, stride=16 ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(3, d1);  /* tr3 ngau nhien */
    ct_set(1, d2);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200 ---- */
    ct_set(0, d3);  /* tr0 ngau nhien */
    ct_set(3, d4);  /* tr3 ngau nhien */
    ct_set(1, d5);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 512u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: N=3, K=8, base=+0x340, stride=24 ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(3, d7);  /* tr3 ngau nhien */
    ct_set(1, d8);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1004002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 8 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 832u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] K=5: hang co 1 word day + 1 byte le ---- */
    ct_set(0, d9);  /* tr0 ngau nhien */
    ct_set(3, d10);  /* tr3 ngau nhien */
    ct_set(1, d11);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1024u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] K=3: chi 3 byte dau moi hang ---- */
    ct_set(0, d12);  /* tr0 ngau nhien */
    ct_set(3, d13);  /* tr3 ngau nhien */
    ct_set(1, d14);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1152u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x480, stride 16 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] stride = 0: moi hang dung chung 1 dia chi ---- */
    ct_set(0, d15);  /* tr0 ngau nhien */
    ct_set(3, d16);  /* tr3 ngau nhien */
    ct_set(1, d17);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1280u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x500, stride 0 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] base o cuoi vung 2 KB: +0x7C0..+0x7FF ---- */
    ct_set(0, d18);  /* tr0 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_set(1, d20);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1984u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x7C0, stride 16 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] N = 0: tile rong -> khong truyen du lieu ---- */
    ct_set(0, d21);  /* tr0 ngau nhien */
    ct_set(3, d22);  /* tr3 ngau nhien */
    ct_set(1, d23);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] K = 0: hang rong -> khong truyen du lieu ---- */
    ct_set(0, d24);  /* tr0 ngau nhien */
    ct_set(3, d25);  /* tr3 ngau nhien */
    ct_set(1, d26);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han N=9, K=20 -> illegal, khong truyen du lieu ---- */
    ct_set(0, d27);  /* tr0 ngau nhien */
    ct_set(3, d28);  /* tr3 ngau nhien */
    ct_set(1, d29);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x100a002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 20 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1536u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 - base +0x600, stride 16 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen ---- */
    ct_set(0, d30);  /* tr0 ngau nhien */
    ct_set(3, d31);  /* tr3 ngau nhien */
    ct_set(1, d32);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1792u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x146281ab" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr3, (t0), t1 - base +0x700, stride 16 */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua ---- */
    ct_set(0, d33);  /* tr0 ngau nhien */
    ct_set(3, d34);  /* tr3 ngau nhien */
    ct_set(1, d35);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462842b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe8 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
