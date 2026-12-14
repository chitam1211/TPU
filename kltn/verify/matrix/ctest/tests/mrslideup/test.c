/* =============================================================================
 * Test C lenh : mrslideup
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mrslideup md, ms1, imm3
 * Ngu nghia   : md[i][:] = ms1[i-imm][:] neu i >= imm, nguoc lai 0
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xA56CAF15u, 0xC225D04Fu, 0x2C83B4CDu, 0x23CFF1A3u, 0xCF8077E5u, 0xF4A9CAAFu, 0x333B825Eu, 0x276F3316u, 0x8FF4C95Fu, 0x7F49E006u, 0xBD18B157u, 0xC89C36FCu, 0xCDB687B5u, 0xBE022175u, 0xFD6AAD16u, 0xC963146Bu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xDD4AB119u, 0xB824AF60u, 0xF5939AF8u, 0x0F274639u, 0x1C67E185u, 0x4C2C06BEu, 0xD01A601Fu, 0x675C0545u, 0x5537E5A1u, 0x27CA30AFu, 0xFAE3084Eu, 0x1115FAC2u, 0xB8E6049Eu, 0xE4BF2EC8u, 0x44E54AA8u, 0x3C6B6CA0u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xD1A7BB32u, 0x7AD148E2u, 0x353288D7u, 0x00798B9Fu, 0xA81F3DFFu, 0x2347D87Cu, 0xAE3DF15Bu, 0x1A04D02Bu, 0x723527D6u, 0x8879762Cu, 0xBAA96154u, 0x35BA5F08u, 0x1A51D694u, 0x678C523Cu, 0x5F0BD250u, 0x1B03F1A2u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x28A9D585u, 0x875B2F27u, 0x3A511583u, 0x24BF07A9u, 0x48EBF536u, 0x46790213u, 0x4B77D8A0u, 0x71007D6Du, 0x983EE32Fu, 0x2D7AB7C2u, 0x615CBFFFu, 0x25E719AEu, 0xD006B0B3u, 0x00096FD4u, 0x4719C3DCu, 0x2D2946ECu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xFA1E0ED5u, 0x4C3022E8u, 0xCE1FCB5Fu, 0xC2B144B5u, 0xCA172FB0u, 0x0064F60Fu, 0xB34D03E9u, 0x32E80007u, 0x654738EAu, 0x9B64D59Bu, 0x7C0CB80Eu, 0xFF295EF0u, 0xF4D40A64u, 0x233AFD05u, 0x2159B0FDu, 0x76F0A243u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xC3AC1D5Eu, 0x2A0BBE8Fu, 0xD1C18254u, 0x8E1D5DAAu, 0x06A5C06Du, 0xB42B0EE4u, 0x7B1E7484u, 0xECD628BEu, 0x3161DC03u, 0x287F654Fu, 0x73D9F5B4u, 0x1B1DA713u, 0x998252E6u, 0x981F0B55u, 0x9A5923BDu, 0x460D9C6Bu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xC00224C4u, 0xD5C590A7u, 0x4E811149u, 0x890A8ADFu, 0x80DC28B0u, 0x339D07B0u, 0xEF0AB5DBu, 0xD381C098u, 0x433799B5u, 0x96E6D0B0u, 0x80633A40u, 0x66F57ACBu, 0xD3336793u, 0x5150739Cu, 0xFD92846Cu, 0x99938612u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x56EC6BE8u, 0x846637CDu, 0xC23B0749u, 0xA504D901u, 0x871B4A9Au, 0x79BB23E9u, 0xF25B5D0Cu, 0x8D03BDE5u, 0xEB851263u, 0x5A850510u, 0x69E9E111u, 0x764D7876u, 0x5157052Du, 0x4A028E0Au, 0x695230BAu, 0xA741DF8Fu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xAC2DE036u, 0x6CA63FF5u, 0x7E482BBBu, 0x6345AED9u, 0x6F338938u, 0xA54F4BD5u, 0xD4023FA1u, 0xD0D9D164u, 0xDFB585DCu, 0x56604E8Au, 0xD130765Cu, 0xC877AA35u, 0xDF1AED23u, 0x3107C052u, 0x5E2E67E5u, 0xF947C0F7u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xCEBE14DBu, 0x616FA044u, 0x767DFBA0u, 0xEA41649Bu, 0xA8046949u, 0xF26D9108u, 0x2C81CF4Fu, 0x2CEFC371u, 0x8957FC9Bu, 0x132C0CB3u, 0x2492CD25u, 0xC3C6D853u, 0xDD3ED123u, 0x7B90AFAFu, 0x6012889Du, 0x9D62E194u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x174BF0C9u, 0x08794D20u, 0x502DB508u, 0xED99B82Cu, 0x0C7FE805u, 0x1F21C8DBu, 0x41C408FFu, 0x6FDC0B9Cu, 0x79DEE656u, 0x86D637C8u, 0x552BC2DCu, 0x3E1B2E23u, 0x97B6E4F2u, 0xC35BDFB5u, 0x696879CFu, 0x2BC264F3u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xD36120ABu, 0x26766EA3u, 0xC5B0BB4Bu, 0x6C5DD828u, 0x905D5729u, 0xC02B2FC5u, 0x68A890A8u, 0x729D1B62u, 0xDF284BC9u, 0x2531F7B0u, 0xFF952994u, 0x155F9520u, 0xD5DB67E1u, 0x5224C0DFu, 0x709023B6u, 0x703E9BA8u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x1289CE41u, 0x89856255u, 0x2498227Cu, 0xD43599D2u, 0xD05FCED2u, 0x859F2B55u, 0x70B76BFCu, 0xFF7D46E8u, 0x7E8C6CDAu, 0x4341098Fu, 0xFC65E94Du, 0x1A7077C6u, 0xA4113939u, 0xC0517E74u, 0xA07DAF41u, 0xEAF747FEu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xAE981F57u, 0x34E0A58Au, 0x030324B2u, 0x001CBE72u, 0xD396B700u, 0x61CF4ED5u, 0x1B0398F2u, 0x5BED6778u, 0x2A45BB7Bu, 0x0568DE26u, 0x3DCF277Fu, 0x95883ED9u, 0xA2DF3866u, 0x788B6B71u, 0x0D029CF7u, 0xDBC12A3Au};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xA573C8A7u, 0x46B146B4u, 0xA018EC6Eu, 0x8A098E9Du, 0x4B36A0F1u, 0x1FE21E93u, 0xBD7037B3u, 0xFF7FC918u, 0x7FF4506Au, 0xF1917B1Du, 0x7765B637u, 0x40665028u, 0xA54E558Eu, 0x6BF909A8u, 0xF40F9BEFu, 0xC8790829u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xAD20F104u, 0xEFC30200u, 0xEA8E09C9u, 0xA9F7AA94u, 0x23826932u, 0x7680A2C1u, 0x0B2F12E0u, 0x43DE0A30u, 0xEC34F519u, 0xFB554C3Eu, 0x472533F0u, 0xDC8D05D3u, 0x42E7EE4Au, 0xA518FBB7u, 0xE94C1C33u, 0x0300E2D5u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x612169C2u, 0x2DB94092u, 0x068377BAu, 0x51BE5915u, 0xF7EFAAFBu, 0xCCA4DFE2u, 0xD5B4AF41u, 0x3D1045D7u, 0xDF7F7951u, 0x2F5DBFA0u, 0xE9296181u, 0xD5F831BCu, 0x048C9E99u, 0xAEE2AE7Du, 0x3606A59Du, 0xC0E6B3F5u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x9D80A9A5u, 0xD61B0D04u, 0x488BC4DCu, 0x7417C72Cu, 0x2AC126D7u, 0x8A53FBDDu, 0x6E689FB5u, 0x7E3B4AFAu, 0x33C4A510u, 0x71F1CEDCu, 0x4829FAF6u, 0xF2FE5741u, 0xDB460044u, 0x23F3BB16u, 0xAF1FC2C2u, 0xE94EB902u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x65B2DD6Eu, 0x8E2536FBu, 0xEEF5A519u, 0x389E16AEu, 0x15A85E54u, 0xF21CA8EAu, 0x3FA3F2FBu, 0x977BCF2Du, 0xE064229Eu, 0x6E77B3D6u, 0x9BE688DDu, 0xBBC89B9Cu, 0xE0957A0Cu, 0x2EC446B4u, 0x391257A5u, 0xA83CA39Fu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xD7B35435u, 0xFD95C8F0u, 0xAE8263FFu, 0x3062BEFAu, 0x6E0B4849u, 0xD2EE9614u, 0xA173BDC2u, 0xCDBAA70Au, 0x0A31C19Bu, 0x5B2DB84Bu, 0x8AD9188Du, 0xB801FDFFu, 0x7612E500u, 0xA20816DEu, 0x70EE4B74u, 0x496F8217u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x7B4B24A4u, 0x4DC04763u, 0xDDF91F6Cu, 0x32498510u, 0x36DEDB8Bu, 0x580455A0u, 0xB1F28F23u, 0xD99F48F3u, 0x4CEA75EEu, 0x7B21979Du, 0x6105B061u, 0xFD921FFEu, 0x5DE04FB5u, 0xF04047F8u, 0xA4D2802Bu, 0x44985B12u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x5D4D1E4Cu, 0x53B5EB5Eu, 0x1D3F806Cu, 0x51922370u, 0x2366C34Eu, 0x911C7D86u, 0x585AD5D5u, 0x92A105CDu, 0xBAD630DCu, 0x0C16042Fu, 0x8CF7130Du, 0x5D4B2602u, 0x27A25D60u, 0x240CC5E5u, 0xBD262F3Fu, 0xF1A01401u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xF27AAFCBu, 0x9641DC59u, 0x2449CDEAu, 0xE35B0BEEu, 0x52448E97u, 0x52B3A41Fu, 0x30A2F8C7u, 0x4EF1CE3Du, 0x6E837298u, 0x2EB4D6AFu, 0x8B2127E1u, 0x932AE829u, 0xA61DEB51u, 0xC6808715u, 0x91E41D01u, 0x35588C52u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x66A1502Du, 0x8CCCE9C2u, 0x2AE0E24Eu, 0x98C17490u, 0x78A9BFE7u, 0x0322C816u, 0x333DFB9Cu, 0x604AEDDEu, 0x317D2FAFu, 0xA7EB3066u, 0x9B0A1ABEu, 0xA168AB29u, 0x778AD91Cu, 0x591DC674u, 0x0A57E52Eu, 0x1299F5B6u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x00F6BC93u, 0xEC4C7D37u, 0x8CC8B66Bu, 0xC471587Fu, 0x32A6497Cu, 0x2960EA5Bu, 0xB8558180u, 0x9727761Bu, 0x80427921u, 0xC5D79FE7u, 0x857CB9B0u, 0x62EBCF4Eu, 0x3270795Cu, 0x827AF97Bu, 0x48E48FA1u, 0xB5047423u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xE4E66936u, 0xAEDDFED0u, 0xEB965A09u, 0xD0569CB2u, 0x57D37433u, 0x4BF22CC1u, 0x39A3596Du, 0x1799D21Au, 0xFA4FE5B6u, 0x2B1A02A2u, 0x4EFC753Du, 0xD3AD63C1u, 0xA98E6034u, 0xBEF99247u, 0x6591B028u, 0x0467D6B0u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x2E997004u, 0xBE1E01E4u, 0x9B97DA33u, 0x2BB953F8u, 0xA2C4470Au, 0x2BD5308Du, 0xE82ACD8Bu, 0xE41BD43Fu, 0xFA980F4Bu, 0x210B40F2u, 0xD00EAA53u, 0x2F6B9838u, 0x99222D11u, 0xEA242579u, 0xF36FE3B9u, 0xB592503Fu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x24E3BE60u, 0x9389AACCu, 0x20DE2882u, 0xAF05B75Fu, 0x9C45FF73u, 0x2F5BDEEAu, 0x31A33C02u, 0x58F649F7u, 0x03559D0Eu, 0xBE22EF04u, 0xF8DD1D96u, 0xD9A42824u, 0x40E91326u, 0x73C59916u, 0x341FE96Eu, 0xD35BF96Cu};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x504CBAE2u, 0x974AAD76u, 0x3BA42430u, 0x9E2D6ACCu, 0xD8B06876u, 0xB735146Fu, 0x39E31500u, 0xD54435C9u, 0x7E8C7E6Cu, 0x95A2E488u, 0x09B753DFu, 0x96E2A8BAu, 0x1C91B8FFu, 0x671BDB7Fu, 0x70218824u, 0x84BB2B6Fu};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0x0BCF8C39u, 0xBD1098BAu, 0x159E632Bu, 0x247DAD2Fu, 0x6C9FDB08u, 0x4501676Bu, 0x7A168CB7u, 0xD92E3B99u, 0x9E030E84u, 0xA209475Fu, 0xBA19B472u, 0x7353C402u, 0x9DC5F56Au, 0x4E1636AEu, 0x673BD57Au, 0xA5D29BF8u};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0xE6FCCB5Fu, 0xFB292E3Bu, 0xB4D70A16u, 0x373D93BCu, 0xEF02FE62u, 0x45A3E4F5u, 0xC26A0A39u, 0xE239D7B9u, 0x98536A0Du, 0x9B0A908Au, 0xAA13A3ABu, 0x1EC06978u, 0xAAF908B1u, 0xB35FE413u, 0x1CEBCC12u, 0xFA4B58BEu};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0xBC60FB2Du, 0x6EF98797u, 0x2E69519Du, 0x79D729DEu, 0xEAB667DBu, 0x0412ED83u, 0xBF96E3DAu, 0x316E2588u, 0xC5FFE44Fu, 0x93AC4E32u, 0xFBBE7E5Cu, 0xFC73A8F4u, 0xA69BFF48u, 0xD98AE4CDu, 0x58217F5Cu, 0xDC8B09DFu};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x06B61940u, 0x755E1F71u, 0x319BF522u, 0x95AA3DC4u, 0x0BC1E0E6u, 0x94CE2CBBu, 0x488F2D22u, 0x590F73AFu, 0xDAD6AF64u, 0x0628D1BCu, 0x282427A0u, 0x369D0649u, 0x65F40884u, 0x285D96A2u, 0xF2F2469Du, 0x33FC0B21u};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0x5792B7BEu, 0x3F07C0A0u, 0x6491E941u, 0x256DBA4Bu, 0x6E7140EAu, 0x5283DCD3u, 0xB6CB8985u, 0xA19AC47Eu, 0xA60242C6u, 0xC2BF88DDu, 0x6636121Eu, 0x96D7D9B6u, 0x35E43610u, 0x2756D108u, 0xA22ABE2Eu, 0x20DB018Au};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x7DDEAB82u, 0x1998DBF4u, 0xCE5C4931u, 0xA4B1E6A5u, 0xBADCDDBFu, 0xD708924Cu, 0x1A32ACF2u, 0xC0BFC7B1u, 0x86FCE040u, 0x61BC924Du, 0xA93E0884u, 0x071BFB23u, 0x32D5C1F6u, 0x5E86A534u, 0xB486FAB1u, 0xE00F83EDu};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x1598E496u, 0x150DA8B0u, 0x6DDF2B2Bu, 0x9C2C1DD1u, 0x942EDFCFu, 0x1F951AB7u, 0xE99CBF26u, 0xF291EFF0u, 0x2E4218B6u, 0x90F16DBBu, 0x7CFECF16u, 0x3A26A258u, 0xA2E0AAB9u, 0x743740B4u, 0x8FA0DFE0u, 0xE952FB02u};
static const uint32_t d36[16] __attribute__((aligned(16))) = {0x677371E2u, 0x868B5982u, 0x1E72BB8Eu, 0x2585AFAEu, 0x516430E0u, 0xC9A8C194u, 0x361FDEFFu, 0x2EAAB614u, 0xF925B986u, 0x671D4D69u, 0x587E53A8u, 0x922C4A0Eu, 0xBDA4D073u, 0x8B8FEAFBu, 0xCDC05F6Cu, 0x863D84A0u};
static const uint32_t d37[16] __attribute__((aligned(16))) = {0xA45E840Fu, 0xA0D38300u, 0xC5171A36u, 0x4179CDA4u, 0x636CEA9Cu, 0x494C151Eu, 0x0B4622B8u, 0x9068BA80u, 0x88CA8F9Fu, 0x6198A5CEu, 0xD17F56B1u, 0x209323F4u, 0x4B06D541u, 0x7339AAAAu, 0xF4F840A8u, 0x08CE0586u};
static const uint32_t d38[16] __attribute__((aligned(16))) = {0xCB716E38u, 0x76BDEE2Bu, 0xBC24EBF5u, 0xB8671500u, 0x1DC8A069u, 0x8DBB2051u, 0xE1DCC235u, 0xD15C4A9Au, 0xE1C05901u, 0x6C6ED3A2u, 0xC54F875Fu, 0x69584736u, 0x51AD1C9Bu, 0x3896AB07u, 0xA15F7A30u, 0x8038D220u};
static const uint32_t d39[16] __attribute__((aligned(16))) = {0x18BECB60u, 0x10B1CA4Bu, 0xC255C15Fu, 0xEDB0BD68u, 0xB89841C3u, 0x239D8B43u, 0x06422511u, 0x70F4F562u, 0x3DC66EEFu, 0xA0111449u, 0xEBB3FBBDu, 0x729F7CA7u, 0x9323E3DFu, 0x9377CF30u, 0xEBC0D203u, 0xD8D30F86u};
static const uint32_t d40[16] __attribute__((aligned(16))) = {0x76444DD5u, 0x1E5ACD5Du, 0x14CFD92Bu, 0xBE2F8267u, 0xA92543B0u, 0x1A812173u, 0xE0FE9EA9u, 0x76496616u, 0x70309AD3u, 0xD3A66593u, 0x1C55C1E6u, 0xE800177Eu, 0xE8BDA0ACu, 0xC6424648u, 0xCABA7C11u, 0x9A079EB5u};
static const uint32_t d41[16] __attribute__((aligned(16))) = {0xA18E5C71u, 0x9E3AFEE1u, 0xD6ACCD70u, 0xB2CFB95Eu, 0xA82C907Au, 0x7DC7E7AEu, 0x5CD81D34u, 0x0009310Du, 0x11A4A285u, 0xC290DAB1u, 0x5CFA7847u, 0x36D2AD26u, 0x1A04636Bu, 0x890B52E3u, 0x64D5A449u, 0xC871425Eu};
static const uint32_t d42[16] __attribute__((aligned(16))) = {0xFFCE212Cu, 0xE6F7E0D6u, 0x57FF7E86u, 0x6117D17Bu, 0x2FC89E99u, 0x6D2F3CA5u, 0xA33BE916u, 0xE11F4C8Du, 0xD188A3C7u, 0xE15D18FBu, 0x70C5544Bu, 0xBDCCF52Cu, 0xF0C13FBBu, 0xB94F926Cu, 0xA5156B14u, 0x665AAAE4u};
static const uint32_t d43[16] __attribute__((aligned(16))) = {0x0FA575EBu, 0x54A04968u, 0x467050D8u, 0x48537F04u, 0x4AC80E8Eu, 0x7376A18Cu, 0xBF2680E7u, 0x0C47CA6Au, 0x555C9F14u, 0xD4B64090u, 0x1DEEF6B4u, 0x517D52B3u, 0x124C416Bu, 0xE4FF775Eu, 0xEE64E170u, 0xF8A362E0u};
static const uint32_t d44[16] __attribute__((aligned(16))) = {0xAC3D202Bu, 0xAD65E0B6u, 0x39DF2AADu, 0x7238AAC5u, 0x6E5A3659u, 0xDB921426u, 0x1D210577u, 0xFADE27F8u, 0x350A1B77u, 0x5CF489BFu, 0x64358699u, 0xA4E4ABAAu, 0x0D54A27Du, 0x966746E3u, 0x44DCC10Bu, 0xAEDEE793u};
static const uint32_t d45[16] __attribute__((aligned(16))) = {0xBEE84015u, 0xE48B6B3Eu, 0x18D6E45Eu, 0x3E6DDE2Du, 0x1F606B9Au, 0x995A1F1Du, 0x0323D15Fu, 0x181C1684u, 0xE1C1CE33u, 0x67214CDBu, 0x9DD637D4u, 0xAF3CF7D9u, 0x0A2C2BB6u, 0x914AAC2Cu, 0xB05F7644u, 0x31340403u};
static const uint32_t d46[16] __attribute__((aligned(16))) = {0x1604E944u, 0x0DDDA000u, 0x99397093u, 0x0B332FC6u, 0x4EFF1BD3u, 0x7552305Du, 0xFC3734F8u, 0xE2716E4Bu, 0x0AA0CEB8u, 0xE08E571Eu, 0x2D8F5074u, 0xF666A5BDu, 0xF1FB828Du, 0xA0E9FC2Du, 0xE058FD17u, 0xC0CDA914u};
static const uint32_t d47[16] __attribute__((aligned(16))) = {0x7224721Bu, 0xD2CE7CC6u, 0xA2E92129u, 0x0009836Bu, 0x32415332u, 0x23AD20D7u, 0x57E2D588u, 0x70006767u, 0xDCED9641u, 0xCC47B22Eu, 0x10032C0Cu, 0xB88BE41Fu, 0xC8DA488Du, 0x9BF00CD8u, 0x8828DD93u, 0x3536789Eu};
static const uint32_t d48[16] __attribute__((aligned(16))) = {0xB289D8F9u, 0x53715CA7u, 0xE92E697Bu, 0x15C4C020u, 0x48E05DA3u, 0x79EA6A62u, 0x79342561u, 0x9B23DE6Eu, 0xAB07403Au, 0xA64C14E4u, 0x41016E46u, 0x7CDAB4FFu, 0x419B6768u, 0x48B37CEBu, 0xD02B9C89u, 0x929C77A9u};
static const uint32_t d49[16] __attribute__((aligned(16))) = {0x7CED47B1u, 0x497FA0C7u, 0xF9AB14A1u, 0xFE516F69u, 0x29FB24C4u, 0x74D1D5E6u, 0x319A0649u, 0x9CF45CE0u, 0x026B2BB6u, 0xDB53E897u, 0x51351E8Bu, 0x2DE3C858u, 0xAE293835u, 0x4EE06252u, 0x189A687Fu, 0x950411B9u};
static const uint32_t d50[16] __attribute__((aligned(16))) = {0xF546CBBEu, 0x6E038B5Bu, 0x3D11424Du, 0x399F470Fu, 0xA4E25A76u, 0x7974C78Eu, 0xA7EA5D97u, 0x23B23294u, 0x9D3F16CFu, 0xB8569F5Cu, 0x79F05639u, 0x7FAAE1E7u, 0xD3721FD9u, 0x994818ACu, 0x5FF2736Au, 0xC32DE729u};
static const uint32_t d51[16] __attribute__((aligned(16))) = {0x5A587394u, 0x055DF92Fu, 0x41FFA3B6u, 0x9CEA6600u, 0xDA4DC177u, 0xDCF0F3E7u, 0xA817F3EDu, 0x12B9665Cu, 0xAE2C00E0u, 0xC6DE3ABDu, 0xC29B1758u, 0xA748F468u, 0xCEA23130u, 0x03BB2166u, 0x0DBD3397u, 0x0866C3A1u};
static const uint32_t d52[16] __attribute__((aligned(16))) = {0xDE882C56u, 0x35BDFE40u, 0x48F777F2u, 0x5933521Au, 0xD1BB4539u, 0xCCDCE11Bu, 0x927E32CEu, 0xE8BA3D40u, 0xE338094Fu, 0xE0B8576Au, 0x1561EFC1u, 0x059C2977u, 0x9878F587u, 0x8A9E43F9u, 0xF4550BD9u, 0x0C577291u};
static const uint32_t d53[16] __attribute__((aligned(16))) = {0x6ADA5018u, 0x286B2249u, 0x0D4302B1u, 0xF780A4B1u, 0xDD05581Au, 0x5486F15Cu, 0x3949B7BCu, 0x311D01A9u, 0x5CCE9E22u, 0xA43C74B0u, 0xD14BD155u, 0xF8D67485u, 0x113F3160u, 0xFFB2C182u, 0x316309CAu, 0xE117563Du};
static const uint32_t d54[16] __attribute__((aligned(16))) = {0x3DBFD133u, 0xFC4796D7u, 0xB8371AC2u, 0xBBFEEF9Bu, 0x0428EC31u, 0xE91F93C3u, 0x532BA585u, 0x7797C35Fu, 0x49CC415Cu, 0xF5EFF3F8u, 0xB3A4275Cu, 0xC79D5481u, 0x8D3E070Du, 0x036C1851u, 0x4D3ABF33u, 0x09DA95F9u};
static const uint32_t d55[16] __attribute__((aligned(16))) = {0x3EB9A088u, 0x142FF439u, 0x37911AA4u, 0x91460E8Au, 0x87A54B6Au, 0xC3CA5976u, 0x51A67544u, 0x2AE7E346u, 0xBB1C31E3u, 0xBAA10CC6u, 0xA0852BCFu, 0xA2BCAD1Eu, 0x43F73C03u, 0x76C9F68Cu, 0x3E309FF8u, 0xF350DA55u};
static const uint32_t d56[16] __attribute__((aligned(16))) = {0xFFF4F39Du, 0x37CAB338u, 0x23D0BDE2u, 0x876A45BFu, 0x73E38C3Eu, 0xB5BA2DC0u, 0x629F2623u, 0xD020ADD3u, 0x41D7F6CBu, 0x052809ECu, 0x9118CDBAu, 0x0F195F20u, 0xD174B584u, 0x99E9FBC2u, 0x74D7F282u, 0xD2E855B0u};
static const uint32_t d57[16] __attribute__((aligned(16))) = {0xD1195E40u, 0xA8EB5B70u, 0x11286E75u, 0x0FB1C0B8u, 0x5900EC3Fu, 0xA447F21Cu, 0x543091A5u, 0xB8993E99u, 0xAF28A737u, 0xA876DB21u, 0x185D1912u, 0x8D81F53Eu, 0xDD40D066u, 0x164A55A4u, 0x717D7A7Bu, 0x1E21A6DCu};
static const uint32_t d58[16] __attribute__((aligned(16))) = {0xB720DD23u, 0x23E2C3FEu, 0x20423529u, 0xF6C0CFB1u, 0xB2446AA0u, 0xCCBBB8BBu, 0x9E4CC2EAu, 0xE3B84423u, 0xEC1EEE85u, 0x7A84780Au, 0x4D83BE10u, 0x85886A15u, 0x35604CBDu, 0xB483E8D3u, 0x626D9667u, 0xE13619DEu};
static const uint32_t d59[16] __attribute__((aligned(16))) = {0x70C37183u, 0x736E5C6Eu, 0xEA3F87A3u, 0x1FA5DB11u, 0xAFB91062u, 0x73D2DAF0u, 0x9C056CFDu, 0xADB04144u, 0x8FFDAB5Eu, 0xC714E90Bu, 0x47B6E0EAu, 0x110ACF27u, 0x95BCE0C1u, 0x4FDFE750u, 0xA0F8097Bu, 0x2F4216EBu};
static const uint32_t d60[16] __attribute__((aligned(16))) = {0x6859F438u, 0x61AF3C20u, 0xB1707A98u, 0xB560E196u, 0xD3F63E63u, 0xF1538EE1u, 0x9EE53608u, 0x7091F675u, 0x11916278u, 0xDF5F7D73u, 0x80CF6F05u, 0x204E1B0Eu, 0xFAC30E7Eu, 0x7AD15818u, 0xC8AC867Bu, 0x72739E85u};
static const uint32_t d61[16] __attribute__((aligned(16))) = {0x59D36EC7u, 0x29701121u, 0x327B956Cu, 0x0D6D214Au, 0xA55BB5BAu, 0x3F6165FCu, 0x506B39F3u, 0xC30142B7u, 0xF812ED70u, 0xCFFDCC12u, 0x4AD0C22Bu, 0x3C39AFD6u, 0x7502CA65u, 0x6BF7724Du, 0xEE912552u, 0x642E537Bu};
static const uint32_t d62[16] __attribute__((aligned(16))) = {0x838073FCu, 0x72887F89u, 0x2D76FFDEu, 0x39DC7B8Au, 0xDC2F2E9Fu, 0x3D4B0642u, 0xD060FAAFu, 0x336AAEB9u, 0x363F4510u, 0xCAA1DFF3u, 0xB1EBE9A5u, 0x2190E829u, 0x653935A9u, 0x426904C8u, 0xCFAA24ABu, 0x76A4C839u};
static const uint32_t d63[16] __attribute__((aligned(16))) = {0x811BB1DAu, 0x2D7B9D31u, 0x6D71516Au, 0x4E0B3CA2u, 0x51AFF632u, 0xCB868AA0u, 0x66B94173u, 0x34C3B61Bu, 0xE67BD7CCu, 0xFC676081u, 0x950CC864u, 0x297B6B92u, 0x61F5F38Cu, 0x6ECEEEF0u, 0xF5A45F31u, 0x9A933CDCu};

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
      __asm__ volatile("mrslideup tr1, tr0, 1" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mrslideup acc1, acc0, 2" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mrslideup tr3, tr2, 3" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mrslideup acc2, acc3, 0" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mrslideup tr2, tr2, 1" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mrslideup acc2, acc3, 1" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile("mrslideup tr0, tr1, 5" :: "r"(a_), "r"(b_) : "memory"); }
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
      __asm__ volatile(".word 0x6c8200ab  # mrslideup tr1, acc0, 1  [phai bi tu choi]" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    return 0;
}
