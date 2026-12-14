# Sinh boi gen_asm.py: riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32 -O2 -ffreestanding -nostdlib -nostartfiles -fno-builtin -Wall -I runtime -S test.c -o test.s   [riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0]
# FILE SINH TU DONG tu test.c (sua file C roi chay lai gen_asm.py). Build chi assemble + link file nay.
	.file	"test.c"
	.option nopic
	.attribute arch, "rv32i2p1_f2p2_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
 #APP
	.include "matrix_insn.inc"
 #NO_APP
	.section	.text.startup,"ax",@progbits
	.align	2
	.globl	main
	.type	main, @function
main:
	addi	sp,sp,-16
	sw	ra,12(sp)
	sw	s0,8(sp)
	sw	s1,4(sp)
	sw	s2,0(sp)
 #APP
# 33 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 35 "test.c" 1
	mrelease
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+4)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+4)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+68)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+68)
	li	a2,16
	call	ct_fill
	lui	s1,%hi(ct_out)
	addi	t0,s2,%lo(ct_out+4)
	addi	s1,s1,%lo(ct_out)
	li	t1,16
 #APP
# 39 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+68)
 #APP
# 41 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+132)
	addi	a0,a0,%lo(ct_out+132)
	li	s2,1
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 46 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	addi	s0,s0,%lo(.LANCHOR0)
	call	ct_set
	mv	a0,s2
	addi	a1,s0,64
	call	ct_set
	addi	a1,s0,128
	li	a0,2
	call	ct_set
	addi	a1,s0,192
	li	a0,3
	call	ct_set
	addi	a1,s0,256
	li	a0,4
	call	ct_set
	addi	a1,s0,320
	li	a0,5
	call	ct_set
	addi	a1,s0,384
	li	a0,6
	call	ct_set
	addi	a1,s0,448
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 56 "test.c" 1
	msettilemi 3
# 0 "" 2
# 58 "test.c" 1
	msettileni 2
# 0 "" 2
# 60 "test.c" 1
	msettileki 7
# 0 "" 2
# 62 "test.c" 1
	mrelease
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+644)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+644)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+708)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+708)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+644)
	li	t1,16
 #APP
# 66 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+708)
 #APP
# 68 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+772)
	addi	a0,a0,%lo(ct_out+772)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 73 "test.c" 1
	# ---- CASE 03 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 75 "test.c" 1
	msettilemi 3
# 0 "" 2
# 77 "test.c" 1
	msettileni 2
# 0 "" 2
# 79 "test.c" 1
	msettileki 7
# 0 "" 2
# 81 "test.c" 1
	mrelease
# 0 "" 2
# 83 "test.c" 1
	mrelease
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+1284)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+1284)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+1348)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+1348)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+1284)
	li	t1,16
 #APP
# 87 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+1348)
 #APP
# 89 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1412)
	addi	a0,a0,%lo(ct_out+1412)
	call	ct_dump
	li	a5,3
	sw	a5,0(s1)
 #APP
# 94 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 96 "test.c" 1
	msettilemi 3
# 0 "" 2
# 98 "test.c" 1
	msettileni 2
# 0 "" 2
# 100 "test.c" 1
	msettileki 7
# 0 "" 2
 #NO_APP
	li	t0,-1
	mv	t1,t0
 #APP
# 102 "test.c" 1
	mrelease
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+1924)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+1924)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+1988)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+1988)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+1924)
	li	t1,16
 #APP
# 106 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+1988)
 #APP
# 108 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	call	ct_dump
	lw	ra,12(sp)
	lw	s0,8(sp)
	li	a5,4
	sw	a5,0(s1)
	lw	s2,0(sp)
	lw	s1,4(sp)
	li	a0,0
	addi	sp,sp,16
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-572590773
	.word	1244301444
	.word	-598743437
	.word	-1355366260
	.word	578331370
	.word	-1328356824
	.word	1647235183
	.word	-1035424794
	.word	1695536433
	.word	-1069090501
	.word	-800698471
	.word	310300477
	.word	-631362971
	.word	747150449
	.word	1728053358
	.word	1689054065
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1707751828
	.word	-1140184777
	.word	-1855940930
	.word	-300284580
	.word	-763092057
	.word	-1227939323
	.word	754784566
	.word	714975492
	.word	-1477744197
	.word	820824256
	.word	1079394596
	.word	-366704918
	.word	2005142351
	.word	1373239256
	.word	33210642
	.word	-2079651550
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1987395871
	.word	935483826
	.word	1289527346
	.word	-203358651
	.word	-612284140
	.word	-2083232439
	.word	1820119769
	.word	1432633910
	.word	-833000331
	.word	1270347660
	.word	-1436615573
	.word	1700463980
	.word	1334461061
	.word	339554685
	.word	995459216
	.word	314075563
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1324019034
	.word	2127465646
	.word	-250210687
	.word	-1095288286
	.word	-1377831937
	.word	-1530151563
	.word	2134184676
	.word	-340278573
	.word	1067771734
	.word	493010295
	.word	144344916
	.word	-2071277435
	.word	-223083336
	.word	-1118123155
	.word	-1979943797
	.word	-357637302
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-1275007047
	.word	-606305785
	.word	746505237
	.word	-1668833602
	.word	-2067861824
	.word	1050173523
	.word	669097262
	.word	956622764
	.word	-958741050
	.word	1992347622
	.word	-1211398799
	.word	564136471
	.word	1512095000
	.word	1532751412
	.word	41050505
	.word	745161515
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1489737702
	.word	422006812
	.word	2124875695
	.word	-521439463
	.word	905431672
	.word	-1484794897
	.word	-571462147
	.word	-310994565
	.word	1139469605
	.word	-313271489
	.word	-1021401011
	.word	-1885810218
	.word	-896146304
	.word	1112124720
	.word	335454034
	.word	-1448081103
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1103380796
	.word	-1071615543
	.word	-39848600
	.word	1692071502
	.word	1285967986
	.word	130560280
	.word	1470252625
	.word	859450890
	.word	-1283434716
	.word	2039600098
	.word	1739885108
	.word	856842840
	.word	-1080593127
	.word	-1761810306
	.word	1156759746
	.word	2014643334
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1497749624
	.word	-712496518
	.word	1814737738
	.word	606372849
	.word	1096586817
	.word	-979498974
	.word	1672862493
	.word	-198991754
	.word	-438000111
	.word	-134200468
	.word	-1250940428
	.word	-991931873
	.word	1518578432
	.word	1769448719
	.word	1377689417
	.word	-899785881
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 2564
ct_out:
	.zero	2564
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
