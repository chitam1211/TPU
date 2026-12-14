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
	lbu a3,0(a4)
# 0 "" 2
 #NO_APP
	lui	a5,%hi(.LANCHOR1)
	addi	a5,a5,%lo(.LANCHOR1)
	sw	a3,4(a5)
 #APP
# 25 "test.c" 1
	lbu a3,1(a4)
# 0 "" 2
 #NO_APP
	sw	a3,8(a5)
	addi	a2,a4,3
 #APP
# 26 "test.c" 1
	lbu a3,-1(a2)
# 0 "" 2
 #NO_APP
	sw	a3,12(a5)
	addi	a3,a4,1
 #APP
# 27 "test.c" 1
	lbu a2,2(a3)
# 0 "" 2
 #NO_APP
	sw	a2,16(a5)
	addi	a1,a4,6
 #APP
# 28 "test.c" 1
	lbu a2,-2(a1)
# 0 "" 2
 #NO_APP
	sw	a2,20(a5)
	addi	a1,a4,2
 #APP
# 29 "test.c" 1
	lbu a2,3(a1)
# 0 "" 2
 #NO_APP
	sw	a2,24(a5)
 #APP
# 30 "test.c" 1
	lbu a2,5(a3)
# 0 "" 2
 #NO_APP
	sw	a2,28(a5)
	addi	a2,a4,13
 #APP
# 31 "test.c" 1
	lbu a3,-6(a2)
# 0 "" 2
 #NO_APP
	sw	a3,32(a5)
	addi	a3,a4,-2039
 #APP
# 32 "test.c" 1
	lbu a1,2047(a3)
# 0 "" 2
 #NO_APP
	li	a3,4096
	addi	a3,a3,-2039
	sw	a1,36(a5)
	add	a3,a4,a3
 #APP
# 33 "test.c" 1
	lbu a1,-2048(a3)
# 0 "" 2
 #NO_APP
	sw	a1,40(a5)
	addi	a1,a4,-90
 #APP
# 34 "test.c" 1
	lbu a3,100(a1)
# 0 "" 2
 #NO_APP
	sw	a3,44(a5)
	addi	a1,a4,111
 #APP
# 35 "test.c" 1
	lbu a3,-100(a1)
# 0 "" 2
 #NO_APP
	sw	a3,48(a5)
	addi	a3,a4,12
 #APP
# 36 "test.c" 1
	lbu a1,0(a3)
# 0 "" 2
 #NO_APP
	sw	a1,52(a5)
 #APP
# 37 "test.c" 1
	lbu a1,1(a3)
# 0 "" 2
 #NO_APP
	sw	a1,56(a5)
	addi	a1,a4,15
 #APP
# 38 "test.c" 1
	lbu a3,-1(a1)
# 0 "" 2
 #NO_APP
	sw	a3,60(a5)
 #APP
# 39 "test.c" 1
	lbu a3,2(a2)
# 0 "" 2
 #NO_APP
	sw	a3,64(a5)
	addi	a1,a4,18
 #APP
# 40 "test.c" 1
	lbu a3,-2(a1)
# 0 "" 2
 #NO_APP
	sw	a3,68(a5)
	addi	a1,a4,14
 #APP
# 41 "test.c" 1
	lbu a3,3(a1)
# 0 "" 2
 #NO_APP
	sw	a3,72(a5)
 #APP
# 42 "test.c" 1
	lbu a3,5(a2)
# 0 "" 2
 #NO_APP
	sw	a3,76(a5)
	addi	a2,a4,25
 #APP
# 43 "test.c" 1
	lbu a3,-6(a2)
# 0 "" 2
 #NO_APP
	sw	a3,80(a5)
	addi	a3,a4,-2027
 #APP
# 44 "test.c" 1
	lbu a1,2047(a3)
# 0 "" 2
 #NO_APP
	li	a3,4096
	addi	a3,a3,-2027
	sw	a1,84(a5)
	add	a3,a4,a3
 #APP
# 45 "test.c" 1
	lbu a1,-2048(a3)
# 0 "" 2
 #NO_APP
	sw	a1,88(a5)
	addi	a1,a4,-78
 #APP
# 46 "test.c" 1
	lbu a3,100(a1)
# 0 "" 2
 #NO_APP
	sw	a3,92(a5)
	addi	a1,a4,123
 #APP
# 47 "test.c" 1
	lbu a3,-100(a1)
# 0 "" 2
 #NO_APP
	sw	a3,96(a5)
	addi	a3,a4,24
 #APP
# 48 "test.c" 1
	lbu a1,0(a3)
# 0 "" 2
 #NO_APP
	sw	a1,100(a5)
 #APP
# 49 "test.c" 1
	lbu a1,1(a3)
# 0 "" 2
 #NO_APP
	sw	a1,104(a5)
	addi	a1,a4,27
 #APP
# 50 "test.c" 1
	lbu a3,-1(a1)
# 0 "" 2
 #NO_APP
	sw	a3,108(a5)
 #APP
# 51 "test.c" 1
	lbu a3,2(a2)
# 0 "" 2
 #NO_APP
	sw	a3,112(a5)
	addi	a1,a4,30
 #APP
# 52 "test.c" 1
	lbu a3,-2(a1)
# 0 "" 2
 #NO_APP
	sw	a3,116(a5)
	addi	a1,a4,26
 #APP
# 53 "test.c" 1
	lbu a3,3(a1)
# 0 "" 2
 #NO_APP
	sw	a3,120(a5)
 #APP
# 54 "test.c" 1
	lbu a3,5(a2)
# 0 "" 2
 #NO_APP
	sw	a3,124(a5)
	addi	a3,a4,37
 #APP
# 55 "test.c" 1
	lbu a2,-6(a3)
# 0 "" 2
 #NO_APP
	li	a3,1
	sw	a2,128(a5)
	sw	a3,0(a5)
 #APP
# 59 "test.c" 1
	lbu zero,0(a4)
	mv a2,zero
# 0 "" 2
 #NO_APP
	li	a3,2
	sw	a2,132(a5)
	sw	a3,0(a5)
 #APP
# 63 "test.c" 1
	lbu t0,0(a4)
	addi a3,t0,1
# 0 "" 2
 #NO_APP
	sw	a3,136(a5)
 #APP
# 64 "test.c" 1
	lbu t0,1(a4)
	add a2,t0,t0
# 0 "" 2
 #NO_APP
	li	a3,3
	sw	a2,140(a5)
	sw	a3,0(a5)
 #APP
# 68 "test.c" 1
	mv t0,a4
	lbu t0,4(t0)
	mv a3,t0
# 0 "" 2
 #NO_APP
	li	a4,4
	sw	a3,144(a5)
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
	.size	ct_out, 148
ct_out:
	.zero	148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
