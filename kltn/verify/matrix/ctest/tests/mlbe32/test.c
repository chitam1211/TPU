/* =============================================================================
 * Test C lenh : mlbe32
 * Nhom lenh   : Load/Store tile (load, ma tran B, e32)
 * Cu phap     : mlbe32 md, (rs1), rs2
 * Ngu nghia   : reg[r][...] <- mem[base + r*stride ...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = N, so cot = K (e32), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: N=4, K=4, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: N=3, K=3, base=+0x340, stride=24
 *   04 [edge  ] K=1: moi hang chi 1 phan tu 32-bit
 *   05 [edge  ] N=1, K=2: tile 1 hang x 2 phan tu
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] N = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] K = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han N=9 -> illegal, khong truyen du lieu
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
    0x2569615Au, 0xE6F618F2u, 0x61F8F561u, 0xB7A5698Eu, 0x07C16142u, 0xA0F32769u, 0xBF2B9D7Fu, 0xC63DD623u,
    0x08F578C8u, 0xBC761B09u, 0x6937C7E4u, 0xAE1C719Fu, 0x850B5ABDu, 0x690D81A4u, 0x6E8A384Eu, 0xE1B4240Fu,
    0xCE5C3666u, 0xD0D5F2A3u, 0x536F3EBFu, 0xFC592ECFu, 0xEA20C0D0u, 0x6C412A81u, 0x491953B2u, 0xBCC42906u,
    0x6F03E501u, 0xFC0FBD46u, 0x144B2961u, 0x75AB012Fu, 0xE3709E4Cu, 0x0EC64B66u, 0x34BC4AF7u, 0x74F40E08u,
    0xB52A49D0u, 0x881FFEB7u, 0x42831AC7u, 0x9EEAE02Eu, 0x414F35E7u, 0xC5DD0F65u, 0xC302306Eu, 0xEBB6273Bu,
    0xFE0BC987u, 0x99563C0Au, 0xEBCCD37Cu, 0x26E65783u, 0xD125E67Cu, 0x1B39A2F9u, 0x79502676u, 0x1CA5689Bu,
    0x4E0E4A8Du, 0x9AAC716Du, 0x74BC1D53u, 0xD3B1B74Fu, 0xA34E46DDu, 0xE1C34D87u, 0x24811FB7u, 0x08B0101Bu,
    0xB03FC511u, 0x5BC0089Cu, 0x418ECBC2u, 0x6605A827u, 0xB0DFEFC8u, 0xEFE9F92Eu, 0x8F378205u, 0x466E3452u,
    0x765A7C94u, 0x7F474A92u, 0xD188CE26u, 0xAF24F1B4u, 0x1C6298EDu, 0xB74B2E83u, 0xDDF3629Au, 0x2E6E913Au,
    0x7D27D38Bu, 0x2C9A286Fu, 0xB98AF42Au, 0x8E5F4F43u, 0x071B0190u, 0x6012F4C4u, 0xBE0BEDC5u, 0xF097FCF6u,
    0x77FA1759u, 0x76E671BCu, 0x11872E76u, 0x05D3F164u, 0xFE06E222u, 0xA7F93D77u, 0x1B43B42Bu, 0x7616E8F0u,
    0xE4B910D2u, 0x59F19D7Fu, 0xB9E4A076u, 0xC007FEB0u, 0x6B19C119u, 0xD6975402u, 0x6AD475E2u, 0x85536C9Du,
    0x6CC4D108u, 0x6F1AE3C4u, 0xE22608C6u, 0x6BA32993u, 0x0A10F4D5u, 0xF5A30A9Au, 0xF8D6DBACu, 0xB3853B8Fu,
    0x7209FA21u, 0x2931B642u, 0x756F4BD2u, 0xB43EF427u, 0xF605F684u, 0x501B8C51u, 0xD3E57E8Au, 0x4F3E8318u,
    0xD6327E64u, 0x35FD7BD2u, 0xAB85A8FBu, 0x6A832424u, 0x239361B7u, 0x4C72FFF1u, 0x1D7DC888u, 0xB378DEBAu,
    0xAEC51F56u, 0x88DC703Du, 0x4975FC42u, 0xA1667BDFu, 0x7043E0BFu, 0x8174A59Cu, 0x67F50CABu, 0xB1CA5E2Du,
    0xDD69E1FBu, 0x73659B0Du, 0xC734D399u, 0x1E6A0F27u, 0x83F9D3A6u, 0x757BF389u, 0x47C1D927u, 0x3D4CA40Eu,
    0x9518D5C5u, 0x59151B7Eu, 0xA6656682u, 0xDAECBD0Bu, 0x9DE0EEBBu, 0x8DF35F07u, 0xF3961185u, 0xD25B74D9u,
    0x98054916u, 0xA01089B7u, 0x18CDDD18u, 0xEE4477F2u, 0xF88D0725u, 0xCE9EBEFEu, 0xCC24FCC6u, 0x05DAB275u,
    0x6E4DEF10u, 0x407DB35Du, 0x0DF37957u, 0xDFCFAECDu, 0xE21C1772u, 0xD94059CCu, 0x35843200u, 0x12E5C01Eu,
    0x1BF50DBCu, 0xE489FF39u, 0x8E5EAC9Du, 0xE0695B1Bu, 0x6BF3E3ECu, 0x57EC15A2u, 0x7AEAF595u, 0xC7E0B870u,
    0xC10CCF39u, 0xAE6B9B4Au, 0x1B1ADC3Du, 0x3FFBB586u, 0xA17AC8C0u, 0x7A711A3Bu, 0x2A443040u, 0xD0D477DEu,
    0xCD178597u, 0x901FC571u, 0x56FFBD33u, 0x7653965Cu, 0x8FAF6860u, 0xCAD71861u, 0x15D34DADu, 0xB7C365E7u,
    0x03E0D5C2u, 0x643C1209u, 0xA24B31F4u, 0xB468332Cu, 0x72FD48A8u, 0x2548DBF0u, 0xD3B9EA6Eu, 0x0E6A7B5Bu,
    0xCC0B4C3Fu, 0x2C1CDB7Du, 0x7D9A0D7Fu, 0x022997EFu, 0xE0542E64u, 0x549823B4u, 0x01488168u, 0x16F1385Fu,
    0xA2CECE71u, 0x012BD521u, 0x7C9314B0u, 0x1CDADCD8u, 0x61E86A4Fu, 0x0A1FF376u, 0x83A89D17u, 0x134BC9AFu,
    0x9B43F932u, 0x2496FDBFu, 0xB2B62F1Eu, 0x231B30DFu, 0x62CF547Cu, 0x2EF47157u, 0x85C83D94u, 0xE16CEBE0u,
    0x1DF8ED33u, 0xCFC0DE6Bu, 0x09D454E3u, 0x9559ABF3u, 0xBBC323A2u, 0x44DB8D98u, 0xA170BC6Fu, 0xD7C64627u,
    0xB234E4DEu, 0x0A2E33A6u, 0xCB10349Bu, 0xD6B0BD00u, 0x1E376C5Cu, 0x73CB4686u, 0xA5414A3Cu, 0x67EFE98Au,
    0xEFE2EA1Au, 0x8BBD54A5u, 0x4624F44Fu, 0x62C9A079u, 0xF293E239u, 0x6F941351u, 0xA4D4F1B9u, 0x057D29C9u,
    0x451A7630u, 0xC9BFC8A8u, 0x630B469Cu, 0xB84981CEu, 0x81C2FA05u, 0x88916C40u, 0x5169DA33u, 0x5ECE2DA9u,
    0x6B47120Cu, 0xE457E6C9u, 0x0BF03CB4u, 0xA02D3AD2u, 0xA71415DCu, 0xF5FA7745u, 0x9C0F2462u, 0x06B8F4CCu,
    0x2FB407A6u, 0x51D1C61Fu, 0xCDF03C3Fu, 0xD71E45ACu, 0x3CE8106Du, 0x0B9C137Bu, 0x985C63DDu, 0x68015543u,
    0xB156DDDCu, 0xC3D8EDFBu, 0x81626ECEu, 0xC97FA70Du, 0x4A6647EEu, 0xB84ED5E9u, 0xBFB625C0u, 0x875E843Cu,
    0xE71002D7u, 0x908E4EBBu, 0x546CA290u, 0xD07227F1u, 0xC6AED89Du, 0x36C08614u, 0x39AE866Fu, 0x9BC9DEE3u,
    0x753E6BC7u, 0x18414B3Fu, 0xCD2E2487u, 0x20C6EE21u, 0x5ED8EF5Eu, 0x1D09F60Bu, 0x0425B096u, 0x2623CF4Cu,
    0xDF9D49F4u, 0x6A08E571u, 0xDECBCEE7u, 0x7E865DEDu, 0x23B756EFu, 0x99C360D0u, 0xA2D6DFE5u, 0x4D3D2DEEu,
    0x762BA5E3u, 0xF740D39Bu, 0x452C16B5u, 0x3BC41215u, 0x2507A45Fu, 0x25F77C71u, 0x23F3C1DDu, 0x5E566699u,
    0x7214D500u, 0xD9FAC429u, 0x65AE6B8Au, 0xE504EF80u, 0x8A7A5820u, 0x59F02B4Du, 0x229AFD78u, 0xA704AD9Du,
    0xDB6FBC01u, 0x425D43EFu, 0x025BEE83u, 0x503393B2u, 0x1CE1E9C0u, 0xEEDED201u, 0x9BE3CDE5u, 0xB4B74A75u,
    0x175CC0E9u, 0x48804CCAu, 0x8525EB87u, 0xAC48A3DDu, 0x90D207BCu, 0x464FC20Eu, 0x74137150u, 0x29308BB9u,
    0xEDFFA3F4u, 0xAC1605F5u, 0x45AF5E7Du, 0xEB463A5Cu, 0xAA74D1ADu, 0xB614015Bu, 0x834A9258u, 0x9895E223u,
    0xAB0CF502u, 0xEDE41887u, 0x443538B6u, 0xC71D95B2u, 0x8325DD9Bu, 0xB16A5E4Bu, 0x183F51AAu, 0xFC6A39D3u,
    0xC9EF4049u, 0x2912E6ADu, 0x4AEB2C5Eu, 0x26B52068u, 0x5852E21Du, 0x8FE28D2Cu, 0x18A755DBu, 0xDA0D3536u,
    0x59FA67A4u, 0xC58E9113u, 0x06771F9Bu, 0x539C4870u, 0x1E1D5B1Fu, 0x9F3C35C6u, 0xDA055C8Cu, 0x6F719C65u,
    0x3DE35140u, 0x5C3C5A5Eu, 0x58826619u, 0x09C61C90u, 0x245D84CAu, 0xC2A71900u, 0xC899B2F8u, 0xF69B488Du,
    0x4A414F55u, 0xD01BD9F3u, 0x3E5ADC7Cu, 0x67ADC21Cu, 0x8C9F87BEu, 0x0FF52CB9u, 0x57375736u, 0x24B2DC88u,
    0xB01F9D4Fu, 0xB8BBEB78u, 0x82055607u, 0xB1EA08BFu, 0x379A0412u, 0x863F8927u, 0xDAB06F84u, 0xDCB3327Cu,
    0x197BC479u, 0xA07437C5u, 0x507BBBF9u, 0xBADF9418u, 0x526DC482u, 0x4F447A60u, 0x90ED3836u, 0xECCB8405u,
    0x4C4096C4u, 0x537EEBDBu, 0x99A2C1E4u, 0xC2A1D13Bu, 0x6A2F5B5Cu, 0xD8771B03u, 0x4BE94A31u, 0x60C66045u,
    0xED29E4DDu, 0x224D0AA2u, 0xB20E4A10u, 0xA39F6775u, 0x90E40E26u, 0x8CDCED50u, 0xF485AB18u, 0x29B13979u,
    0x7ED8A631u, 0xAF50639Au, 0x37EC7548u, 0x03029D8Au, 0x723DEA34u, 0xA676C5A2u, 0x55167E15u, 0xEEB9A2C3u,
    0xD65AEA05u, 0xC53B032Au, 0xC72FE33Cu, 0xCB0ABE17u, 0xA429AA45u, 0x4F8DC002u, 0x5437C572u, 0xCF42F2E4u,
    0x08DD3192u, 0x1524FFA6u, 0x598B3AB6u, 0xB1D0F569u, 0xFD650499u, 0x1BD03543u, 0x8068BF6Fu, 0x2773549Eu,
    0x3968EF77u, 0xC6E0EEC8u, 0xE040A83Fu, 0x2E79D7E4u, 0x102155B6u, 0x2A3CB974u, 0xE57A7742u, 0xBB4C0324u,
    0x90A25DDFu, 0xAC5AB022u, 0xB569E514u, 0xA71B36CAu, 0xFFD0F9D9u, 0xCFDAD8B1u, 0xAEB72EC3u, 0x6FD88E6Eu,
    0xA418DDEBu, 0x00B9D826u, 0xCC4DFD9Du, 0x19831B7Au, 0x0C60ADD1u, 0x1EF96506u, 0xDE555116u, 0xBA50849Au,
    0xCB34045Cu, 0x4CEDBD58u, 0x7620BF39u, 0x3F5CCC02u, 0x3EE81648u, 0x88F657D1u, 0x18A6AFF3u, 0x19B7B458u,
    0x648EC017u, 0x73624DA0u, 0x8F2CDB80u, 0x700F4C4Bu, 0x6BDFD05Au, 0x7E0D0285u, 0xAD94750Eu, 0x881EBB1Fu,
    0xC0610654u, 0xC84EA64Fu, 0x3ADD8D6Bu, 0x4E56B607u, 0x0C05C544u, 0xAACEED38u, 0x89C44DABu, 0x61E75803u,
    0xBD3EA733u, 0x30AF06C4u, 0x0401DE39u, 0x3E3946EFu, 0x3EF6A647u, 0x4F6A11FBu, 0xDDE71E1Eu, 0xB16B08E6u,
    0x79CD1241u, 0xA3AA03C4u, 0xA13C73E6u, 0x96DE89DBu, 0xA4DCA838u, 0xD29A06A1u, 0x07A9DA2Bu, 0xF2A3DC36u,
    0x03BC36EDu, 0xC5EC6220u, 0xB0049B3Eu, 0x0CBB42D7u, 0x438E5A43u, 0x74A1C882u, 0x0C8C467Eu, 0x2B04A34Bu,
    0xD3F0C9FCu, 0x5310261Cu, 0x246DB9A1u, 0xE1C43342u, 0x6BEA2089u, 0xBBE5B938u, 0xCB30A17Du, 0xA9473C76u,
};
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xAAB23AC1u, 0xE8DC940Eu, 0xCAADEC8Cu, 0xFD7CC566u, 0x732B2347u, 0xEF605C14u, 0x5820B1CDu, 0xBB2A058Au, 0x69CBEF49u, 0x3EC454F9u, 0x52C9482Eu, 0x0176AB50u, 0x73448147u, 0x642CBC59u, 0x384A9FF3u, 0x17B84B73u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xC3BBA691u, 0x793376F9u, 0xC1CD5129u, 0x6EA0E881u, 0x69365A6Bu, 0xFC9AD2AFu, 0x79473FFBu, 0x006D229Eu, 0x84D3A00Cu, 0x2CAD8550u, 0xF66D0F49u, 0x72D865C7u, 0x137C6BC7u, 0xD2664093u, 0x47752464u, 0x646AC4F0u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x98E9F1F6u, 0x8017D414u, 0x07466A37u, 0x8F8D56C6u, 0x7151145Au, 0x9D88D925u, 0x93F9A427u, 0xAC758673u, 0x2B732C9Bu, 0x2BBF1D77u, 0xBB014BB9u, 0x1A9D9403u, 0xCF951C52u, 0x8F363661u, 0x5DA1C18Du, 0x96F938A6u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x817B02DCu, 0xCD03C980u, 0xBE459C51u, 0x1CEC5DEAu, 0x6398877Du, 0x413D20C6u, 0xAF9D2DD9u, 0x9A303DFDu, 0x997DDAD2u, 0x091F090Eu, 0x346AEF3Au, 0x586BF6B3u, 0xDDAF1D8Eu, 0x21AFED20u, 0x4851EF15u, 0x1A4A0FD7u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x1E48FD60u, 0xEF38D17Bu, 0x12FA4564u, 0x5C65BE9Bu, 0x996825ECu, 0xE68ED4A7u, 0x4E851508u, 0x082D4FEDu, 0xB8442E5Eu, 0xE2987D60u, 0x8733A4E5u, 0x373857A1u, 0x39570E69u, 0x90C2A788u, 0x0107F860u, 0x2206DBB9u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x07B03E21u, 0x1DDF44E2u, 0xDB95A0F7u, 0xBE8CCD37u, 0x74BB9598u, 0x4BCF58E6u, 0x5164AE16u, 0x7E65B7A4u, 0x078AE284u, 0x971AED7Fu, 0xC470981Eu, 0xD1EA88F7u, 0x4265531Eu, 0xA3B0A0C4u, 0x5BF67171u, 0x6343943Fu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xEAAA4ECCu, 0x1FA8B985u, 0x7F086249u, 0x30EC08F0u, 0x6346918Eu, 0xF52A65A6u, 0x0C918124u, 0xA04ACBF7u, 0xEE662836u, 0x54E46027u, 0x2828E2ACu, 0x8CE449A8u, 0xFAF5D824u, 0x26130310u, 0xB7F65ECFu, 0x3381F937u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x5FDD5B8Eu, 0xE9E5A4B4u, 0x5AC2207Eu, 0x32A54FE7u, 0x333C295Du, 0x351EBFCEu, 0x921F248Au, 0x46A99B8Fu, 0xB5FD295Bu, 0x1B1BE322u, 0x1736CA9Du, 0xE635B57Cu, 0x9B022FF4u, 0x4F8FD6EFu, 0x05055FF3u, 0x80A85D60u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x99510CA0u, 0xAC22CC6Au, 0x012E90C3u, 0x8DE3408Eu, 0x61A823CFu, 0xB311F680u, 0x803D8201u, 0xEAAD838Du, 0xC0A4C6E3u, 0xB353831Bu, 0x3C047157u, 0x37714931u, 0xCCB8F86Au, 0x116EAA2Au, 0x78B7A3EAu, 0x1483FD64u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x1B59F739u, 0x2AF2293Au, 0x18835DA8u, 0xF672236Bu, 0x3E404B69u, 0xA8A74698u, 0x2355AFC4u, 0x8D127DF1u, 0x81D77E28u, 0xABC751EAu, 0x6BE11492u, 0x958A4D86u, 0xD12C85EDu, 0xD48BE9FDu, 0x012FC41Eu, 0x97935B87u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x91724031u, 0x5AEC0EEBu, 0xF448219Bu, 0xBA6CECF1u, 0x7832F476u, 0xCE68739Fu, 0x2111E4CCu, 0x9317EE4Au, 0xAB125E4Au, 0xE697AFFFu, 0x4E94DDB1u, 0x57114A23u, 0x631C62CEu, 0xBBBCF9F3u, 0x445C452Fu, 0x918A98D8u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x1C95A8A8u, 0x1BC61640u, 0x1102E60Bu, 0xC130FBC2u, 0x5053B084u, 0x1D342C75u, 0x25B21C34u, 0x19861A2Du, 0x7147B5FAu, 0xD774C3DBu, 0x2109C779u, 0x0B29A12Du, 0xFDC5ED4Du, 0x41AE961Du, 0xFDC96E49u, 0xF613F752u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x67A11C68u, 0xCFD0ECE5u, 0x15256C72u, 0x9C705C38u, 0x98EC7399u, 0xF4F3F2F1u, 0xCC08A8D0u, 0xFE9D7FA3u, 0xAC775934u, 0x6AF98057u, 0x2B691037u, 0xD8815774u, 0x6718CBFBu, 0xC88EFEA8u, 0xECC561F9u, 0x6D07065Bu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x46728A53u, 0x4EFC34D0u, 0x1A31D626u, 0xEC079722u, 0x37566CBEu, 0x0C6C57E1u, 0xFD30AC82u, 0x72DAAD87u, 0xD0CDEB57u, 0xDC140C15u, 0x783E4658u, 0x98D15FF6u, 0x34E2C60Bu, 0x7B46E2DBu, 0x599640FDu, 0x2E516C13u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x45BDE1F1u, 0x1C965119u, 0xC7BD998Au, 0xCCBDE32Bu, 0x1C76C612u, 0xBC44431Du, 0x1C6E4859u, 0x5BBF7F98u, 0x51C18F70u, 0xC962921Bu, 0x9C70441Fu, 0xCD3131E0u, 0x2DE197D9u, 0x62E94E44u, 0x5A5EB175u, 0x317FA790u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xB68B3E1Au, 0x08EDF7F0u, 0x9E2A6009u, 0xDFECD961u, 0x9659AF88u, 0xF97AAEAFu, 0x7FAE1965u, 0x2FEA335Du, 0x35460A85u, 0xF3AC0B45u, 0x3192D270u, 0xB37199C5u, 0x920DFD4Cu, 0x93B38DC7u, 0xD43CDD99u, 0x6531A41Fu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xFA2A5699u, 0x96EE401Eu, 0xA7953FB7u, 0xF273E31Au, 0x4AE6D444u, 0xF298B42Eu, 0x75985102u, 0xA1B80FA8u, 0x7441B73Fu, 0xA75DE992u, 0x727D30EEu, 0x12C5BD05u, 0x87AFB1F4u, 0x05D903FFu, 0x3A29A2F4u, 0xC0E23F26u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xD2813388u, 0xA96CFBBBu, 0x8CC5EFE9u, 0x9D3CBD45u, 0x3EE1C114u, 0x914C5E8Du, 0x2591A238u, 0x0CFF6AD0u, 0x5494C9C4u, 0x1051A6DEu, 0x956BFF17u, 0x900D8D41u, 0x0CD156A7u, 0xA56EC253u, 0xF4EE71EEu, 0x5067045Cu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x1A554EE5u, 0x522AC984u, 0xF7665431u, 0xC4FAFB80u, 0xB67BB208u, 0x82A5D15Fu, 0x3AD4F3B5u, 0x017BF0BCu, 0xCC4C4F5Du, 0xA063FB82u, 0x03564FA8u, 0x06778E19u, 0xE67C3D88u, 0xEFED7192u, 0x25BF7F20u, 0xA3DDFA15u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xDEB0C0A9u, 0x46C11194u, 0x73B4A86Eu, 0xEC863394u, 0x5770BCC9u, 0x52C25BF6u, 0x909E0082u, 0xB614E6D2u, 0x8A2D2FA2u, 0x58924CA1u, 0xB4544416u, 0xFB73C9E0u, 0xB38140E1u, 0x8B345D38u, 0x0C77F127u, 0x48991399u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x07A00244u, 0x37492747u, 0x78502AB7u, 0xC03EF3CEu, 0x232F6618u, 0xCC08AC33u, 0x8A99D639u, 0x51060C31u, 0xAC9C41C6u, 0x1D168B8Eu, 0xAFE5060Eu, 0x4C49D294u, 0x4AC55531u, 0xEAECB4C4u, 0x12E22242u, 0x3989B812u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x3702A3CBu, 0xE7BCA97Bu, 0x0ECA9B33u, 0xC8E74AA1u, 0x5D973992u, 0x11EC0F4Au, 0x04FE8609u, 0x780D2BE0u, 0x24901008u, 0xEADBEC91u, 0xF7877B61u, 0x72B427CEu, 0x7CEED385u, 0x68C84D6Du, 0xD66BDDE9u, 0x4B5A75D9u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xD51CC9A1u, 0x94C81466u, 0x460C1B6Eu, 0x6C88B4E5u, 0x4DE69F60u, 0x1F279D7Cu, 0xFD42452Bu, 0x9FAC8D60u, 0x8222B56Bu, 0xD3C799DBu, 0xA4970D2Fu, 0x9E38EB08u, 0xF1FF4F24u, 0x21045AAEu, 0x02556649u, 0xD638C82Fu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x34E672BDu, 0x598A098Du, 0x9753082Cu, 0x84E57FF4u, 0xE39EA3E6u, 0xAAC5235Cu, 0x7F38D658u, 0x66ECB08Fu, 0x97FF93C1u, 0x0E947336u, 0x68D60FE0u, 0x8B212BEEu, 0xF8B19103u, 0xB3A90ED6u, 0x8C7A9486u, 0x0BFACA11u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x1562C8CBu, 0x3DC60568u, 0x2894F1B9u, 0xF645B5AEu, 0xDC00D6CBu, 0x10A388EAu, 0xC231FFE7u, 0xF4921953u, 0x1E945DBEu, 0x45A8524Du, 0x3257645Bu, 0xECE3DE8Bu, 0x67ACD21Cu, 0xB4CB7E29u, 0xF2166449u, 0x169CE467u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x51793532u, 0x32090419u, 0x32508008u, 0x6503CC05u, 0x458F8A82u, 0x1F421F7Au, 0x8713A813u, 0x69F45A99u, 0xDC618E8Cu, 0x87C69F9Fu, 0x32C8F2C5u, 0x76BCF242u, 0xD181ECA9u, 0xADCDBDD1u, 0x34040229u, 0x1E432567u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x2FBEC172u, 0x08A67222u, 0x0F81B216u, 0x44ECD12Du, 0xA6A9512Au, 0x9D3A9453u, 0x01DF2C7Du, 0x421A6180u, 0x8356CFEDu, 0x7A1D8256u, 0xDDC60C63u, 0x889E4E3Bu, 0x19C6508Au, 0x76A842C0u, 0xB046AAE9u, 0x3454257Eu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x64A4C257u, 0x671497EAu, 0xB56865E7u, 0xE3ABD2E1u, 0x25D157DCu, 0x0938A487u, 0x0092B1BDu, 0xC06B9DF4u, 0x0AD17D36u, 0x91A780E5u, 0x7D477A2Fu, 0x6BC9F40Eu, 0x54610DE7u, 0x70433D82u, 0xC1E2AA39u, 0xB7E10C22u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0xADC1BB05u, 0xFC7D64D3u, 0x707D41ABu, 0xCECEBC4Du, 0xCAA779DDu, 0x2C1341F3u, 0x03B71684u, 0x4BCAB32Du, 0x14C8D243u, 0x80371C74u, 0xC659480Au, 0x7248DDD6u, 0x739B0B86u, 0xC1505367u, 0xD31AFAF0u, 0xB2F0FC70u};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0xC38A2A24u, 0x4FAE3A8Au, 0x64514C19u, 0xFEABA65Eu, 0x39F407BBu, 0xAE2BF84Fu, 0x77CFA9BCu, 0x8A360B8Fu, 0x6F62D9C1u, 0x36FCCA24u, 0x67AB367Du, 0x0A6796E3u, 0x57CA2B81u, 0x721CE235u, 0xC963805Du, 0x08162468u};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0xA2B6FF75u, 0xF4D1C4D7u, 0xC427E928u, 0xA0E19627u, 0x2517AA42u, 0xC0FA9BD1u, 0xBA3C2792u, 0xB64963CBu, 0x52382B2Du, 0x416413B7u, 0xC573C0F1u, 0xD433E6D9u, 0xB9D81267u, 0x55A088C4u, 0x16186A9Au, 0x8FF37B30u};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0x064AADBEu, 0xF7DF1FBAu, 0x164EDE1Au, 0x7993D500u, 0x72F0B5C4u, 0x6B37AC1Au, 0xE831C714u, 0x72D4E5F3u, 0xD440714Cu, 0x7A567246u, 0x83FBFD18u, 0x8C7E0AD5u, 0x83AD512Eu, 0x68ED7CD3u, 0xA6F1A1C4u, 0xA38D0232u};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x27544F85u, 0x601D635Bu, 0xE14EEB5Fu, 0x37EFA00Du, 0xE6B06F18u, 0xB587769Cu, 0x82A0C395u, 0xA454AB80u, 0xDD5EF306u, 0xFD5CF2CEu, 0x10873FAFu, 0xB90EA590u, 0x44284C06u, 0x25D4F2E9u, 0x1F183DB4u, 0x3E8720BFu};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0xCFF1F9A7u, 0xCBFDB00Bu, 0x61484CD3u, 0xD942A47Bu, 0x8A1F9313u, 0xB9DD9A42u, 0xD50DC525u, 0x46A8BD64u, 0x639CE65Fu, 0x29EC8DB4u, 0xF4442AC1u, 0x6C3A2E8Eu, 0x8188FBB5u, 0x37C08340u, 0x431819DBu, 0x46146452u};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x87726D91u, 0xA926B9A4u, 0x17DBF6F4u, 0x524A0728u, 0x92130B2Cu, 0x8A7A3433u, 0x3BF78607u, 0xB216F624u, 0xAB8AB549u, 0x5A5E17AFu, 0xDC9F3498u, 0x145525A2u, 0x638F4502u, 0x9277D25Du, 0x5CB9F864u, 0x1BD82240u};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x401DA735u, 0xDD180232u, 0xAF1182F0u, 0xF138D561u, 0x73E41131u, 0x8207DEC8u, 0x8DA40F76u, 0x212139B7u, 0x597F27D6u, 0xA7EAF3D4u, 0xE021EC08u, 0x2C0DB71Fu, 0x5E018251u, 0x080A64EFu, 0x8F4539A1u, 0xC081084Du};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: N=4, K=4, base=+0x100, stride=16 ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(3, d1);  /* tr3 ngau nhien */
    ct_set(1, d2);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x100, stride 16 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 512u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: N=3, K=3, base=+0x340, stride=24 ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(3, d7);  /* tr3 ngau nhien */
    ct_set(1, d8);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 832u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] K=1: moi hang chi 1 phan tu 32-bit ---- */
    ct_set(0, d9);  /* tr0 ngau nhien */
    ct_set(3, d10);  /* tr3 ngau nhien */
    ct_set(1, d11);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1024u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] N=1, K=2: tile 1 hang x 2 phan tu ---- */
    ct_set(0, d12);  /* tr0 ngau nhien */
    ct_set(3, d13);  /* tr3 ngau nhien */
    ct_set(1, d14);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 2 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1152u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x480, stride 16 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1280u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x500, stride 0 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1984u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x7C0, stride 16 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x100, stride 16 */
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
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han N=9 -> illegal, khong truyen du lieu ---- */
    ct_set(0, d27);  /* tr0 ngau nhien */
    ct_set(3, d28);  /* tr3 ngau nhien */
    ct_set(1, d29);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1536u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 - base +0x600, stride 16 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1792u; register uint32_t b_ asm("t1") = 0x00000014u;
      __asm__ volatile(".word 0x146289ab" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr3, (t0), t1 - base +0x700, stride 20 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1462842b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlbe32 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
