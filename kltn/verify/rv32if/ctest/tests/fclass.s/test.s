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
	lui	a6,%hi(.LANCHOR0)
	addi	a6,a6,%lo(.LANCHOR0)
	lui	a5,%hi(.LANCHOR1)
	lui	a0,%hi(.LANCHOR1+332)
	addi	a4,a6,4
	addi	a5,a5,%lo(.LANCHOR1)
	addi	a0,a0,%lo(.LANCHOR1+332)
.L2:
	lw	a3,0(a5)
 #APP
# 40 "test.c" 1
	fmv.w.x ft0,a3
	csrw fflags,zero
	fclass.s a1,ft0
	frflags a2
# 0 "" 2
 #NO_APP
	sw	a1,0(a4)
	sw	a2,4(a4)
	addi	a5,a5,4
	addi	a4,a4,8
	bne	a5,a0,.L2
	li	a5,1
	sw	a5,0(a6)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	2
	.set	.LANCHOR1,. + 0
	.type	in0, @object
	.size	in0, 332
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
	.word	1400357349
	.word	229726476
	.word	-381454929
	.word	-1525916221
	.word	-2143857437
	.word	-1064571631
	.word	1061683200
	.word	146876870
	.word	1397057658
	.word	-997041399
	.word	-10486432
	.word	-2069985664
	.word	1554615164
	.word	-2072272887
	.word	-512870391
	.word	-2140633811
	.word	1505280
	.word	1062397868
	.word	3960915
	.word	-20971520
	.word	1190692372
	.word	-2138016560
	.word	-247614776
	.word	-2140875423
	.word	1059252757
	.word	-438204540
	.word	-1103237962
	.word	-60001339
	.word	228137216
	.word	15385187
	.word	179798016
	.word	1417530323
	.word	120455355
	.word	1085372225
	.word	1063795426
	.word	611993734
	.word	-1082424366
	.word	1083821291
	.word	1074528256
	.word	-1662354286
	.word	1269039104
	.word	1442976768
	.word	-1067900752
	.word	-738617025
	.word	-623036015
	.word	-1078461913
	.word	-378594304
	.word	-2134702779
	.word	1047230385
	.word	-1359521104
	.word	-1093610312
	.word	-1089157239
	.word	-1097147997
	.word	-1147160535
	.word	-1890587280
	.word	1806213315
	.word	-2141973841
	.word	1365898416
	.word	-2144017920
	.word	-1737767963
	.word	-963546700
	.word	434922339
	.word	-185164785
	.word	1703236105
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ct_out, @object
	.size	ct_out, 668
ct_out:
	.zero	668
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
