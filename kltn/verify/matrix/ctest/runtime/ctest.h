/* ctest.h - runtime dung chung cho test C (Verify/matrix/ctest). FILE SINH TU DONG boi tools/gen_ctests.py. */
#ifndef CTEST_H
#define CTEST_H
#include <stdint.h>

extern uint32_t ct_out[];
void ct_tile444(void);                              /* msettile{m,n,k}i 4 */
void ct_set(int reg, const uint32_t *src);         /* tile 4x4x4 + mlae32 trX / mlce32 accX tu src (16 word) */
void ct_dump(uint32_t *dst);                       /* tile 4x4x4 + msae32 tr0..3, msce32 acc0..3 -> dst[0..127] */
void ct_fill(uint32_t *dst, uint32_t v, int n);    /* dst[0..n-1] = v */

#endif
