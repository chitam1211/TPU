/* __mulsi3 (a0 * a1 -> a0): nhan so nguyen 32 bit bang dich + cong, RV32I khong co extension M.
 * Ban sao tung lenh cua __mulsi3 trong libgcc (riscv64-unknown-elf-gcc 14.2.0, objdump prog.elf), de bai
 * baseline scalar khong phu thuoc libgcc cua toolchain dang dung (so chu ky co dinh).
 */
    .text
    .align 2
    .globl __mulsi3
    .type __mulsi3, @function
__mulsi3:
    mv      a2, a0
    li      a0, 0
1:  andi    a3, a1, 1
    beqz    a3, 2f
    add     a0, a0, a2
2:  srli    a1, a1, 1
    slli    a2, a2, 1
    bnez    a1, 1b
    ret
    .size __mulsi3, .-__mulsi3
