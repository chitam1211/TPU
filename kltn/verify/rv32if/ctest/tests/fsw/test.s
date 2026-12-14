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
	lui	a5,%hi(.LANCHOR0)
	li	a4,-1515872256
	addi	a5,a5,%lo(.LANCHOR0)
	addi	a4,a4,1445
	sw	a4,0(a5)
	sw	a4,4(a5)
	sw	a4,8(a5)
	sw	a4,12(a5)
	li	a3,2143289344
 #APP
# 23 "test.c" 1
	fmv.w.x ft0,a3
	fsw ft0,0(a5)
# 0 "" 2
 #NO_APP
	lw	a6,0(a5)
	lw	a0,4(a5)
	lw	a1,8(a5)
	lw	a3,12(a5)
	sw	a4,0(a5)
	sw	a4,4(a5)
	sw	a4,8(a5)
	li	a2,2139095040
	sw	a6,20(a5)
	sw	a0,24(a5)
	sw	a1,28(a5)
	sw	a3,32(a5)
	sw	a4,12(a5)
	addi	a2,a2,1
 #APP
# 26 "test.c" 1
	fmv.w.x ft0,a2
	fsw ft0,4(a5)
# 0 "" 2
 #NO_APP
	lw	a7,0(a5)
	lw	a6,4(a5)
	lw	a0,8(a5)
	lw	a1,12(a5)
	sw	a4,0(a5)
	sw	a4,4(a5)
	sw	a4,8(a5)
	li	a3,-4120576
	sw	a1,48(a5)
	sw	a7,36(a5)
	sw	a6,40(a5)
	sw	a0,44(a5)
	sw	a4,12(a5)
	addi	a1,a5,12
	addi	a3,a3,837
 #APP
# 29 "test.c" 1
	fmv.w.x ft0,a3
	fsw ft0,-4(a1)
# 0 "" 2
 #NO_APP
	lw	a6,0(a5)
	lw	a0,4(a5)
	lw	a1,8(a5)
	lw	a3,12(a5)
	sw	a4,0(a5)
	sw	a4,4(a5)
	sw	a4,8(a5)
	sw	a1,60(a5)
	sw	a3,64(a5)
	sw	a6,52(a5)
	sw	a0,56(a5)
	sw	a4,12(a5)
	addi	a1,a5,-2032
	li	a3,-2147483648
 #APP
# 32 "test.c" 1
	fmv.w.x ft0,a3
	fsw ft0,2044(a1)
# 0 "" 2
 #NO_APP
	lw	a7,0(a5)
	lw	a6,4(a5)
	lw	a0,8(a5)
	lw	a1,12(a5)
	sw	a4,0(a5)
	sw	a4,4(a5)
	li	a3,4096
	sw	a4,8(a5)
	addi	a3,a3,-2048
	sw	a1,80(a5)
	sw	a7,68(a5)
	sw	a6,72(a5)
	sw	a0,76(a5)
	sw	a4,12(a5)
	add	a3,a5,a3
	li	a1,1
 #APP
# 35 "test.c" 1
	fmv.w.x ft0,a1
	fsw ft0,-2048(a3)
# 0 "" 2
 #NO_APP
	lw	a7,0(a5)
	lw	a6,4(a5)
	lw	a0,8(a5)
	lw	a3,12(a5)
	sw	a4,0(a5)
	sw	a4,4(a5)
	sw	a4,8(a5)
	sw	a3,96(a5)
	sw	a4,12(a5)
	sw	a7,84(a5)
	sw	a6,88(a5)
	sw	a0,92(a5)
	addi	a3,a5,-8
	li	a4,1065353216
 #APP
# 38 "test.c" 1
	fmv.w.x ft0,a4
	fsw ft0,12(a3)
# 0 "" 2
 #NO_APP
	lw	a6,0(a5)
	lw	a0,4(a5)
	lw	a3,8(a5)
	lw	a4,12(a5)
	sw	a1,16(a5)
	sw	a6,100(a5)
	sw	a0,104(a5)
	sw	a3,108(a5)
	sw	a4,112(a5)
 #APP
# 43 "test.c" 1
	fmv.w.x ft0,a2
	fsw ft0,0(a5)
	lw a3,0(a5)
# 0 "" 2
 #NO_APP
	li	a4,2
	sw	a3,116(a5)
	sw	a4,16(a5)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	st_buf, @object
	.size	st_buf, 16
st_buf:
	.zero	16
	.type	ct_out, @object
	.size	ct_out, 104
ct_out:
	.zero	104
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
