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
	lui	a0,%hi(.LANCHOR0)
	addi	a0,a0,%lo(.LANCHOR0)
	lui	a5,%hi(.LANCHOR1)
	lui	a1,%hi(.LANCHOR1+204)
	addi	a4,a0,4
	addi	a5,a5,%lo(.LANCHOR1)
	addi	a1,a1,%lo(.LANCHOR1+204)
.L2:
 #APP
# 35 "test.c" 1
	flw ft0,0(a5)
	csrw fflags,zero
	fmv.x.w a2,ft0
	frflags a3
# 0 "" 2
 #NO_APP
	sw	a2,0(a4)
	sw	a3,4(a4)
	addi	a5,a5,4
	addi	a4,a4,8
	bne	a5,a1,.L2
	li	a5,1
	sw	a5,0(a0)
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
	.word	368276715
	.word	-1530475865
	.word	-905891414
	.word	-2101854700
	.word	-10710830
	.word	1337982976
	.word	-2140211634
	.word	-1062331592
	.word	42980352
	.word	-1761158642
	.word	1313469690
	.word	-2019126065
	.word	880984209
	.word	495109120
	.word	867597355
	.word	1895944930
	.word	1091070423
	.word	-261290804
	.word	1519408898
	.word	1611328420
	.word	226170945
	.word	1580914136
	.word	192666448
	.word	-1063265767
	.word	-403285486
	.word	-524782585
	.word	461633689
	.word	150892374
	.word	-1079377920
	.word	-369119534
	.word	-949812011
	.word	-1553386113
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ct_out, @object
	.size	ct_out, 412
ct_out:
	.zero	412
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
