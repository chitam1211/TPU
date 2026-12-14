# Sinh boi gen_asm.py: riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32 -O2 -ffreestanding -nostdlib -nostartfiles -fno-builtin -Wall -I runtime -S test.c -o test.s   [riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0]
# FILE SINH TU DONG tu test.c (sua file C roi chay lai gen_asm.py). Build chi assemble + link file nay.
	.file	"test.c"
	.option nopic
	.attribute arch, "rv32i2p1_f2p2_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.align	2
	.type	st_fill, @function
st_fill:
	lui	a5,%hi(.LANCHOR0)
	li	a4,-1515872256
	addi	a5,a5,%lo(.LANCHOR0)
	addi	a4,a4,1445
	sw	a4,0(a5)
	sw	a4,4(a5)
	sw	a4,8(a5)
	sw	a4,12(a5)
	ret
	.size	st_fill, .-st_fill
	.align	2
	.type	st_dump, @function
st_dump:
	lui	a5,%hi(.LANCHOR0)
	addi	a5,a5,%lo(.LANCHOR0)
	lw	a4,0(a5)
	sw	a4,0(a0)
	lw	a4,4(a5)
	sw	a4,4(a0)
	lw	a4,8(a5)
	sw	a4,8(a0)
	lw	a5,12(a5)
	sw	a5,12(a0)
	ret
	.size	st_dump, .-st_dump
	.section	.text.startup,"ax",@progbits
	.align	2
	.globl	main
	.type	main, @function
main:
	addi	sp,sp,-48
	sw	s0,40(sp)
	sw	s1,36(sp)
	lui	s0,%hi(.LANCHOR0)
	li	s1,-1938067456
	sw	ra,44(sp)
	sw	s2,32(sp)
	sw	s3,28(sp)
	sw	s4,24(sp)
	sw	s5,20(sp)
	sw	s6,16(sp)
	sw	s7,12(sp)
	sw	s8,8(sp)
	sw	s9,4(sp)
	addi	s0,s0,%lo(.LANCHOR0)
	call	st_fill
	addi	s1,s1,-1447
 #APP
# 31 "test.c" 1
	sb s1,0(s0)
# 0 "" 2
 #NO_APP
	li	s5,19087360
	addi	a0,s0,20
	call	st_dump
	addi	s5,s5,1383
	call	st_fill
 #APP
# 34 "test.c" 1
	sb s5,1(s0)
# 0 "" 2
 #NO_APP
	addi	a0,s0,36
	call	st_dump
	call	st_fill
	addi	a5,s0,3
	li	s9,-1
 #APP
# 37 "test.c" 1
	sb s9,-1(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,52
	call	st_dump
	call	st_fill
	addi	a5,s0,1
	li	s8,0
 #APP
# 40 "test.c" 1
	sb s8,2(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,68
	call	st_dump
	li	s4,2147450880
	call	st_fill
	addi	a5,s0,7
	addi	s4,s4,1
 #APP
# 43 "test.c" 1
	sb s4,-3(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,84
	call	st_dump
	li	s3,-559038464
	call	st_fill
	addi	a5,s0,-2042
	addi	s3,s3,-273
 #APP
# 46 "test.c" 1
	sb s3,2047(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,100
	call	st_dump
	call	st_fill
	li	a5,4096
	addi	a5,a5,-2042
	add	a5,s0,a5
	li	s7,128
 #APP
# 49 "test.c" 1
	sb s7,-2048(a5)
# 0 "" 2
 #NO_APP
	li	s2,-1520803840
	addi	a0,s0,116
	call	st_dump
	addi	s2,s2,-1371
	call	st_fill
 #APP
# 52 "test.c" 1
	sb s2,7(s0)
# 0 "" 2
 #NO_APP
	addi	a0,s0,132
	call	st_dump
	addi	s6,s0,8
	call	st_fill
 #APP
# 55 "test.c" 1
	sb s1,0(s6)
# 0 "" 2
 #NO_APP
	addi	a0,s0,148
	call	st_dump
	call	st_fill
 #APP
# 58 "test.c" 1
	sb s5,1(s6)
# 0 "" 2
 #NO_APP
	addi	a0,s0,164
	call	st_dump
	call	st_fill
	addi	a5,s0,11
 #APP
# 61 "test.c" 1
	sb s9,-1(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,180
	call	st_dump
	call	st_fill
	addi	a5,s0,9
 #APP
# 64 "test.c" 1
	sb s8,2(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,196
	call	st_dump
	call	st_fill
	addi	a5,s0,15
 #APP
# 67 "test.c" 1
	sb s4,-3(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,212
	call	st_dump
	call	st_fill
	addi	a5,s0,-2034
 #APP
# 70 "test.c" 1
	sb s3,2047(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,228
	call	st_dump
	call	st_fill
	li	a5,4096
	addi	a5,a5,-2034
	add	a5,s0,a5
 #APP
# 73 "test.c" 1
	sb s7,-2048(a5)
# 0 "" 2
 #NO_APP
	addi	a0,s0,244
	call	st_dump
	call	st_fill
 #APP
# 76 "test.c" 1
	sb s2,7(s6)
# 0 "" 2
 #NO_APP
	addi	a0,s0,260
	call	st_dump
	li	a5,1
	sw	a5,16(s0)
	call	st_fill
 #APP
# 82 "test.c" 1
	sb s1,0(s0)
	lw a5,0(s0)
# 0 "" 2
 #NO_APP
	li	a4,17
	sw	a5,276(s0)
 #APP
# 83 "test.c" 1
	sb a4,4(s0)
	sb a4,5(s0)
	lw a5,4(s0)
# 0 "" 2
 #NO_APP
	sw	a5,280(s0)
 #APP
# 84 "test.c" 1
	sb zero,8(s0)
	lw a4,8(s0)
# 0 "" 2
 #NO_APP
	li	a5,2
	lw	ra,44(sp)
	sw	a4,284(s0)
	sw	a5,16(s0)
	lw	s0,40(sp)
	lw	s1,36(sp)
	lw	s2,32(sp)
	lw	s3,28(sp)
	lw	s4,24(sp)
	lw	s5,20(sp)
	lw	s6,16(sp)
	lw	s7,12(sp)
	lw	s8,8(sp)
	lw	s9,4(sp)
	li	a0,0
	addi	sp,sp,48
	jr	ra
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
	.size	ct_out, 272
ct_out:
	.zero	272
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
