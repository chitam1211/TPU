# Sinh boi gen_asm.py: riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32 -O2 -ffreestanding -nostdlib -nostartfiles -fno-builtin -Wall -I runtime -S test.c -o test.s   [riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0]
# FILE SINH TU DONG tu test.c (sua file C roi chay lai gen_asm.py). Build chi assemble + link file nay.
	.file	"test.c"
	.option nopic
	.attribute arch, "rv32i2p1_f2p2_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.section	.text.startup,"ax",@progbits
	.align	2
	.globl	main
	.type	main, @function
main:
 #APP
# 23 "test.c" 1
	lui a4,0x0
# 0 "" 2
 #NO_APP
	lui	a5,%hi(.LANCHOR0)
	addi	a5,a5,%lo(.LANCHOR0)
	sw	a4,4(a5)
 #APP
# 24 "test.c" 1
	lui a4,0x1
# 0 "" 2
 #NO_APP
	sw	a4,8(a5)
 #APP
# 25 "test.c" 1
	lui a4,0x7ffff
# 0 "" 2
 #NO_APP
	sw	a4,12(a5)
 #APP
# 26 "test.c" 1
	lui a4,0x80000
# 0 "" 2
 #NO_APP
	sw	a4,16(a5)
 #APP
# 27 "test.c" 1
	lui a4,0xfffff
# 0 "" 2
 #NO_APP
	sw	a4,20(a5)
 #APP
# 28 "test.c" 1
	lui a4,0x12345
# 0 "" 2
 #NO_APP
	sw	a4,24(a5)
 #APP
# 29 "test.c" 1
	lui a4,0xabcde
# 0 "" 2
 #NO_APP
	sw	a4,28(a5)
 #APP
# 30 "test.c" 1
	lui a3,0x800
# 0 "" 2
 #NO_APP
	li	a4,1
	sw	a3,32(a5)
	sw	a4,0(a5)
 #APP
# 34 "test.c" 1
	lui a4,0x12346
	addi a4,a4,-1
# 0 "" 2
 #NO_APP
	sw	a4,36(a5)
 #APP
# 35 "test.c" 1
	lui a3,0x80000
	addi a3,a3,-2048
# 0 "" 2
 #NO_APP
	li	a4,2
	sw	a3,40(a5)
	sw	a4,0(a5)
 #APP
# 39 "test.c" 1
	lui zero,0x12345
	mv a3,zero
# 0 "" 2
 #NO_APP
	li	a4,3
	sw	a3,44(a5)
	sw	a4,0(a5)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ct_out, @object
	.size	ct_out, 48
ct_out:
	.zero	48
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
