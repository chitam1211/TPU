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
	addi	sp,sp,-32
	sw	ra,28(sp)
	sw	s0,24(sp)
	sw	s1,20(sp)
	sw	s2,16(sp)
	sw	s3,12(sp)
	sw	s4,8(sp)
 #APP
# 44 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,4
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 48 "test.c" 1
	msettilemi 2
# 0 "" 2
# 50 "test.c" 1
	msettileni 3
# 0 "" 2
# 52 "test.c" 1
	msettileki 5
# 0 "" 2
# 54 "test.c" 1
	msettileni 4
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+4)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+4)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+68)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+68)
	li	a2,16
	call	ct_fill
	lui	s1,%hi(ct_out)
	addi	t0,s3,%lo(ct_out+4)
	addi	s1,s1,%lo(ct_out)
	li	t1,16
 #APP
# 58 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+68)
 #APP
# 60 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+132)
	addi	a0,a0,%lo(ct_out+132)
	call	ct_dump
	li	a5,1
	sw	a5,0(s1)
 #APP
# 65 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,128
	call	ct_set
	addi	a1,s0,192
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 69 "test.c" 1
	msettilemi 2
# 0 "" 2
# 71 "test.c" 1
	msettileni 3
# 0 "" 2
# 73 "test.c" 1
	msettileki 5
# 0 "" 2
# 75 "test.c" 1
	msettileni 2
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+644)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+644)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+708)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+708)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+644)
	li	t1,16
 #APP
# 79 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+708)
 #APP
# 81 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+772)
	addi	a0,a0,%lo(ct_out+772)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 86 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,256
	call	ct_set
	addi	a1,s0,320
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 90 "test.c" 1
	msettilemi 2
# 0 "" 2
# 92 "test.c" 1
	msettileni 3
# 0 "" 2
# 94 "test.c" 1
	msettileki 5
# 0 "" 2
# 96 "test.c" 1
	msettileni 1
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+1284)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+1284)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+1348)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+1348)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+1284)
	li	t1,16
 #APP
# 100 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1348)
 #APP
# 102 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1412)
	addi	a0,a0,%lo(ct_out+1412)
	call	ct_dump
	li	a5,3
	sw	a5,0(s1)
 #APP
# 107 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 111 "test.c" 1
	msettilemi 2
# 0 "" 2
# 113 "test.c" 1
	msettileni 3
# 0 "" 2
# 115 "test.c" 1
	msettileki 5
# 0 "" 2
# 117 "test.c" 1
	msettileni 0
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+1924)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+1924)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+1988)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+1988)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+1924)
	li	t1,16
 #APP
# 121 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1988)
 #APP
# 123 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s2,4
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 128 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,512
	mv	a0,s2
	call	ct_set
	addi	a1,s0,576
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 132 "test.c" 1
	msettilemi 2
# 0 "" 2
# 134 "test.c" 1
	msettileni 3
# 0 "" 2
# 136 "test.c" 1
	msettileki 5
# 0 "" 2
# 138 "test.c" 1
	msettileni 5
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+2564)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+2564)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+2628)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+2628)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+2564)
	li	t1,16
 #APP
# 142 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+2628)
 #APP
# 144 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2692)
	addi	a0,a0,%lo(ct_out+2692)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 149 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,640
	mv	a0,s2
	call	ct_set
	addi	a1,s0,704
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 153 "test.c" 1
	msettilemi 2
# 0 "" 2
# 155 "test.c" 1
	msettileni 3
# 0 "" 2
# 157 "test.c" 1
	msettileki 5
# 0 "" 2
# 159 "test.c" 1
	msettileni 1023
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+3204)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+3204)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+3268)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+3268)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+3204)
	li	t1,16
 #APP
# 163 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3268)
 #APP
# 165 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3332)
	addi	a0,a0,%lo(ct_out+3332)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 170 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,768
	call	ct_set
	addi	a1,s0,832
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 174 "test.c" 1
	msettilemi 2
# 0 "" 2
# 176 "test.c" 1
	msettileni 3
# 0 "" 2
# 178 "test.c" 1
	msettileki 5
# 0 "" 2
# 180 "test.c" 1
	msettileni 7
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+3844)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+3844)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+3908)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+3908)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+3844)
	li	t1,16
 #APP
# 184 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+3908)
 #APP
# 186 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3972)
	addi	a0,a0,%lo(ct_out+3972)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,7
	sw	a5,0(s1)
	lw	s2,16(sp)
	lw	s1,20(sp)
	lw	s3,12(sp)
	lw	s4,8(sp)
	li	a0,0
	addi	sp,sp,32
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	d0, @object
	.size	d0, 64
d0:
	.word	1285719092
	.word	-1491269998
	.word	-340165908
	.word	-702412859
	.word	909000584
	.word	1318418348
	.word	1608291069
	.word	-1889816732
	.word	1830641324
	.word	-613433921
	.word	-1865501139
	.word	-1138616219
	.word	722520609
	.word	-406030063
	.word	-143957635
	.word	369379614
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-98642529
	.word	-655001022
	.word	1658644741
	.word	1803685987
	.word	-99241785
	.word	23795142
	.word	1529652632
	.word	-905916908
	.word	2020786165
	.word	485223400
	.word	1122653373
	.word	-2099439930
	.word	-2104523770
	.word	1966159046
	.word	449907273
	.word	1269747804
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-321219467
	.word	-170347756
	.word	2112330353
	.word	929867286
	.word	-1213883368
	.word	-1007937129
	.word	-2137555675
	.word	117084759
	.word	830425791
	.word	-762239568
	.word	-1440917274
	.word	2133700252
	.word	-1395743997
	.word	1350155598
	.word	-1158075610
	.word	-993091333
	.type	d3, @object
	.size	d3, 64
d3:
	.word	1628570127
	.word	-2086660101
	.word	2092351943
	.word	413679630
	.word	-954170100
	.word	491513155
	.word	-986390172
	.word	-1610199929
	.word	1766295846
	.word	1665789878
	.word	-1740076765
	.word	-1513557435
	.word	-1116367506
	.word	755192851
	.word	-372853393
	.word	1389918180
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-1074050776
	.word	-2040641220
	.word	1058328301
	.word	-1891929690
	.word	-1449093967
	.word	-1588596821
	.word	1644306332
	.word	1108085630
	.word	1917297784
	.word	615210102
	.word	-1738529493
	.word	-289051614
	.word	-1271503779
	.word	1835159459
	.word	1684163630
	.word	224459223
	.type	d5, @object
	.size	d5, 64
d5:
	.word	328097678
	.word	1394201477
	.word	234985396
	.word	1584813878
	.word	-1227775341
	.word	-1971107143
	.word	-241836364
	.word	-1075296112
	.word	417733469
	.word	1007873565
	.word	621951377
	.word	1622381062
	.word	1530488922
	.word	90749170
	.word	654957255
	.word	1876184604
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-425246498
	.word	-1572872578
	.word	1960068967
	.word	-2123646456
	.word	-1940680208
	.word	-578945405
	.word	-65893595
	.word	1597892496
	.word	232048096
	.word	1207919739
	.word	-893428089
	.word	1037944680
	.word	558680655
	.word	-499104412
	.word	1697054398
	.word	1870443543
	.type	d7, @object
	.size	d7, 64
d7:
	.word	144002366
	.word	-876968573
	.word	1068234530
	.word	-1023361204
	.word	-652372221
	.word	-804436102
	.word	423715367
	.word	-118580085
	.word	1512541962
	.word	1045515602
	.word	1437768821
	.word	1533880165
	.word	-716656572
	.word	1200095287
	.word	1567939090
	.word	-1741196597
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1115855256
	.word	146755805
	.word	797673634
	.word	701529573
	.word	1946893332
	.word	1293207361
	.word	-1324111381
	.word	-451602305
	.word	1046525995
	.word	2078789575
	.word	-858581456
	.word	-1720974943
	.word	-348040988
	.word	2093883033
	.word	-1339136306
	.word	-2132629299
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-467569566
	.word	-1809641179
	.word	-1936393979
	.word	1714248725
	.word	-1194943231
	.word	359445151
	.word	-1864734650
	.word	2134606428
	.word	-682932613
	.word	125043581
	.word	-1780454320
	.word	752141972
	.word	131213636
	.word	1791953245
	.word	-1394812741
	.word	526648133
	.type	d10, @object
	.size	d10, 64
d10:
	.word	122199296
	.word	-2134047957
	.word	573155195
	.word	1668925182
	.word	-1297242250
	.word	-46155707
	.word	-476040917
	.word	1147814902
	.word	-1729492868
	.word	-2110137937
	.word	-507377076
	.word	-175444143
	.word	-2084363560
	.word	-54368677
	.word	1358792828
	.word	-1761054499
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-200348993
	.word	-923808222
	.word	600213670
	.word	-707133075
	.word	1225766971
	.word	107461009
	.word	-403769436
	.word	-1622305495
	.word	-1097782609
	.word	828608006
	.word	-1190035862
	.word	1203676209
	.word	-54583949
	.word	762317692
	.word	524069009
	.word	-85777268
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-107192151
	.word	253002547
	.word	469617356
	.word	1834328749
	.word	-1536770399
	.word	1818380134
	.word	-1816787404
	.word	-1650341510
	.word	210105879
	.word	-986305659
	.word	580917806
	.word	1218813572
	.word	-1913730183
	.word	546755412
	.word	997721062
	.word	1944135575
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1725711392
	.word	1942452169
	.word	872246837
	.word	800712260
	.word	1693232012
	.word	77047150
	.word	1363718484
	.word	2041203080
	.word	2013065858
	.word	410511328
	.word	-217694918
	.word	69207543
	.word	131181810
	.word	-2106339458
	.word	-2011160334
	.word	-971956625
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4484
ct_out:
	.zero	4484
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
