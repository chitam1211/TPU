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
	sw	s5,4(sp)
 #APP
# 59 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,5
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,6
	call	ct_set
	addi	a1,s0,128
	li	a0,4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 64 "test.c" 1
	msettilemi 4
# 0 "" 2
# 66 "test.c" 1
	msettileni 4
# 0 "" 2
# 68 "test.c" 1
	msettileki 4
# 0 "" 2
# 70 "test.c" 1
	msrl.w.mv.i acc0, acc1, acc2, 0  # msrl.w.mv.i acc0, acc1, acc2[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	addi	a0,a0,%lo(ct_out+4)
	call	ct_dump
	lui	s5,%hi(ct_out)
	addi	s5,s5,%lo(ct_out)
	li	a5,1
	sw	a5,0(s5)
 #APP
# 75 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,6
	addi	a1,s0,192
	call	ct_set
	addi	a1,s0,256
	li	a0,4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 79 "test.c" 1
	msettilemi 4
# 0 "" 2
# 81 "test.c" 1
	msettileni 4
# 0 "" 2
# 83 "test.c" 1
	msettileki 4
# 0 "" 2
# 85 "test.c" 1
	msrl.w.mv.i acc3, acc2, acc0, 2  # msrl.w.mv.i acc3, acc2, acc0[2]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s5)
 #APP
# 90 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,320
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
# 95 "test.c" 1
	msettilemi 2
# 0 "" 2
# 97 "test.c" 1
	msettileni 3
# 0 "" 2
# 99 "test.c" 1
	msettileki 4
# 0 "" 2
# 101 "test.c" 1
	msrl.w.mv.i acc3, acc1, acc2, 3  # msrl.w.mv.i acc3, acc1, acc2[3]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s5)
 #APP
# 106 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,512
	call	ct_set
	addi	a1,s0,576
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 110 "test.c" 1
	msettilemi 4
# 0 "" 2
# 112 "test.c" 1
	msettileni 4
# 0 "" 2
# 114 "test.c" 1
	msettileki 4
# 0 "" 2
# 116 "test.c" 1
	msrl.w.mv.i acc0, acc1, acc2, 1  # msrl.w.mv.i acc0, acc1, acc2[1]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s3,4
	call	ct_dump
	sw	s3,0(s5)
 #APP
# 121 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,640
	call	ct_set
	addi	a1,s0,704
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 125 "test.c" 1
	msettilemi 4
# 0 "" 2
# 127 "test.c" 1
	msettileni 4
# 0 "" 2
# 129 "test.c" 1
	msettileki 4
# 0 "" 2
# 131 "test.c" 1
	msrl.w.mv.i acc0, acc1, acc2, 3  # msrl.w.mv.i acc0, acc1, acc2[3]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s1,5
	call	ct_dump
	sw	s1,0(s5)
 #APP
# 136 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s1
	call	ct_set
	addi	a1,s0,832
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 140 "test.c" 1
	msettilemi 4
# 0 "" 2
# 142 "test.c" 1
	msettileni 4
# 0 "" 2
# 144 "test.c" 1
	msettileki 4
# 0 "" 2
# 146 "test.c" 1
	msrl.w.mv.i acc1, acc1, acc2, 0  # msrl.w.mv.i acc1, acc1, acc2[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s2,6
	call	ct_dump
	sw	s2,0(s5)
 #APP
# 151 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,896
	mv	a0,s1
	call	ct_set
	addi	a1,s0,960
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 155 "test.c" 1
	msettilemi 4
# 0 "" 2
# 157 "test.c" 1
	msettileni 4
# 0 "" 2
# 159 "test.c" 1
	msettileki 4
# 0 "" 2
# 161 "test.c" 1
	msrl.w.mv.i acc2, acc1, acc2, 1  # msrl.w.mv.i acc2, acc1, acc2[1]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s4,7
	call	ct_dump
	sw	s4,0(s5)
 #APP
# 166 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1024
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1152
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 171 "test.c" 1
	msettilemi 1
# 0 "" 2
# 173 "test.c" 1
	msettileni 1
# 0 "" 2
# 175 "test.c" 1
	msettileki 4
# 0 "" 2
# 177 "test.c" 1
	msrl.w.mv.i acc1, acc0, acc3, 2  # msrl.w.mv.i acc1, acc0, acc3[2]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s5)
 #APP
# 182 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1216
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1280
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 186 "test.c" 1
	msettilemi 0
# 0 "" 2
# 188 "test.c" 1
	msettileni 4
# 0 "" 2
# 190 "test.c" 1
	msettileki 4
# 0 "" 2
# 192 "test.c" 1
	msrl.w.mv.i acc0, acc1, acc2, 0  # msrl.w.mv.i acc0, acc1, acc2[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s5)
 #APP
# 197 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s4
	addi	a1,s0,1344
	call	ct_set
	mv	a0,s3
	addi	a1,s0,1408
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 201 "test.c" 1
	msettilemi 7
# 0 "" 2
# 203 "test.c" 1
	msettileni 9
# 0 "" 2
# 205 "test.c" 1
	msettileki 4
# 0 "" 2
# 207 "test.c" 1
	msrl.w.mv.i acc1, acc3, acc0, 0  # msrl.w.mv.i acc1, acc3, acc0[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s5)
 #APP
# 212 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1472
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1536
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 216 "test.c" 1
	msettilemi 4
# 0 "" 2
# 218 "test.c" 1
	msettileni 4
# 0 "" 2
# 220 "test.c" 1
	msettileki 4
# 0 "" 2
# 222 "test.c" 1
	.word 0x8453122b  # msrl.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	li	a5,11
	sw	a5,0(s5)
 #APP
# 227 "test.c" 1
	# ---- CASE 12 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s1
	addi	a1,s0,1600
	call	ct_set
	addi	a1,s0,1664
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 231 "test.c" 1
	msettilemi 4
# 0 "" 2
# 233 "test.c" 1
	msettileni 4
# 0 "" 2
# 235 "test.c" 1
	msettileki 4
# 0 "" 2
# 237 "test.c" 1
	msrl.w.mv.i acc0, acc1, acc2, 4  # msrl.w.mv.i acc0, acc1, acc2[4]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5636)
	addi	a0,a0,%lo(ct_out+5636)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,12
	sw	a5,0(s5)
	lw	s1,20(sp)
	lw	s2,16(sp)
	lw	s3,12(sp)
	lw	s4,8(sp)
	lw	s5,4(sp)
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
	.word	2041742555
	.word	-1932409944
	.word	729134658
	.word	-1812566742
	.word	-1734575584
	.word	-1476123608
	.word	1169413764
	.word	-364621084
	.word	-217727372
	.word	-764758488
	.word	883241539
	.word	863285177
	.word	1098565944
	.word	32263605
	.word	2005395805
	.word	-2120864049
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1624290197
	.word	-1600518904
	.word	24532883
	.word	796589626
	.word	1707823110
	.word	1149306899
	.word	1847353444
	.word	-1166711285
	.word	1269693979
	.word	-1323040663
	.word	-1857065231
	.word	-1158108730
	.word	1307158307
	.word	-2125635890
	.word	-1311062803
	.word	123949212
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1096384160
	.word	905124668
	.word	-558324320
	.word	-1711257362
	.word	-2023753257
	.word	-2053551861
	.word	1709645398
	.word	1056416037
	.word	1284426555
	.word	371834766
	.word	1955551351
	.word	-1691291107
	.word	449904010
	.word	162431489
	.word	1592062194
	.word	-705805925
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-2147483648
	.word	305419896
	.word	-1
	.word	2147483647
	.word	-252645136
	.word	1
	.word	65535
	.word	-65536
	.word	-2147483647
	.word	-559038737
	.word	256
	.word	1073741824
	.word	-1073741824
	.word	252645135
	.word	3
	.word	-2023406815
	.type	d4, @object
	.size	d4, 64
d4:
	.word	0
	.word	1
	.word	2
	.word	3
	.word	4
	.word	5
	.word	8
	.word	16
	.word	31
	.word	1
	.word	7
	.word	12
	.word	3
	.word	30
	.word	0
	.word	15
	.type	d5, @object
	.size	d5, 64
d5:
	.word	2032366634
	.word	-679132637
	.word	1046822387
	.word	-27937883
	.word	-684002377
	.word	772697739
	.word	-1203439983
	.word	1930942389
	.word	386927172
	.word	1017069159
	.word	-614410266
	.word	-1177000862
	.word	1473547718
	.word	782764501
	.word	-602591801
	.word	-1660456585
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1962555764
	.word	-618876828
	.word	132854725
	.word	-426844662
	.word	1876601272
	.word	1041600659
	.word	-1157287746
	.word	1733943709
	.word	1358853367
	.word	-651138653
	.word	193055964
	.word	434677753
	.word	-1698751496
	.word	1739464708
	.word	-1158860972
	.word	-1477828081
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1121227530
	.word	-549305071
	.word	1807955975
	.word	495963117
	.word	-2072165664
	.word	1217824765
	.word	-1744318202
	.word	-785363858
	.word	432566043
	.word	1225527707
	.word	-1569552335
	.word	-1953166542
	.word	-157623709
	.word	716596664
	.word	1132515456
	.word	1898188197
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-1
	.word	2147483647
	.word	-2147483647
	.word	305419896
	.word	1
	.word	-1
	.word	-2147483648
	.word	-1515870811
	.word	2147483647
	.word	-1
	.word	1
	.word	-889275714
	.type	d9, @object
	.size	d9, 64
d9:
	.word	0
	.word	31
	.word	32
	.word	33
	.word	63
	.word	-1
	.word	-2147483648
	.word	2147483617
	.word	1
	.word	16
	.word	31
	.word	0
	.word	32
	.word	63
	.word	-32
	.word	5
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-1
	.word	2147483647
	.word	-2147483647
	.word	305419896
	.word	1
	.word	-1
	.word	-2147483648
	.word	-1515870811
	.word	2147483647
	.word	-1
	.word	1
	.word	-889275714
	.type	d11, @object
	.size	d11, 64
d11:
	.word	0
	.word	31
	.word	32
	.word	33
	.word	63
	.word	-1
	.word	-2147483648
	.word	2147483617
	.word	1
	.word	16
	.word	31
	.word	0
	.word	32
	.word	63
	.word	-32
	.word	5
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1168909221
	.word	-1816257528
	.word	631929801
	.word	686051166
	.word	1385195162
	.word	609291294
	.word	-1014607239
	.word	-1070894814
	.word	-2119501688
	.word	-1251770205
	.word	1986614280
	.word	1009859543
	.word	1721186807
	.word	1857861907
	.word	-161731537
	.word	-1767916272
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-2012079490
	.word	-1054964575
	.word	-1491751223
	.word	-843272917
	.word	1570849974
	.word	-246560627
	.word	1864727291
	.word	1422481090
	.word	1398722127
	.word	820514659
	.word	-1565520104
	.word	563491532
	.word	-1872767952
	.word	-1681506235
	.word	1710285178
	.word	1178985093
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1461697991
	.word	895194539
	.word	1571732180
	.word	-766783591
	.word	-936825298
	.word	459155930
	.word	-1245993833
	.word	-144453414
	.word	-1404964880
	.word	1767339235
	.word	-383033803
	.word	1394849365
	.word	-480431003
	.word	591179125
	.word	-934660773
	.word	800096309
	.type	d15, @object
	.size	d15, 64
d15:
	.word	360677680
	.word	-1750746313
	.word	-960258388
	.word	-132514407
	.word	-1806526372
	.word	-1520743707
	.word	-1611005770
	.word	1853745769
	.word	558535657
	.word	-1861605768
	.word	189409716
	.word	-1582166524
	.word	168692185
	.word	1237768734
	.word	-214757490
	.word	1671527944
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-1615557311
	.word	1000022606
	.word	365116266
	.word	1513606448
	.word	465312197
	.word	-1029976739
	.word	406581184
	.word	-628389069
	.word	747697601
	.word	-1067817505
	.word	-1712635118
	.word	1593731511
	.word	-1997128915
	.word	418273198
	.word	-950159537
	.word	1879287329
	.type	d17, @object
	.size	d17, 64
d17:
	.word	257059433
	.word	-1976135653
	.word	-2024204018
	.word	1013656655
	.word	207788615
	.word	1629716522
	.word	-2087834722
	.word	-2103865010
	.word	-1908819431
	.word	-308725762
	.word	1174777562
	.word	-333013445
	.word	-2083993147
	.word	-1772317057
	.word	-811304807
	.word	-1693252451
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-786506209
	.word	1767825393
	.word	881674115
	.word	324261304
	.word	502786991
	.word	-682256711
	.word	-634450541
	.word	-37854973
	.word	1536150445
	.word	650676791
	.word	-1298561463
	.word	-330944143
	.word	295569079
	.word	347764324
	.word	798162688
	.word	-1012200824
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1851341019
	.word	358989805
	.word	-1352321085
	.word	-1114498971
	.word	-794641564
	.word	1870111809
	.word	1645928079
	.word	-1005186051
	.word	559658515
	.word	934082603
	.word	-761896147
	.word	-43496860
	.word	1834536227
	.word	994172869
	.word	1223023694
	.word	1303387902
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1649671512
	.word	-624881586
	.word	-421819269
	.word	1450854174
	.word	376390429
	.word	-1964911621
	.word	-68245935
	.word	-740906030
	.word	160588822
	.word	534515210
	.word	1938150794
	.word	-2007907689
	.word	-1074252053
	.word	-628269376
	.word	2110840600
	.word	-1348043199
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-652267032
	.word	-262249499
	.word	-816978914
	.word	1381070354
	.word	1960541570
	.word	-1417853015
	.word	1247434338
	.word	794853534
	.word	590020406
	.word	36826344
	.word	-740160610
	.word	-154859274
	.word	2035050790
	.word	199445392
	.word	1051165959
	.word	-752369333
	.type	d22, @object
	.size	d22, 64
d22:
	.word	732773818
	.word	-71568440
	.word	-1533091825
	.word	332335241
	.word	-2039783138
	.word	-1289508591
	.word	-2056459895
	.word	-434403096
	.word	-628284369
	.word	758689975
	.word	-633985532
	.word	-1887749339
	.word	-197913845
	.word	-7913441
	.word	231849691
	.word	376579331
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-966756992
	.word	-596809190
	.word	-1494656469
	.word	-193283903
	.word	-1048785091
	.word	186697378
	.word	227806189
	.word	-2068892349
	.word	255386333
	.word	-666331668
	.word	-1143570734
	.word	-1368405561
	.word	-1421642666
	.word	-913369087
	.word	-1773999790
	.word	-735586114
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1874854513
	.word	779434945
	.word	-845842430
	.word	453834248
	.word	456835935
	.word	513000214
	.word	-2002094896
	.word	1599826166
	.word	306210234
	.word	964797274
	.word	-602632675
	.word	-1822367972
	.word	-162016203
	.word	19090700
	.word	-364638183
	.word	948747958
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1352510766
	.word	-1822036545
	.word	1938290717
	.word	-739397906
	.word	1727330427
	.word	-1676385913
	.word	-2145519659
	.word	-1150354398
	.word	1605761414
	.word	1277623940
	.word	-1063410945
	.word	-638756487
	.word	-1652036000
	.word	1835487822
	.word	-1628969082
	.word	1980015944
	.type	d26, @object
	.size	d26, 64
d26:
	.word	636177528
	.word	-2138687676
	.word	-25167272
	.word	791426753
	.word	1796250546
	.word	-188781660
	.word	1909278617
	.word	1698465251
	.word	1833507750
	.word	-860947921
	.word	-1212672007
	.word	761225537
	.word	-1903430161
	.word	1300121740
	.word	-1541377693
	.word	-1416742718
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
