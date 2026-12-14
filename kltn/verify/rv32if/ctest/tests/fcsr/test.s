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
	li t0,0x0
	csrrw a4,fcsr,t0
# 0 "" 2
 #NO_APP
	lui	a5,%hi(.LANCHOR0)
	addi	a5,a5,%lo(.LANCHOR0)
	sw	a4,4(a5)
 #APP
# 24 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,8(a5)
 #APP
# 25 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,12(a5)
 #APP
# 26 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,16(a5)
 #APP
# 27 "test.c" 1
	li t0,0xffffffff
	csrrw a4,fcsr,t0
# 0 "" 2
 #NO_APP
	sw	a4,20(a5)
 #APP
# 28 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,24(a5)
 #APP
# 29 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,28(a5)
 #APP
# 30 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,32(a5)
 #APP
# 31 "test.c" 1
	li t0,0xa
	csrrc a4,fflags,t0
# 0 "" 2
 #NO_APP
	sw	a4,36(a5)
 #APP
# 32 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,40(a5)
 #APP
# 33 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,44(a5)
 #APP
# 34 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,48(a5)
 #APP
# 35 "test.c" 1
	csrrs a4,fflags,zero
# 0 "" 2
 #NO_APP
	sw	a4,52(a5)
 #APP
# 36 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,56(a5)
 #APP
# 37 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,60(a5)
 #APP
# 38 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,64(a5)
 #APP
# 39 "test.c" 1
	li t0,0xfffffffc
	csrrw a4,frm,t0
# 0 "" 2
 #NO_APP
	sw	a4,68(a5)
 #APP
# 40 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,72(a5)
 #APP
# 41 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,76(a5)
 #APP
# 42 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,80(a5)
 #APP
# 43 "test.c" 1
	li t0,0x1
	csrrs a4,frm,t0
# 0 "" 2
 #NO_APP
	sw	a4,84(a5)
 #APP
# 44 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,88(a5)
 #APP
# 45 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,92(a5)
 #APP
# 46 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,96(a5)
 #APP
# 47 "test.c" 1
	li t0,0xe0
	csrrc a4,fcsr,t0
# 0 "" 2
 #NO_APP
	sw	a4,100(a5)
 #APP
# 48 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,104(a5)
 #APP
# 49 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,108(a5)
 #APP
# 50 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,112(a5)
 #APP
# 51 "test.c" 1
	csrrwi a4,fflags,21
# 0 "" 2
 #NO_APP
	sw	a4,116(a5)
 #APP
# 52 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,120(a5)
 #APP
# 53 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,124(a5)
 #APP
# 54 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,128(a5)
 #APP
# 55 "test.c" 1
	csrrsi a4,frm,2
# 0 "" 2
 #NO_APP
	sw	a4,132(a5)
 #APP
# 56 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,136(a5)
 #APP
# 57 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,140(a5)
 #APP
# 58 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,144(a5)
 #APP
# 59 "test.c" 1
	csrrci a4,fflags,17
# 0 "" 2
 #NO_APP
	sw	a4,148(a5)
 #APP
# 60 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,152(a5)
 #APP
# 61 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,156(a5)
 #APP
# 62 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,160(a5)
 #APP
# 63 "test.c" 1
	csrrci a4,fcsr,0
# 0 "" 2
 #NO_APP
	sw	a4,164(a5)
 #APP
# 64 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,168(a5)
 #APP
# 65 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,172(a5)
 #APP
# 66 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,176(a5)
 #APP
# 67 "test.c" 1
	csrrsi a4,fcsr,0
# 0 "" 2
 #NO_APP
	sw	a4,180(a5)
 #APP
# 68 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,184(a5)
 #APP
# 69 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,188(a5)
 #APP
# 70 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,192(a5)
 #APP
# 71 "test.c" 1
	li t0,0x3f
	csrrw a4,fflags,t0
# 0 "" 2
 #NO_APP
	sw	a4,196(a5)
 #APP
# 72 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,200(a5)
 #APP
# 73 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,204(a5)
 #APP
# 74 "test.c" 1
	csrr a4,frm
# 0 "" 2
 #NO_APP
	sw	a4,208(a5)
 #APP
# 75 "test.c" 1
	li t0,0xff
	csrrc a4,fcsr,t0
# 0 "" 2
 #NO_APP
	sw	a4,212(a5)
 #APP
# 76 "test.c" 1
	csrr a4,fcsr
# 0 "" 2
 #NO_APP
	sw	a4,216(a5)
 #APP
# 77 "test.c" 1
	csrr a4,fflags
# 0 "" 2
 #NO_APP
	sw	a4,220(a5)
 #APP
# 78 "test.c" 1
	csrr a3,frm
# 0 "" 2
 #NO_APP
	li	a4,1
	sw	a3,224(a5)
	sw	a4,0(a5)
 #APP
# 82 "test.c" 1
	csrw fflags,zero
	li t0,0x3f800000
	fmv.w.x ft0,t0
	li t0,0x0
	fmv.w.x ft1,t0
	fdiv.s ft3,ft0,ft1
	frflags a4
# 0 "" 2
 #NO_APP
	sw	a4,228(a5)
 #APP
# 83 "test.c" 1
	li t0,0x3f800000
	fmv.w.x ft0,t0
	li t0,0x33800001
	fmv.w.x ft1,t0
	fadd.s ft3,ft0,ft1
	frflags a4
# 0 "" 2
 #NO_APP
	sw	a4,232(a5)
 #APP
# 84 "test.c" 1
	li t0,0xbf800000
	fmv.w.x ft0,t0
	fsqrt.s ft3,ft0
	frflags a4
# 0 "" 2
 #NO_APP
	sw	a4,236(a5)
 #APP
# 85 "test.c" 1
	li t0,0x7f7fffff
	fmv.w.x ft0,t0
	li t0,0x7f7fffff
	fmv.w.x ft1,t0
	fmul.s ft3,ft0,ft1
	frflags a4
# 0 "" 2
 #NO_APP
	sw	a4,240(a5)
 #APP
# 86 "test.c" 1
	li t0,0x800000
	fmv.w.x ft0,t0
	li t0,0x3f000001
	fmv.w.x ft1,t0
	fmul.s ft3,ft0,ft1
	frflags a3
# 0 "" 2
 #NO_APP
	li	a4,2
	sw	a3,244(a5)
	sw	a4,0(a5)
 #APP
# 90 "test.c" 1
	li t0,0
	fsrm t0
	li t0,0x3f800000
	fmv.w.x ft0,t0
	li t0,0x40400000
	fmv.w.x ft1,t0
	fdiv.s ft2,ft0,ft1
	fmv.x.w a4,ft2
# 0 "" 2
 #NO_APP
	sw	a4,248(a5)
 #APP
# 91 "test.c" 1
	li t0,1
	fsrm t0
	li t0,0x3f800000
	fmv.w.x ft0,t0
	li t0,0x40400000
	fmv.w.x ft1,t0
	fdiv.s ft2,ft0,ft1
	fmv.x.w a4,ft2
# 0 "" 2
 #NO_APP
	sw	a4,252(a5)
 #APP
# 92 "test.c" 1
	li t0,2
	fsrm t0
	li t0,0x3f800000
	fmv.w.x ft0,t0
	li t0,0x40400000
	fmv.w.x ft1,t0
	fdiv.s ft2,ft0,ft1
	fmv.x.w a4,ft2
# 0 "" 2
 #NO_APP
	sw	a4,256(a5)
 #APP
# 93 "test.c" 1
	li t0,3
	fsrm t0
	li t0,0x3f800000
	fmv.w.x ft0,t0
	li t0,0x40400000
	fmv.w.x ft1,t0
	fdiv.s ft2,ft0,ft1
	fmv.x.w a4,ft2
# 0 "" 2
 #NO_APP
	sw	a4,260(a5)
 #APP
# 94 "test.c" 1
	li t0,4
	fsrm t0
	li t0,0x3f800000
	fmv.w.x ft0,t0
	li t0,0x40400000
	fmv.w.x ft1,t0
	fdiv.s ft2,ft0,ft1
	fmv.x.w a4,ft2
# 0 "" 2
 #NO_APP
	sw	a4,264(a5)
 #APP
# 95 "test.c" 1
	li t0,3
	fsrm t0
	li t0,0x3f800000
	fmv.w.x ft0,t0
	li t0,0x40400000
	fmv.w.x ft1,t0
	fdiv.s ft2,ft0,ft1,rne
	fmv.x.w a3,ft2
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,3
	sw	a3,268(a5)
	sw	a4,0(a5)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ct_out, @object
	.size	ct_out, 272
ct_out:
	.zero	272
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
