/* =============================================================================
 * Test C lenh : mmovw.x.m
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mmovw.x.m rd, ms2, rs1
 * Ngu nghia   : x[rd] = ms2[idx / 4][idx % 4], idx = 4 bit thap cua rs1
 *               thanh ghi ma tran khong doi
 * Danh sach case:
 *   01 [normal] doc phan tu 0 cua tr0 vao x7
 *   02 [normal] doc phan tu 6 ([1][2]) cua acc1 vao x10
 *   03 [normal] doc phan tu 9 ([2][1]) cua tr2 vao x7
 *   04 [edge  ] phan tu cuoi idx = 15 cua acc3, rd = x31
 *   05 [edge  ] gia tri 0x80000000 (tr3[2][3]) -> x29 nhan nguyen 32 bit
 *   06 [edge  ] rd = x0 -> khong ghi GPR (chi kiem tra lenh hoan thanh, trang thai khong doi)
 *   07 [edge  ] idx = 17 -> 4 bit thap = 1 ([0][1])
 * Ghi chu     : Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
 *               rd x5/x8 cua testbench SV doi thanh x7/x29 (x5, x6 = t0, t1 giu rs1/rs2; x8 = frame pointer).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

__asm__(".include \"matrix_insn.inc\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */
uint32_t ct_out[903] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xAFEDC46Eu, 0xA73EABDBu, 0x027DB71Eu, 0xACF6FF6Au, 0x91FD57ABu, 0x08179071u, 0x752B1223u, 0x0F4BEA36u, 0x605C37AAu, 0xAF73220Eu, 0x32F20DC6u, 0x4FF00BB9u, 0x339FAF19u, 0xF5B609E2u, 0xD7D73A84u, 0xD3503707u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xB3D0F0E9u, 0x2FAAA529u, 0x4C13B1A6u, 0xB3DABCFCu, 0xABBE0DD7u, 0x3468D617u, 0x84B83C5Fu, 0x3CA1E3DCu, 0xEF7E83A9u, 0x1A25C538u, 0xD5EB8DFBu, 0xD8CBAE70u, 0xB2564A44u, 0x0ADA7B73u, 0x75ED23C8u, 0x1167EAD4u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x04564234u, 0x1DD2E695u, 0x0639942Au, 0x72478C76u, 0x35AC601Bu, 0xA2D7E57Cu, 0x38ABAC0Cu, 0x732C21BDu, 0x921C7C44u, 0x074C73FFu, 0x06F879F9u, 0x7AD2505Au, 0x1CF44143u, 0x56B399F4u, 0xB88D3630u, 0xFB698EEFu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xD6F816ABu, 0x09A148A0u, 0x165306D6u, 0xBA806851u, 0xAA653F7Au, 0xD638C340u, 0x9390A35Fu, 0x11BF2B47u, 0x89542BA4u, 0x11F4B46Fu, 0x8B92ABA3u, 0x2236FE82u, 0x829EDE40u, 0x71F56E78u, 0x8DC396A4u, 0x8306EA9Cu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x496E6DF3u, 0xBE073ED4u, 0x0428DE48u, 0x211E0093u, 0x56BC3A08u, 0xB4677370u, 0x6C73F996u, 0x887342A9u, 0xE0EFDD80u, 0x8222AFE2u, 0x41C176EEu, 0x0B759E3Cu, 0xDB10CF9Eu, 0x671DFC25u, 0xC328F353u, 0xA0330B69u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x048E769Cu, 0x13AC54F1u, 0x46099BA0u, 0xDCC34B4Au, 0xBFE1D2C4u, 0xD3AF828Eu, 0x1C467DDEu, 0x2F9805E1u, 0x33408302u, 0x158C0BD5u, 0x84DEF693u, 0x14A493A5u, 0x43B618BCu, 0x8F690638u, 0xCA042ED3u, 0xA7F3A8F9u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x94C10EB4u, 0x692F0417u, 0xE3504526u, 0xE00A255Cu, 0x446D0C62u, 0xADCBA3D1u, 0x796DF25Fu, 0x76F3C1FCu, 0x2FF732ACu, 0x66774FC9u, 0xC3DEC02Du, 0x6604C0CCu, 0xF5EBF4E6u, 0x95F01FE8u, 0xFC2F8096u, 0x1BD49425u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x8D314944u, 0xAEBF5693u, 0xF9F8A685u, 0x8FB78713u, 0xC3E838FBu, 0x702F6316u, 0x120E65F0u, 0x08A18C1Au, 0x6046CB47u, 0x58EA6A53u, 0x0414CF65u, 0xD42DBE69u, 0x57CDADA9u, 0xCDCC4E48u, 0x05722126u, 0x95416E0Fu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xD6F816ABu, 0x09A148A0u, 0x165306D6u, 0xBA806851u, 0xAA653F7Au, 0xD638C340u, 0x9390A35Fu, 0x11BF2B47u, 0x89542BA4u, 0x11F4B46Fu, 0x8B92ABA3u, 0x80000000u, 0x829EDE40u, 0x71F56E78u, 0x8DC396A4u, 0x8306EA9Cu};

int main(void)
{
    /* ---- CASE 01 [normal] doc phan tu 0 cua tr0 vao x7 ---- */
    __asm__ volatile("# ---- CASE 01 [normal]");
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(1, d1);  /* tr1 ngau nhien */
    ct_set(2, d2);  /* tr2 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_set(4, d4);  /* acc0 ngau nhien */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u; uint32_t r_;
      __asm__ volatile("mmovw.x.m x7, tr0, t0  # mmovw.x.m x7, tr0, t0 - t0 = 0\n\tmv %0, x7" : "=r"(r_) : "r"(a_), "r"(b_) : "x7", "memory");
      ct_out[1] = r_; }
    ct_dump(&ct_out[2]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] doc phan tu 6 ([1][2]) cua acc1 vao x10 ---- */
    __asm__ volatile("# ---- CASE 02 [normal]");
    { register uint32_t a_ asm("t0") = 0x00000006u; register uint32_t b_ asm("t1") = 0x00000000u; uint32_t r_;
      __asm__ volatile("mmovw.x.m x10, acc1, t0  # mmovw.x.m x10, acc1, t0 - t0 = 6\n\tmv %0, x10" : "=r"(r_) : "r"(a_), "r"(b_) : "x10", "memory");
      ct_out[130] = r_; }
    ct_dump(&ct_out[131]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] doc phan tu 9 ([2][1]) cua tr2 vao x7 ---- */
    __asm__ volatile("# ---- CASE 03 [normal]");
    { register uint32_t a_ asm("t0") = 0x00000009u; register uint32_t b_ asm("t1") = 0x00000000u; uint32_t r_;
      __asm__ volatile("mmovw.x.m x7, tr2, t0  # mmovw.x.m x7, tr2, t0 - t0 = 9\n\tmv %0, x7" : "=r"(r_) : "r"(a_), "r"(b_) : "x7", "memory");
      ct_out[259] = r_; }
    ct_dump(&ct_out[260]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] phan tu cuoi idx = 15 cua acc3, rd = x31 ---- */
    __asm__ volatile("# ---- CASE 04 [edge]");
    { register uint32_t a_ asm("t0") = 0x0000000Fu; register uint32_t b_ asm("t1") = 0x00000000u; uint32_t r_;
      __asm__ volatile("mmovw.x.m x31, acc3, t0  # mmovw.x.m x31, acc3, t0 - t0 = 15\n\tmv %0, x31" : "=r"(r_) : "r"(a_), "r"(b_) : "x31", "memory");
      ct_out[388] = r_; }
    ct_dump(&ct_out[389]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] gia tri 0x80000000 (tr3[2][3]) -> x29 nhan nguyen 32 bit ---- */
    __asm__ volatile("# ---- CASE 05 [edge]");
    ct_set(3, d8);  /* tr3[2][3] = INT32_MIN */
    { register uint32_t a_ asm("t0") = 0x0000000Bu; register uint32_t b_ asm("t1") = 0x00000000u; uint32_t r_;
      __asm__ volatile("mmovw.x.m x29, tr3, t0  # mmovw.x.m x29, tr3, t0 - t0 = 11\n\tmv %0, x29" : "=r"(r_) : "r"(a_), "r"(b_) : "x29", "memory");
      ct_out[517] = r_; }
    ct_dump(&ct_out[518]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] rd = x0 -> khong ghi GPR (chi kiem tra lenh hoan thanh, trang thai khong doi) ---- */
    __asm__ volatile("# ---- CASE 06 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000003u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmovw.x.m x0, acc0, t0  # mmovw.x.m x0, acc0, t0 - t0 = 3" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[646]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] idx = 17 -> 4 bit thap = 1 ([0][1]) ---- */
    __asm__ volatile("# ---- CASE 07 [edge]");
    { register uint32_t a_ asm("t0") = 0x00000011u; register uint32_t b_ asm("t1") = 0x00000000u; uint32_t r_;
      __asm__ volatile("mmovw.x.m x30, tr1, t0  # mmovw.x.m x30, tr1, t0 - t0 = 17\n\tmv %0, x30" : "=r"(r_) : "r"(a_), "r"(b_) : "x30", "memory");
      ct_out[774] = r_; }
    ct_dump(&ct_out[775]);
    ct_out[0] = 7;

    return 0;
}
