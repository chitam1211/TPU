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
# 22 "test.c" 1
	auipc a4,0x0
	auipc t0,0
	sub a4,a4,t0
# 0 "" 2
 #NO_APP
	lui	a5,%hi(.LANCHOR0)
	addi	a5,a5,%lo(.LANCHOR0)
	sw	a4,4(a5)
 #APP
# 23 "test.c" 1
	auipc a4,0x1
	auipc t0,0
	sub a4,a4,t0
# 0 "" 2
 #NO_APP
	sw	a4,8(a5)
 #APP
# 24 "test.c" 1
	auipc a4,0x7ffff
	auipc t0,0
	sub a4,a4,t0
# 0 "" 2
 #NO_APP
	sw	a4,12(a5)
 #APP
# 25 "test.c" 1
	auipc a4,0x80000
	auipc t0,0
	sub a4,a4,t0
# 0 "" 2
 #NO_APP
	sw	a4,16(a5)
 #APP
# 26 "test.c" 1
	auipc a4,0xfffff
	auipc t0,0
	sub a4,a4,t0
# 0 "" 2
 #NO_APP
	sw	a4,20(a5)
 #APP
# 27 "test.c" 1
	auipc a4,0x12345
	auipc t0,0
	sub a4,a4,t0
# 0 "" 2
 #NO_APP
	sw	a4,24(a5)
 #APP
# 28 "test.c" 1
	auipc a4,0xabcde
	auipc t0,0
	sub a4,a4,t0
# 0 "" 2
 #NO_APP
	sw	a4,28(a5)
 #APP
# 29 "test.c" 1
	auipc a3,0x800
	auipc t0,0
	sub a3,a3,t0
# 0 "" 2
 #NO_APP
	li	a4,1
	sw	a3,32(a5)
	sw	a4,0(a5)
 #APP
# 33 "test.c" 1
	auipc a3,0
	nop
	nop
	auipc t0,0
	sub a3,t0,a3
# 0 "" 2
 #NO_APP
	li	a4,2
	sw	a3,36(a5)
	sw	a4,0(a5)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ct_out, @object
	.size	ct_out, 40
ct_out:
	.zero	40
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
