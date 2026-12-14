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
# 52 "test.c" 1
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
# 57 "test.c" 1
	msettilemi 4
# 0 "" 2
# 59 "test.c" 1
	msettileni 4
# 0 "" 2
# 61 "test.c" 1
	msettileki 4
# 0 "" 2
# 63 "test.c" 1
	mumax.w.mm acc0, acc1, acc2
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
# 68 "test.c" 1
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
# 72 "test.c" 1
	msettilemi 4
# 0 "" 2
# 74 "test.c" 1
	msettileni 4
# 0 "" 2
# 76 "test.c" 1
	msettileki 4
# 0 "" 2
# 78 "test.c" 1
	mumax.w.mm acc3, acc2, acc0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s5)
 #APP
# 83 "test.c" 1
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
# 88 "test.c" 1
	msettilemi 3
# 0 "" 2
# 90 "test.c" 1
	msettileni 2
# 0 "" 2
# 92 "test.c" 1
	msettileki 4
# 0 "" 2
# 94 "test.c" 1
	mumax.w.mm acc3, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s5)
 #APP
# 99 "test.c" 1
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
# 103 "test.c" 1
	msettilemi 4
# 0 "" 2
# 105 "test.c" 1
	msettileni 4
# 0 "" 2
# 107 "test.c" 1
	msettileki 4
# 0 "" 2
# 109 "test.c" 1
	mumax.w.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s3,4
	call	ct_dump
	sw	s3,0(s5)
 #APP
# 114 "test.c" 1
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
# 118 "test.c" 1
	msettilemi 4
# 0 "" 2
# 120 "test.c" 1
	msettileni 4
# 0 "" 2
# 122 "test.c" 1
	msettileki 4
# 0 "" 2
# 124 "test.c" 1
	mumax.w.mm acc1, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s1,5
	call	ct_dump
	sw	s1,0(s5)
 #APP
# 129 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,6
	addi	a1,s0,768
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 132 "test.c" 1
	msettilemi 4
# 0 "" 2
# 134 "test.c" 1
	msettileni 4
# 0 "" 2
# 136 "test.c" 1
	msettileki 4
# 0 "" 2
# 138 "test.c" 1
	mumax.w.mm acc2, acc2, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s2,6
	call	ct_dump
	sw	s2,0(s5)
 #APP
# 143 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,832
	mv	a0,s3
	call	ct_set
	addi	a1,s0,896
	li	a0,7
	call	ct_set
	addi	a1,s0,960
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 148 "test.c" 1
	msettilemi 1
# 0 "" 2
# 150 "test.c" 1
	msettileni 1
# 0 "" 2
# 152 "test.c" 1
	msettileki 4
# 0 "" 2
# 154 "test.c" 1
	mumax.w.mm acc1, acc0, acc3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s4,7
	call	ct_dump
	sw	s4,0(s5)
 #APP
# 159 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1024
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 163 "test.c" 1
	msettilemi 0
# 0 "" 2
# 165 "test.c" 1
	msettileni 4
# 0 "" 2
# 167 "test.c" 1
	msettileki 4
# 0 "" 2
# 169 "test.c" 1
	mumax.w.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s5)
 #APP
# 174 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s4
	addi	a1,s0,1152
	call	ct_set
	mv	a0,s3
	addi	a1,s0,1216
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 178 "test.c" 1
	msettilemi 7
# 0 "" 2
# 180 "test.c" 1
	msettileni 9
# 0 "" 2
# 182 "test.c" 1
	msettileki 4
# 0 "" 2
# 184 "test.c" 1
	mumax.w.mm acc1, acc3, acc0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s5)
 #APP
# 189 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s1
	addi	a1,s0,1280
	call	ct_set
	addi	a1,s0,1344
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 193 "test.c" 1
	msettilemi 4
# 0 "" 2
# 195 "test.c" 1
	msettileni 4
# 0 "" 2
# 197 "test.c" 1
	msettileki 4
# 0 "" 2
# 199 "test.c" 1
	.word 0x57d3122b  # mumax.w.mm (s_size = d_size = 00)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,10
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
	.word	1541773809
	.word	332679540
	.word	-1606365420
	.word	-1329628097
	.word	739067075
	.word	207588996
	.word	126130801
	.word	-1886035918
	.word	-1069017427
	.word	-466895801
	.word	161324694
	.word	689533493
	.word	-1511268505
	.word	1953690149
	.word	-2045226240
	.word	1630448681
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-368615204
	.word	1781963112
	.word	-1604850464
	.word	1527750856
	.word	-1867012913
	.word	1554655520
	.word	1081958701
	.word	985017172
	.word	-1445181443
	.word	-1084737327
	.word	1017324777
	.word	-1962613103
	.word	-1402208385
	.word	-1981496687
	.word	-1665709281
	.word	443144493
	.type	d2, @object
	.size	d2, 64
d2:
	.word	643071179
	.word	560403162
	.word	776198541
	.word	-549755490
	.word	1170620731
	.word	-793884529
	.word	-1944035153
	.word	387256441
	.word	-1247834659
	.word	-1492518900
	.word	-336357305
	.word	-1639801737
	.word	-165897628
	.word	1635113669
	.word	937881793
	.word	-354065234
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
	.word	-1887217372
	.word	-1041343996
	.word	-246432687
	.word	1385481797
	.word	-915014856
	.word	947650836
	.word	-344516480
	.word	-144555479
	.word	1583560460
	.word	823548841
	.word	1782102605
	.word	-1392767678
	.word	-34389065
	.word	1329471319
	.word	1036018661
	.word	339630485
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-579481978
	.word	1577124942
	.word	-1404479207
	.word	1653605503
	.word	-1442485087
	.word	-1811402306
	.word	1715768222
	.word	1133505069
	.word	1582397783
	.word	-70041177
	.word	-812269452
	.word	2081109679
	.word	1148761071
	.word	1410655327
	.word	21039185
	.word	-1064919576
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-195790709
	.word	-1748903123
	.word	-448141232
	.word	-1082737785
	.word	1018690241
	.word	633286188
	.word	168572245
	.word	1610034623
	.word	-830782724
	.word	-292714926
	.word	-1720492892
	.word	-1270298865
	.word	2083660121
	.word	-1523142898
	.word	-1348189453
	.word	1106637922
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
	.word	157381926
	.word	-1239636358
	.word	1126889849
	.word	943717399
	.word	-1373343240
	.word	-417125617
	.word	393865660
	.word	1987974731
	.word	1815266089
	.word	988160365
	.word	1264965245
	.word	1540961395
	.word	-2004413380
	.word	-1805712359
	.word	-1217599784
	.word	-1994521626
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-1166133714
	.word	440131301
	.word	-228764773
	.word	-2069516748
	.word	-1295970202
	.word	955124504
	.word	63378168
	.word	696180716
	.word	-838142878
	.word	2068868175
	.word	-614749497
	.word	-1532381884
	.word	-20397476
	.word	1812911533
	.word	907180678
	.word	-647346519
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-349657951
	.word	-1859659903
	.word	-1285445605
	.word	1503138820
	.word	2520308
	.word	-1280010094
	.word	1520101269
	.word	1786516328
	.word	163763155
	.word	885409353
	.word	-1474401907
	.word	138113266
	.word	-193782673
	.word	663295729
	.word	1011916576
	.word	-605499930
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1082038257
	.word	-781795633
	.word	-756923051
	.word	309706228
	.word	-1252553810
	.word	1901544476
	.word	-680126379
	.word	1793091023
	.word	-994403398
	.word	-674985490
	.word	-564173238
	.word	781267649
	.word	1871955244
	.word	1075464170
	.word	-2090268065
	.word	-894548885
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1733302045
	.word	2117554368
	.word	147144032
	.word	-1816281622
	.word	-1027661769
	.word	15553950
	.word	1563544587
	.word	-620536171
	.word	2042054473
	.word	424830302
	.word	-1069834519
	.word	125798400
	.word	997515276
	.word	510330365
	.word	1472033623
	.word	777784956
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1252040136
	.word	2049068493
	.word	1894011518
	.word	-1645750225
	.word	779471722
	.word	196832276
	.word	1965017714
	.word	967153856
	.word	-1048019044
	.word	-801883121
	.word	1454466920
	.word	1331781715
	.word	-603882005
	.word	-1667929542
	.word	-199571893
	.word	1015725297
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-2029081257
	.word	1734976932
	.word	-534438964
	.word	1438762257
	.word	1855202190
	.word	1886213087
	.word	94718126
	.word	-289977838
	.word	-1711420640
	.word	-2073256005
	.word	632193492
	.word	572016416
	.word	194559114
	.word	-1599024770
	.word	1871229731
	.word	1935418287
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-1485143393
	.word	-706311019
	.word	-2058688267
	.word	-1864066872
	.word	-154350699
	.word	1458624629
	.word	1907485546
	.word	-1302597600
	.word	-385387828
	.word	-1167368616
	.word	-1063695046
	.word	-323553349
	.word	-303603407
	.word	261991540
	.word	-1955477872
	.word	941022342
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1623634734
	.word	510990603
	.word	738805250
	.word	-2054154434
	.word	-1086636668
	.word	-417727374
	.word	1913065814
	.word	-1169237773
	.word	706600017
	.word	856533081
	.word	729444188
	.word	-760168373
	.word	668284343
	.word	72211981
	.word	200682948
	.word	-1774527773
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-74578388
	.word	1728236745
	.word	272203005
	.word	2035910346
	.word	785558398
	.word	881490912
	.word	2025975291
	.word	1860690971
	.word	367748262
	.word	687544797
	.word	377149436
	.word	509996867
	.word	-1209784644
	.word	1981510531
	.word	2076179122
	.word	1233720532
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-601700304
	.word	-1421972102
	.word	1565110830
	.word	-411712985
	.word	-1616922875
	.word	-1865561446
	.word	-1655931082
	.word	188483208
	.word	1909581293
	.word	-2075645319
	.word	-364464623
	.word	-1048831034
	.word	-1115557607
	.word	1609274165
	.word	-1177128189
	.word	553778698
	.type	d21, @object
	.size	d21, 64
d21:
	.word	357552707
	.word	-653910360
	.word	-1885694776
	.word	-1944648715
	.word	815542958
	.word	-157821238
	.word	-592933677
	.word	-468305443
	.word	-543655541
	.word	-1137560564
	.word	-312606241
	.word	1390720305
	.word	-1271202000
	.word	-1993733217
	.word	2026851596
	.word	404469638
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
