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
	lui	a7,%hi(.LANCHOR0)
	addi	a7,a7,%lo(.LANCHOR0)
	lui	a5,%hi(.LANCHOR1)
	lui	a0,%hi(fb)
	lui	a1,%hi(.LANCHOR1+204)
	addi	a4,a7,4
	addi	a5,a5,%lo(.LANCHOR1)
	addi	a6,a0,%lo(fb)
	addi	a1,a1,%lo(.LANCHOR1+204)
.L2:
	lw	a3,0(a5)
 #APP
# 36 "test.c" 1
	csrw fflags,zero
	fmv.w.x ft0,a3
	fsw ft0,0(a6)
	frflags a2
# 0 "" 2
 #NO_APP
	lw	a3,%lo(fb)(a0)
	sw	a2,4(a4)
	addi	a5,a5,4
	sw	a3,0(a4)
	addi	a4,a4,8
	bne	a5,a1,.L2
	li	a5,1
	sw	a5,0(a7)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	2
	.set	.LANCHOR1,. + 0
	.type	in0, @object
	.size	in0, 204
in0:
	.word	0
	.word	-2147483648
	.word	1
	.word	-2147483647
	.word	8388607
	.word	8388608
	.word	-2139095040
	.word	1065353216
	.word	-1082130432
	.word	1069547520
	.word	-1068953637
	.word	2139095039
	.word	-8388609
	.word	2139095040
	.word	-8388608
	.word	2143289344
	.word	-4119739
	.word	2139095041
	.word	-6291455
	.word	-2132874464
	.word	2131566223
	.word	-868876288
	.word	1073964423
	.word	-969559341
	.word	-1056910093
	.word	740528457
	.word	-1920213224
	.word	1302453201
	.word	-1870885106
	.word	1792046916
	.word	-1722286080
	.word	2122987167
	.word	-2136763229
	.word	-1347585662
	.word	1473249280
	.word	529853023
	.word	1381504432
	.word	-488636416
	.word	864026624
	.word	-601340067
	.word	1976715512
	.word	2136955852
	.word	930278364
	.word	1052850216
	.word	-2146563845
	.word	919355392
	.word	-1004523946
	.word	-675282944
	.word	-489551095
	.word	981494359
	.word	-54521036
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ct_out, @object
	.size	ct_out, 412
ct_out:
	.zero	412
	.section	.sbss,"aw",@nobits
	.align	2
	.type	fb, @object
	.size	fb, 4
fb:
	.zero	4
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
