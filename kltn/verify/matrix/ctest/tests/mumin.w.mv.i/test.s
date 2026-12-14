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
	mumin.w.mv.i acc0, acc1, acc2, 0  # mumin.w.mv.i acc0, acc1, acc2[0]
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
	mumin.w.mv.i acc3, acc2, acc0, 2  # mumin.w.mv.i acc3, acc2, acc0[2]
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
	mumin.w.mv.i acc3, acc1, acc2, 3  # mumin.w.mv.i acc3, acc1, acc2[3]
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
	mumin.w.mv.i acc0, acc1, acc2, 1  # mumin.w.mv.i acc0, acc1, acc2[1]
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
	mumin.w.mv.i acc0, acc1, acc2, 3  # mumin.w.mv.i acc0, acc1, acc2[3]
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
	mumin.w.mv.i acc1, acc1, acc2, 0  # mumin.w.mv.i acc1, acc1, acc2[0]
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
	mumin.w.mv.i acc2, acc1, acc2, 1  # mumin.w.mv.i acc2, acc1, acc2[1]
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
	mumin.w.mv.i acc1, acc0, acc3, 2  # mumin.w.mv.i acc1, acc0, acc3[2]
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
	mumin.w.mv.i acc0, acc1, acc2, 0  # mumin.w.mv.i acc0, acc1, acc2[0]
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
	mumin.w.mv.i acc1, acc3, acc0, 0  # mumin.w.mv.i acc1, acc3, acc0[0]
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
	.word 0x7453122b  # mumin.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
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
	mumin.w.mv.i acc0, acc1, acc2, 4  # mumin.w.mv.i acc0, acc1, acc2[4]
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
	.word	-1689290877
	.word	-1375529228
	.word	758685595
	.word	947024556
	.word	1686313102
	.word	-1204214720
	.word	-166190829
	.word	804056574
	.word	1624327497
	.word	1075257531
	.word	-1818813920
	.word	-1077401495
	.word	550039950
	.word	-304739099
	.word	1534627071
	.word	-976935856
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-916272490
	.word	-288364346
	.word	1150011517
	.word	-177901142
	.word	-1814930806
	.word	1703375901
	.word	-82615118
	.word	-1003073319
	.word	279262335
	.word	-1088115479
	.word	1302172753
	.word	-2113376966
	.word	1042299648
	.word	-710943021
	.word	2139366189
	.word	1076023836
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-892571316
	.word	-917518476
	.word	-1531849731
	.word	1862369870
	.word	-1288802006
	.word	-1340545932
	.word	-30338402
	.word	-1375925814
	.word	-1634358455
	.word	-1088645979
	.word	-27728232
	.word	1216417484
	.word	-1740584584
	.word	1180977390
	.word	-1651340861
	.word	-2121277105
	.type	d3, @object
	.size	d3, 64
d3:
	.word	10
	.word	20
	.word	30
	.word	40
	.word	-5
	.word	-15
	.word	25
	.word	35
	.word	1000
	.word	-2000
	.word	3000
	.word	-4000
	.word	7
	.word	0
	.word	-1
	.word	123456
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1
	.word	2
	.word	3
	.word	4
	.word	5
	.word	-6
	.word	7
	.word	-8
	.word	100
	.word	200
	.word	-300
	.word	400
	.word	-7
	.word	9
	.word	1
	.word	-654321
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1460570972
	.word	508805783
	.word	-1199441205
	.word	-946326062
	.word	1111301290
	.word	1400614530
	.word	1375463366
	.word	237602915
	.word	-1349267906
	.word	-1005626828
	.word	-193037211
	.word	-1171153795
	.word	-1878518377
	.word	209462390
	.word	-2122762147
	.word	-1893582564
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-326992238
	.word	-1293853326
	.word	-1089375958
	.word	1116337388
	.word	949570433
	.word	76349694
	.word	-1961423761
	.word	778946105
	.word	-1108524698
	.word	-946723040
	.word	814850577
	.word	-448208845
	.word	-713321583
	.word	-1910747891
	.word	-708368437
	.word	1507724413
	.type	d7, @object
	.size	d7, 64
d7:
	.word	895497055
	.word	903412490
	.word	-987350388
	.word	1479009785
	.word	-1438619492
	.word	1658558434
	.word	34686820
	.word	-3775087
	.word	1859527962
	.word	-780008409
	.word	462628530
	.word	-31292221
	.word	836709848
	.word	-748239851
	.word	174570627
	.word	-701055692
	.type	d8, @object
	.size	d8, 64
d8:
	.word	2147483647
	.word	-2147483648
	.word	-1
	.word	0
	.word	2147483647
	.word	-2147483648
	.word	-1
	.word	0
	.word	1
	.word	-2
	.word	2147483647
	.word	-2147483648
	.word	2147483646
	.word	-2147483647
	.word	65535
	.word	-65536
	.type	d9, @object
	.size	d9, 64
d9:
	.word	1
	.word	-1
	.word	1
	.word	-1
	.word	2147483647
	.word	-2147483648
	.word	-2147483648
	.word	2147483647
	.word	-2147483648
	.word	2147483647
	.word	-1
	.word	-2147483648
	.word	2
	.word	-2
	.word	65536
	.word	65536
	.type	d10, @object
	.size	d10, 64
d10:
	.word	2147483647
	.word	-2147483648
	.word	-1
	.word	0
	.word	2147483647
	.word	-2147483648
	.word	-1
	.word	0
	.word	1
	.word	-2
	.word	2147483647
	.word	-2147483648
	.word	2147483646
	.word	-2147483647
	.word	65535
	.word	-65536
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1
	.word	-1
	.word	1
	.word	-1
	.word	2147483647
	.word	-2147483648
	.word	-2147483648
	.word	2147483647
	.word	-2147483648
	.word	2147483647
	.word	-1
	.word	-2147483648
	.word	2
	.word	-2
	.word	65536
	.word	65536
	.type	d12, @object
	.size	d12, 64
d12:
	.word	2008055612
	.word	-755071475
	.word	1901492097
	.word	449337233
	.word	1811002886
	.word	1625511727
	.word	1717226323
	.word	-1501027828
	.word	1293676266
	.word	-1150647860
	.word	1344679930
	.word	-1494050383
	.word	-1479659973
	.word	607765902
	.word	-206392224
	.word	-1919017447
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1401738472
	.word	1163866706
	.word	1386092023
	.word	-47594287
	.word	-84585484
	.word	-1718733160
	.word	1626858337
	.word	846261350
	.word	73649620
	.word	848217208
	.word	1386659457
	.word	1203833340
	.word	-1775835513
	.word	1379064771
	.word	-580749642
	.word	-976431308
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1227169014
	.word	-1417732393
	.word	-429800891
	.word	-375199228
	.word	-1546241679
	.word	-469027267
	.word	-819943213
	.word	-1009757248
	.word	-549127153
	.word	-1421429464
	.word	-1776884050
	.word	1601759451
	.word	1455881470
	.word	-1562489954
	.word	-1913142740
	.word	1911119970
	.type	d15, @object
	.size	d15, 64
d15:
	.word	685412164
	.word	728430702
	.word	1709590909
	.word	-580156145
	.word	170432225
	.word	-823112978
	.word	-1303462838
	.word	1836153241
	.word	950256083
	.word	-105496349
	.word	1222847291
	.word	716409857
	.word	-602818621
	.word	1830840310
	.word	2006701962
	.word	2035658086
	.type	d16, @object
	.size	d16, 64
d16:
	.word	166463985
	.word	164191417
	.word	1301885868
	.word	1038121385
	.word	1592757620
	.word	-582986017
	.word	-278753166
	.word	-815178695
	.word	-1346722865
	.word	-444132229
	.word	1056717372
	.word	2132688552
	.word	-1444605103
	.word	795285017
	.word	-1997050
	.word	-122381322
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-933532645
	.word	460951493
	.word	1094250165
	.word	-133317430
	.word	-608626851
	.word	-253542837
	.word	1907056609
	.word	1053113769
	.word	1497902782
	.word	188713156
	.word	1497882336
	.word	1496304588
	.word	682312744
	.word	-282067063
	.word	635114198
	.word	-523285658
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1077601309
	.word	-1762238273
	.word	-322298298
	.word	703394966
	.word	397222461
	.word	-1602143304
	.word	643634457
	.word	-1513175136
	.word	806565089
	.word	603983193
	.word	-1127419051
	.word	-1432455384
	.word	-323517904
	.word	-1241258645
	.word	-10865761
	.word	-1918497908
	.type	d19, @object
	.size	d19, 64
d19:
	.word	70924892
	.word	1387166381
	.word	42903087
	.word	1075840519
	.word	122664537
	.word	1159089484
	.word	696765369
	.word	-1701628920
	.word	-2101602941
	.word	-197030857
	.word	-814531134
	.word	1372346110
	.word	-1319921627
	.word	-1033564888
	.word	1639780318
	.word	977401742
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-3167741
	.word	-1020499745
	.word	699683003
	.word	-1057723974
	.word	1996627644
	.word	-1216575834
	.word	-1138028806
	.word	1235851475
	.word	1586212232
	.word	1142602197
	.word	783093585
	.word	1857960298
	.word	569941533
	.word	562257686
	.word	1044953279
	.word	1048118268
	.type	d21, @object
	.size	d21, 64
d21:
	.word	288085017
	.word	1752245974
	.word	1693548713
	.word	1737974736
	.word	1415656388
	.word	-2070752768
	.word	-876771852
	.word	-1949254690
	.word	197950580
	.word	-1259359430
	.word	2073547726
	.word	-2136656997
	.word	-2042871780
	.word	981888107
	.word	773918626
	.word	628209634
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-931960958
	.word	2024973275
	.word	1493408097
	.word	847545472
	.word	1602326118
	.word	-1995060980
	.word	239990746
	.word	1614825992
	.word	-1120206326
	.word	-774666680
	.word	-1930370945
	.word	642231461
	.word	-185605183
	.word	-1086520222
	.word	-1651595892
	.word	-1569512284
	.type	d23, @object
	.size	d23, 64
d23:
	.word	981376449
	.word	948028238
	.word	2107847619
	.word	-2003043835
	.word	928698163
	.word	1809432274
	.word	-911801920
	.word	-631977815
	.word	2065201756
	.word	-1893304069
	.word	-247558554
	.word	-1565566847
	.word	-1196386333
	.word	-1211871626
	.word	584489329
	.word	1754020501
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-163844438
	.word	-1275843811
	.word	1614414867
	.word	945786160
	.word	-1647720103
	.word	-4696733
	.word	1831847417
	.word	885371112
	.word	344975824
	.word	1356161940
	.word	2935775
	.word	-739974
	.word	-492126742
	.word	-1103515240
	.word	-1185602322
	.word	108907767
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-528858733
	.word	1124261348
	.word	1256330462
	.word	674107209
	.word	1101071042
	.word	-1519365476
	.word	-585620608
	.word	331548150
	.word	280017684
	.word	603682992
	.word	-1993517107
	.word	1602853784
	.word	-1296924367
	.word	-730668308
	.word	353228159
	.word	2055045919
	.type	d26, @object
	.size	d26, 64
d26:
	.word	1425491133
	.word	1178421547
	.word	-1824786149
	.word	1627514771
	.word	1420788334
	.word	-529885359
	.word	-104126392
	.word	275980396
	.word	-748779467
	.word	1918939063
	.word	11708020
	.word	-1037445338
	.word	1635617760
	.word	1914837722
	.word	1301299108
	.word	1180660532
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
