# matmul_gemm_scalar.s: SINH TU DONG tu ../matmul_gemm.c (mot file C cho ca hai ban), KHONG sua tay:
#   cd kltn/sw/matrix && riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32f -O2 -ffreestanding -nostdlib -mno-relax -I . -S matmul_gemm.c -o asm/matmul_gemm_scalar.s
# riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0
# Ban chi RV32IF (lenh RV32IF: int8 nhan bang __mulsi3 - asm/mulsi3.S; fp32 1 fmadd.s / tich).. Khi build chi hop dich file nay (khong bien dich lai C). Sinh lai: python asm/gen_gemm_asm.py
	.file	"matmul_gemm.c"
	.option nopic
	.option norelax
	.attribute arch, "rv32i2p1_f2p2_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.align	2
	.globl	matmul_i8_scalar
	.type	matmul_i8_scalar, @function
matmul_i8_scalar:
	addi	sp,sp,-80
	sw	ra,76(sp)
	sw	a3,4(sp)
	sw	a1,8(sp)
	sw	a4,12(sp)
	sw	a5,0(sp)
	ble	a3,zero,.L1
	sw	s9,36(sp)
	slli	s9,a4,2
	sw	s7,44(sp)
	add	s7,a2,s9
	sw	s0,72(sp)
	sw	s1,68(sp)
	sw	s3,60(sp)
	sw	s4,56(sp)
	sw	s5,52(sp)
	sw	s6,48(sp)
	sw	s2,64(sp)
	sw	s8,40(sp)
	sw	s10,32(sp)
	sw	s11,28(sp)
	mv	s5,a0
	mv	s1,a2
	mv	s3,a6
	mv	s4,s7
	add	s0,a0,a5
	li	s6,0
.L3:
	lw	a5,12(sp)
	ble	a5,zero,.L6
.L9:
	lw	s2,8(sp)
.L10:
	lw	a5,0(sp)
	bgt	a5,zero,.L5
	sw	zero,0(s1)
	addi	s1,s1,4
	add	s2,s2,s3
	bne	s1,s4,.L10
	lw	a5,4(sp)
	addi	s6,s6,1
	add	s5,s5,s3
	add	s4,s4,s9
	add	s0,s0,s3
	mv	s1,s7
	beq	a5,s6,.L18
	add	s7,s7,s9
	j	.L9
.L20:
	sw	s11,0(s1)
	addi	s1,s1,4
	add	s2,s2,s3
	beq	s1,s4,.L6
.L5:
	mv	s8,s5
	mv	s10,s2
	li	s11,0
.L4:
	lb	a1,0(s10)
	lb	a0,0(s8)
	addi	s8,s8,1
	addi	s10,s10,1
	call	__mulsi3
	add	s11,s11,a0
	bne	s8,s0,.L4
	j	.L20
.L6:
	lw	a5,4(sp)
	addi	s6,s6,1
	add	s5,s5,s3
	add	s4,s4,s9
	add	s0,s0,s3
	mv	s1,s7
	beq	a5,s6,.L18
	add	s7,s7,s9
	j	.L3
.L18:
	lw	s0,72(sp)
	lw	s1,68(sp)
	lw	s2,64(sp)
	lw	s3,60(sp)
	lw	s4,56(sp)
	lw	s5,52(sp)
	lw	s6,48(sp)
	lw	s7,44(sp)
	lw	s8,40(sp)
	lw	s9,36(sp)
	lw	s10,32(sp)
	lw	s11,28(sp)
.L1:
	lw	ra,76(sp)
	addi	sp,sp,80
	jr	ra
	.size	matmul_i8_scalar, .-matmul_i8_scalar
	.align	2
	.globl	matmul_f32_scalar
	.type	matmul_f32_scalar, @function
matmul_f32_scalar:
	mv	t6,a3
	mv	a7,a0
	mv	t2,a1
	mv	t0,a4
	mv	t4,a5
	ble	a3,zero,.L21
	slli	t5,a4,2
	add	t3,a2,t5
	slli	a3,a5,2
	slli	a0,a6,2
	add	a3,a7,a3
	mv	a6,t3
	li	t1,0
	ble	t0,zero,.L26
.L29:
	mv	a1,t2
.L30:
	bgt	t4,zero,.L25
	sw	zero,0(a2)
	addi	a2,a2,4
	add	a1,a1,a0
	bne	a2,a6,.L30
	addi	t1,t1,1
	add	a7,a7,a0
	add	a6,a6,t5
	add	a3,a3,a0
	mv	a2,t3
	beq	t6,t1,.L21
	add	t3,t3,t5
	mv	a1,t2
	j	.L30
.L36:
	fsw	fa5,0(a2)
	addi	a2,a2,4
	add	a1,a1,a0
	beq	a2,a6,.L26
.L25:
	fmv.s.x	fa5,zero
	mv	a5,a7
	mv	a4,a1
.L24:
	flw	fa3,0(a5)
	flw	fa4,0(a4)
	addi	a5,a5,4
	addi	a4,a4,4
	fmadd.s	fa5,fa3,fa4,fa5
	bne	a5,a3,.L24
	j	.L36
.L26:
	addi	t1,t1,1
	add	a7,a7,a0
	add	a6,a6,t5
	add	a3,a3,a0
	mv	a2,t3
	beq	t6,t1,.L21
	add	t3,t3,t5
	bgt	t0,zero,.L29
	j	.L26
.L21:
	ret
	.size	matmul_f32_scalar, .-matmul_f32_scalar
	.globl	__mulsi3
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
