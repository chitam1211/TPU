# matmul_gemm_matrix.s: SINH TU DONG tu ../matmul_gemm.c (mot file C cho ca hai ban), KHONG sua tay:
#   cd kltn/sw/matrix && riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32f -O2 -ffreestanding -nostdlib -mno-relax -I . -DGEMM_MATRIX -S matmul_gemm.c -o asm/matmul_gemm_matrix.s
# riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0
# Ban co core ma tran: lenh ma tran viet bang mnemonic (matrix_mn.h -> asm/matrix_insn.inc); can -I <sw/matrix> luc hop dich.. Khi build chi hop dich file nay (khong bien dich lai C). Sinh lai: python asm/gen_gemm_asm.py
	.file	"matmul_gemm.c"
	.option nopic
	.option norelax
	.attribute arch, "rv32i2p1_f2p2_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
 #APP
	.include "asm/matrix_insn.inc"
 #NO_APP
	.align	2
	.globl	matmul_i8
	.type	matmul_i8, @function
matmul_i8:
	addi	sp,sp,-32
	sw	s1,24(sp)
	mv	s1,a3
	ble	a3,zero,.L1
	mv	t3,a5
	addi	a5,s1,-1
	sw	s4,12(sp)
	andi	a5,a5,-4
	addi	s4,s1,-4
	sw	s0,28(sp)
	sw	s2,20(sp)
	sw	s3,16(sp)
	sw	s5,8(sp)
	mv	s3,a1
	mv	s0,a4
	mv	s2,a2
	mv	a3,a6
	slli	t2,a4,2
	add	a1,a0,t3
	sub	s4,s4,a5
	slli	t5,a6,2
	slli	s5,a4,4
.L3:
	bgt	s0,zero,.L23
	addi	s1,s1,-4
	add	s2,s2,s5
	add	a1,a1,t5
	bne	s1,s4,.L3
.L21:
	lw	s0,28(sp)
	lw	s2,20(sp)
	lw	s3,16(sp)
	lw	s4,12(sp)
	lw	s5,8(sp)
.L1:
	lw	s1,24(sp)
	addi	sp,sp,32
	jr	ra
.L23:
	addi	a4,s0,-1
	addi	a5,t3,-1
	andi	a4,a4,-4
	addi	t0,s0,-4
	andi	a5,a5,-16
	addi	a0,t3,-16
	add	s3,s3,t3
	sub	t0,t0,a4
	sub	a0,a0,a5
	li	t6,4
	li	a6,16
.L12:
	mv	t4,s1
	ble	s1,t6,.L4
	li	t4,4
.L4:
	mv	t1,s2
	mv	a2,s3
	mv	a7,s0
.L7:
 #APP
# 35 "matmul_gemm.c" 1
	mzero acc0
# 0 "" 2
# 36 "matmul_gemm.c" 1
	msettilem t4
# 0 "" 2
 #NO_APP
	mv	a5,a7
	ble	a7,t6,.L5
	li	a5,4
.L5:
 #APP
# 37 "matmul_gemm.c" 1
	msettilen a5
# 0 "" 2
 #NO_APP
	mv	a5,t3
	ble	t3,zero,.L11
.L10:
	mv	a4,a5
	ble	a5,a6,.L9
	li	a4,16
.L9:
 #APP
# 39 "matmul_gemm.c" 1
	msettilek a4
# 0 "" 2
 #NO_APP
	sub	a4,a1,a5
 #APP
# 40 "matmul_gemm.c" 1
	mlae8 tr0, (a4), a3
# 0 "" 2
 #NO_APP
	sub	a4,a2,a5
 #APP
# 41 "matmul_gemm.c" 1
	mlbe8 tr1, (a4), a3
# 0 "" 2
# 42 "matmul_gemm.c" 1
	mmacc.w.b acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	addi	a5,a5,-16
	bne	a5,a0,.L10
.L11:
 #APP
# 44 "matmul_gemm.c" 1
	msce32 acc0, (t1), t2
# 0 "" 2
 #NO_APP
	addi	a7,a7,-4
	addi	t1,t1,16
	add	a2,a2,t5
	bne	a7,t0,.L7
	addi	s1,s1,-4
	add	s2,s2,s5
	add	a1,a1,t5
	bne	s1,s4,.L12
	j	.L21
	.size	matmul_i8, .-matmul_i8
	.align	2
	.globl	matmul_f32
	.type	matmul_f32, @function
matmul_f32:
	ble	a3,zero,.L44
	addi	sp,sp,-32
	mv	t4,a5
	addi	a5,a3,-1
	sw	s4,12(sp)
	andi	a5,a5,-4
	addi	s4,a3,-4
	sw	s0,28(sp)
	sw	s1,24(sp)
	sw	s2,20(sp)
	sw	s3,16(sp)
	sw	s5,8(sp)
	sw	s6,4(sp)
	mv	s5,a1
	mv	s2,a4
	mv	s1,a3
	mv	t5,a0
	mv	s3,a2
	slli	a1,a6,2
	slli	s0,a4,2
	slli	t6,a6,4
	sub	s4,s4,a5
	slli	s6,a4,4
.L26:
	bgt	s2,zero,.L47
	addi	s1,s1,-4
	add	t5,t5,t6
	add	s3,s3,s6
	bne	s1,s4,.L26
.L24:
	lw	s0,28(sp)
	lw	s1,24(sp)
	lw	s2,20(sp)
	lw	s3,16(sp)
	lw	s4,12(sp)
	lw	s5,8(sp)
	lw	s6,4(sp)
	addi	sp,sp,32
	jr	ra
.L47:
	addi	a4,s2,-1
	addi	a5,t4,-1
	andi	a4,a4,-4
	addi	t2,s2,-4
	andi	a5,a5,-4
	addi	a6,t4,-4
	sub	t2,t2,a4
	sub	a6,a6,a5
	li	a0,4
.L35:
	mv	t0,s1
	ble	s1,a0,.L27
	li	t0,4
.L27:
	mv	t3,s3
	mv	a7,s2
	mv	t1,s5
.L30:
 #APP
# 60 "matmul_gemm.c" 1
	mzero acc0
# 0 "" 2
# 61 "matmul_gemm.c" 1
	msettilem t0
# 0 "" 2
 #NO_APP
	mv	a5,a7
	ble	a7,a0,.L28
	li	a5,4
.L28:
 #APP
# 62 "matmul_gemm.c" 1
	msettilen a5
# 0 "" 2
 #NO_APP
	mv	a5,t4
	mv	a3,t5
	mv	a4,t1
	ble	t4,zero,.L34
.L33:
	mv	a2,a5
	ble	a5,a0,.L32
	li	a2,4
.L32:
 #APP
# 64 "matmul_gemm.c" 1
	msettilek a2
# 0 "" 2
# 65 "matmul_gemm.c" 1
	mlae32 tr0, (a3), a1
# 0 "" 2
# 66 "matmul_gemm.c" 1
	mlbe32 tr1, (a4), a1
# 0 "" 2
# 67 "matmul_gemm.c" 1
	mfmacc.s acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	addi	a5,a5,-4
	addi	a3,a3,16
	addi	a4,a4,16
	bne	a5,a6,.L33
.L34:
 #APP
# 69 "matmul_gemm.c" 1
	msce32 acc0, (t3), s0
# 0 "" 2
 #NO_APP
	addi	a7,a7,-4
	add	t1,t1,t6
	addi	t3,t3,16
	bne	a7,t2,.L30
	addi	s1,s1,-4
	add	t5,t5,t6
	add	s3,s3,s6
	bne	s1,s4,.L35
	j	.L24
.L44:
	ret
	.size	matmul_f32, .-matmul_f32
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
