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
# 47 "test.c" 1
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
# 51 "test.c" 1
	msettilemi 2
# 0 "" 2
# 53 "test.c" 1
	msettileni 3
# 0 "" 2
# 55 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,3
 #APP
# 57 "test.c" 1
	msettilem t0  # msettilem t0 - t0 = 0x00000003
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
# 61 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+68)
 #APP
# 63 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+132)
	addi	a0,a0,%lo(ct_out+132)
	li	s2,1
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 68 "test.c" 1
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
# 72 "test.c" 1
	msettilemi 2
# 0 "" 2
# 74 "test.c" 1
	msettileni 3
# 0 "" 2
# 76 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,4
 #APP
# 78 "test.c" 1
	msettilem t0  # msettilem t0 - t0 = 0x00000004
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+644)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+644)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+708)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+708)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+644)
	li	t1,16
 #APP
# 82 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+708)
 #APP
# 84 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+772)
	addi	a0,a0,%lo(ct_out+772)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 89 "test.c" 1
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
# 93 "test.c" 1
	msettilemi 2
# 0 "" 2
# 95 "test.c" 1
	msettileni 3
# 0 "" 2
# 97 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	mv	t0,s2
 #APP
# 99 "test.c" 1
	msettilem t0  # msettilem t0 - t0 = 0x00000001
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
# 103 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1348)
 #APP
# 105 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1412)
	addi	a0,a0,%lo(ct_out+1412)
	call	ct_dump
	li	a5,3
	sw	a5,0(s1)
 #APP
# 110 "test.c" 1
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
# 114 "test.c" 1
	msettilemi 2
# 0 "" 2
# 116 "test.c" 1
	msettileni 3
# 0 "" 2
# 118 "test.c" 1
	msettileki 5
# 0 "" 2
# 120 "test.c" 1
	msettilem t0  # msettilem t0 - t0 = 0x00000000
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
# 124 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1988)
 #APP
# 126 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s2,4
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 131 "test.c" 1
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
# 135 "test.c" 1
	msettilemi 2
# 0 "" 2
# 137 "test.c" 1
	msettileni 3
# 0 "" 2
# 139 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,5
 #APP
# 141 "test.c" 1
	msettilem t0  # msettilem t0 - t0 = 0x00000005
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
# 145 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+2628)
 #APP
# 147 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2692)
	addi	a0,a0,%lo(ct_out+2692)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 152 "test.c" 1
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
# 156 "test.c" 1
	msettilemi 2
# 0 "" 2
# 158 "test.c" 1
	msettileni 3
# 0 "" 2
# 160 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,-1
 #APP
# 162 "test.c" 1
	msettilem t0  # msettilem t0 - t0 = 0xFFFFFFFF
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
# 166 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3268)
 #APP
# 168 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3332)
	addi	a0,a0,%lo(ct_out+3332)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 173 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s2
	call	ct_set
	addi	a1,s0,832
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 177 "test.c" 1
	msettilemi 2
# 0 "" 2
# 179 "test.c" 1
	msettileni 3
# 0 "" 2
# 181 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,-2147483648
 #APP
# 183 "test.c" 1
	msettilem t0  # msettilem t0 - t0 = 0x80000000
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+3844)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+3844)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+3908)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+3908)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+3844)
	li	t1,16
 #APP
# 187 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3908)
 #APP
# 189 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3972)
	addi	a0,a0,%lo(ct_out+3972)
	call	ct_dump
	li	a5,7
	sw	a5,0(s1)
 #APP
# 194 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,896
	call	ct_set
	addi	a1,s0,960
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 198 "test.c" 1
	msettilemi 2
# 0 "" 2
# 200 "test.c" 1
	msettileni 3
# 0 "" 2
# 202 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,65536
	addi	t0,t0,2
 #APP
# 204 "test.c" 1
	msettilem t0  # msettilem t0 - t0 = 0x00010002
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+4484)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+4484)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+4548)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+4548)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+4484)
	li	t1,16
 #APP
# 208 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+4548)
 #APP
# 210 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,8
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
	.word	2019667584
	.word	-1774080388
	.word	-1093292264
	.word	778803850
	.word	-2074382393
	.word	1731314620
	.word	935145459
	.word	-1821051813
	.word	-2004430527
	.word	261298723
	.word	-1616106986
	.word	1943229869
	.word	165943491
	.word	1778767733
	.word	676714735
	.word	-798634615
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1968640985
	.word	-1129548777
	.word	612086759
	.word	845632676
	.word	-1466938912
	.word	511197479
	.word	-364874306
	.word	-676914887
	.word	-252249809
	.word	1975122546
	.word	-1289954688
	.word	1462760264
	.word	-1097061815
	.word	2033827468
	.word	-1125605917
	.word	-1562793970
	.type	d2, @object
	.size	d2, 64
d2:
	.word	65671219
	.word	2057392877
	.word	-1772046080
	.word	800394166
	.word	-5912381
	.word	1939225858
	.word	1254765225
	.word	-359079106
	.word	340810014
	.word	-1837065946
	.word	2116428486
	.word	-187928097
	.word	977091899
	.word	-1933598053
	.word	-1728885778
	.word	-1116383925
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1448209950
	.word	-1046107854
	.word	-1235612039
	.word	365146093
	.word	1004021874
	.word	1346087097
	.word	-1657167573
	.word	1556314740
	.word	-1269970149
	.word	-1086622557
	.word	-1297835836
	.word	1129302924
	.word	620269770
	.word	1364285321
	.word	-328957035
	.word	1361999080
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-226708359
	.word	1904648361
	.word	-276819310
	.word	848341620
	.word	1162037469
	.word	378850098
	.word	2116525353
	.word	-767953904
	.word	1354763730
	.word	-891235904
	.word	1189236088
	.word	1563280302
	.word	2138127298
	.word	-1016371390
	.word	-1597778646
	.word	-286306724
	.type	d5, @object
	.size	d5, 64
d5:
	.word	883048052
	.word	228010437
	.word	-188234062
	.word	1326046046
	.word	-107729251
	.word	785596504
	.word	-1459166830
	.word	-178239236
	.word	-1540906021
	.word	2140475984
	.word	735459411
	.word	1465929746
	.word	30984132
	.word	-2071131003
	.word	1392993894
	.word	-860649751
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1833597583
	.word	-619115222
	.word	217791610
	.word	-1302391265
	.word	-341129554
	.word	728618938
	.word	367226909
	.word	-378501493
	.word	-1196185709
	.word	489412521
	.word	-723254157
	.word	1229455103
	.word	-1207823194
	.word	-1659625942
	.word	-1192555293
	.word	141210569
	.type	d7, @object
	.size	d7, 64
d7:
	.word	665784531
	.word	-760795342
	.word	-331056411
	.word	632726726
	.word	386299623
	.word	1155906803
	.word	-1232271142
	.word	-1124237715
	.word	-1516267791
	.word	-524419568
	.word	-1452601616
	.word	-390598721
	.word	-2043271391
	.word	1885396681
	.word	-1039926149
	.word	1816107406
	.type	d8, @object
	.size	d8, 64
d8:
	.word	780905627
	.word	-1136167610
	.word	-1529793514
	.word	582164528
	.word	-2036526224
	.word	1004239044
	.word	1980490388
	.word	-1549861271
	.word	-1228642761
	.word	-1782752561
	.word	-2112630168
	.word	133917491
	.word	1862882054
	.word	-83442903
	.word	1229889172
	.word	1590220080
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-1308649907
	.word	-1490716023
	.word	-626638847
	.word	524742732
	.word	146621745
	.word	867012213
	.word	1604055754
	.word	849897132
	.word	-1971163000
	.word	400570148
	.word	1894296
	.word	1030507410
	.word	1189701363
	.word	-1522376487
	.word	693416442
	.word	1773538860
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-847740276
	.word	-975104485
	.word	255892524
	.word	-288944383
	.word	1957407177
	.word	568804097
	.word	246568397
	.word	354985415
	.word	293512359
	.word	-391784363
	.word	-925491298
	.word	261067270
	.word	-2051593886
	.word	963323792
	.word	-1969357613
	.word	863634263
	.type	d11, @object
	.size	d11, 64
d11:
	.word	228314163
	.word	439081
	.word	-1430637759
	.word	738542329
	.word	-589057391
	.word	-633534453
	.word	1871307649
	.word	346888282
	.word	-1094845489
	.word	-1251790613
	.word	2035658088
	.word	465783460
	.word	1571698354
	.word	1770040178
	.word	-779389524
	.word	1849505135
	.type	d12, @object
	.size	d12, 64
d12:
	.word	877010561
	.word	1903019179
	.word	-362699635
	.word	2130249571
	.word	907600829
	.word	-728725234
	.word	1033698816
	.word	-1073343805
	.word	-306106169
	.word	-1016329319
	.word	-847327646
	.word	-885490195
	.word	1566329730
	.word	-243436533
	.word	-1578944806
	.word	764376860
	.type	d13, @object
	.size	d13, 64
d13:
	.word	319219912
	.word	-1270208488
	.word	-1040535808
	.word	2092365206
	.word	1509424520
	.word	-487793594
	.word	1938942035
	.word	-481012432
	.word	-821150087
	.word	-2080366612
	.word	-1286521240
	.word	-717565340
	.word	1463206310
	.word	681078774
	.word	956223232
	.word	754710377
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1411773378
	.word	-1962493349
	.word	-1197675470
	.word	1148144403
	.word	233040539
	.word	776773523
	.word	2024471395
	.word	-1938058002
	.word	-468659388
	.word	-1237034196
	.word	491123628
	.word	-547926360
	.word	2047344387
	.word	345231817
	.word	-1085005777
	.word	1071043631
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1897794956
	.word	-1394784445
	.word	-1596476877
	.word	-686235517
	.word	285789874
	.word	-46735378
	.word	1646218547
	.word	-599199649
	.word	-565103284
	.word	1807806292
	.word	-1990343227
	.word	1824107029
	.word	1820680459
	.word	124793148
	.word	275687473
	.word	-478365650
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
