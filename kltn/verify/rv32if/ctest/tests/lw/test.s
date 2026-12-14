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
	lui	a4,%hi(.LANCHOR0)
	addi	a4,a4,%lo(.LANCHOR0)
 #APP
# 24 "test.c" 1
	lw a3,0(a4)
# 0 "" 2
 #NO_APP
	lui	a5,%hi(.LANCHOR1)
	addi	a5,a5,%lo(.LANCHOR1)
	sw	a3,4(a5)
	addi	a2,a4,3
 #APP
# 25 "test.c" 1
	lw a3,1(a2)
# 0 "" 2
 #NO_APP
	sw	a3,8(a5)
	addi	a2,a4,9
 #APP
# 26 "test.c" 1
	lw a3,-1(a2)
# 0 "" 2
 #NO_APP
	sw	a3,12(a5)
	addi	a2,a4,10
 #APP
# 27 "test.c" 1
	lw a3,2(a2)
# 0 "" 2
 #NO_APP
	sw	a3,16(a5)
	addi	a2,a4,18
 #APP
# 28 "test.c" 1
	lw a3,-2(a2)
# 0 "" 2
 #NO_APP
	sw	a3,20(a5)
	addi	a2,a4,17
 #APP
# 29 "test.c" 1
	lw a3,3(a2)
# 0 "" 2
 #NO_APP
	sw	a3,24(a5)
	addi	a2,a4,19
 #APP
# 30 "test.c" 1
	lw a3,5(a2)
# 0 "" 2
 #NO_APP
	sw	a3,28(a5)
	addi	a3,a4,34
 #APP
# 31 "test.c" 1
	lw a2,-6(a3)
# 0 "" 2
 #NO_APP
	li	a3,1
	sw	a2,32(a5)
	sw	a3,0(a5)
 #APP
# 35 "test.c" 1
	lw zero,0(a4)
	mv a2,zero
# 0 "" 2
 #NO_APP
	li	a3,2
	sw	a2,36(a5)
	sw	a3,0(a5)
 #APP
# 39 "test.c" 1
	lw t0,0(a4)
	addi a3,t0,1
# 0 "" 2
 #NO_APP
	sw	a3,40(a5)
 #APP
# 40 "test.c" 1
	lw t0,4(a4)
	add a2,t0,t0
# 0 "" 2
 #NO_APP
	li	a3,3
	sw	a2,44(a5)
	sw	a3,0(a5)
 #APP
# 44 "test.c" 1
	mv t0,a4
	lw t0,4(t0)
	mv a3,t0
# 0 "" 2
 #NO_APP
	li	a4,4
	sw	a3,48(a5)
	sw	a4,0(a5)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ld_buf, @object
	.size	ld_buf, 32
ld_buf:
	.word	-2130739455
	.word	2147450880
	.word	305419896
	.word	-19088744
	.word	0
	.word	-1
	.word	-2147483521
	.word	25166208
	.bss
	.align	4
	.set	.LANCHOR1,. + 0
	.type	ct_out, @object
	.size	ct_out, 52
ct_out:
	.zero	52
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
