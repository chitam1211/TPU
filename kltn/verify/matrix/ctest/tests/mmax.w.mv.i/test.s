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
	mmax.w.mv.i acc0, acc1, acc2, 0  # mmax.w.mv.i acc0, acc1, acc2[0]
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
	mmax.w.mv.i acc3, acc2, acc0, 2  # mmax.w.mv.i acc3, acc2, acc0[2]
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
	mmax.w.mv.i acc3, acc1, acc2, 3  # mmax.w.mv.i acc3, acc1, acc2[3]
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
	mmax.w.mv.i acc0, acc1, acc2, 1  # mmax.w.mv.i acc0, acc1, acc2[1]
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
	mmax.w.mv.i acc0, acc1, acc2, 3  # mmax.w.mv.i acc0, acc1, acc2[3]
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
	mmax.w.mv.i acc1, acc1, acc2, 0  # mmax.w.mv.i acc1, acc1, acc2[0]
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
	mmax.w.mv.i acc2, acc1, acc2, 1  # mmax.w.mv.i acc2, acc1, acc2[1]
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
	mmax.w.mv.i acc1, acc0, acc3, 2  # mmax.w.mv.i acc1, acc0, acc3[2]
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
	mmax.w.mv.i acc0, acc1, acc2, 0  # mmax.w.mv.i acc0, acc1, acc2[0]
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
	mmax.w.mv.i acc1, acc3, acc0, 0  # mmax.w.mv.i acc1, acc3, acc0[0]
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
	.word 0x4453122b  # mmax.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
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
	mmax.w.mv.i acc0, acc1, acc2, 4  # mmax.w.mv.i acc0, acc1, acc2[4]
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
	.word	2056174717
	.word	-513134259
	.word	-1309921957
	.word	131669858
	.word	-2012449906
	.word	770273591
	.word	183858619
	.word	-1772808038
	.word	258335003
	.word	-1014908058
	.word	1284364794
	.word	1799805206
	.word	-366541633
	.word	294296070
	.word	-1583108314
	.word	-152996158
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1394513003
	.word	1201955832
	.word	-1754540523
	.word	-877440178
	.word	1538462687
	.word	-909759754
	.word	-327585540
	.word	1123198333
	.word	136456852
	.word	-882265260
	.word	195693231
	.word	-558619001
	.word	-2118697752
	.word	-1815002872
	.word	-1012826996
	.word	191716110
	.type	d2, @object
	.size	d2, 64
d2:
	.word	870252769
	.word	2141375126
	.word	92580492
	.word	1561700123
	.word	-1786240590
	.word	-1984584867
	.word	279121678
	.word	-1387392455
	.word	1458812208
	.word	1463073972
	.word	-220979929
	.word	633517815
	.word	1492292670
	.word	-1135402000
	.word	1617173445
	.word	1660892993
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
	.word	-710184543
	.word	-1632888972
	.word	1530204431
	.word	-1648812451
	.word	-415824194
	.word	2052918070
	.word	1103121088
	.word	-1387790549
	.word	-1370416375
	.word	-537710003
	.word	848282612
	.word	-2084632997
	.word	-1714181963
	.word	1582655226
	.word	-973737149
	.word	960356475
	.type	d6, @object
	.size	d6, 64
d6:
	.word	2012773034
	.word	1181021955
	.word	-1919976920
	.word	-1611711956
	.word	-1721035620
	.word	948504196
	.word	695431273
	.word	-1650179579
	.word	-503192650
	.word	-1976241576
	.word	458418558
	.word	-538021035
	.word	1697866608
	.word	1826051383
	.word	1788212976
	.word	-500254094
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-776237638
	.word	-225706305
	.word	-584435862
	.word	-1730075340
	.word	1562684244
	.word	121987664
	.word	-329584578
	.word	148136720
	.word	1595310390
	.word	668331054
	.word	-1519096017
	.word	-719952760
	.word	1504350185
	.word	1671810033
	.word	309331154
	.word	-960500963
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
	.word	-466124902
	.word	18035688
	.word	1665737328
	.word	-444174564
	.word	-736231733
	.word	-1224625905
	.word	1407436159
	.word	386376420
	.word	377949368
	.word	-800673513
	.word	-1555541355
	.word	2016552590
	.word	-634889460
	.word	133200669
	.word	1188525753
	.word	-715350393
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-121660757
	.word	1949212447
	.word	-2093685666
	.word	-1132173928
	.word	-1414270694
	.word	1908422878
	.word	464505668
	.word	-1344061916
	.word	-1905053768
	.word	920037745
	.word	-813435954
	.word	1383231920
	.word	1234433057
	.word	1749200450
	.word	199800911
	.word	-1639057621
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1662711906
	.word	36529869
	.word	-447941153
	.word	2052177558
	.word	1763506977
	.word	596814863
	.word	600142450
	.word	1305007822
	.word	-131364310
	.word	-1484178839
	.word	1306330913
	.word	949069654
	.word	-1940995920
	.word	1943615829
	.word	724401801
	.word	623182380
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1766141647
	.word	-673328833
	.word	-445948715
	.word	1170388108
	.word	1374368741
	.word	-1272714069
	.word	842690879
	.word	-816068286
	.word	-1673347155
	.word	-465583795
	.word	1656028925
	.word	1855414553
	.word	-2129202455
	.word	564928340
	.word	-1547851907
	.word	262696475
	.type	d16, @object
	.size	d16, 64
d16:
	.word	277721781
	.word	1947556905
	.word	-2044368649
	.word	1313617195
	.word	-40530674
	.word	1670016760
	.word	-360054624
	.word	-744787822
	.word	-1635931333
	.word	2024408519
	.word	931750922
	.word	-1607372161
	.word	-164990794
	.word	-2091628818
	.word	-1725618959
	.word	-528358210
	.type	d17, @object
	.size	d17, 64
d17:
	.word	297877162
	.word	-79216352
	.word	-1886422780
	.word	-1559255468
	.word	-2016732729
	.word	605239752
	.word	1991206119
	.word	599636601
	.word	1137046048
	.word	657330152
	.word	1912496274
	.word	656899696
	.word	1654085774
	.word	-716456978
	.word	-308427777
	.word	-724754490
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1904713068
	.word	1035826627
	.word	2018903419
	.word	-254413338
	.word	-1453963645
	.word	-880577778
	.word	390656101
	.word	-4826434
	.word	1590551871
	.word	-1640233910
	.word	75279133
	.word	1642780284
	.word	-347471813
	.word	1840587592
	.word	-316596580
	.word	-2037245005
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1756144185
	.word	1904044756
	.word	1730591689
	.word	-107760395
	.word	-755633674
	.word	-2039821568
	.word	81416768
	.word	-1739544121
	.word	126615889
	.word	-587734479
	.word	2120987481
	.word	662908483
	.word	-2135972015
	.word	-414297571
	.word	-488989710
	.word	-581913300
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-61975587
	.word	-456540
	.word	316851177
	.word	1116618984
	.word	-1708008640
	.word	-1766715212
	.word	-1633087620
	.word	1003481254
	.word	1500808248
	.word	-1863953067
	.word	2104220564
	.word	996109196
	.word	-958460024
	.word	-784267780
	.word	-1566733338
	.word	1107658750
	.type	d21, @object
	.size	d21, 64
d21:
	.word	2029941196
	.word	773095695
	.word	-571905363
	.word	-1739814755
	.word	829255240
	.word	1405512890
	.word	-1814842986
	.word	-1585299475
	.word	875852848
	.word	435756222
	.word	1578218532
	.word	-1155233166
	.word	1830880761
	.word	-567742806
	.word	1560233251
	.word	-693965846
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-1210361308
	.word	-1088300992
	.word	-1889398858
	.word	-102828186
	.word	-1685080437
	.word	-1029767171
	.word	-147441147
	.word	2114657877
	.word	-1758030836
	.word	707741697
	.word	1940919069
	.word	-596261228
	.word	-1282591602
	.word	-1918328461
	.word	-1521236489
	.word	303781664
	.type	d23, @object
	.size	d23, 64
d23:
	.word	516105585
	.word	-1725052618
	.word	-1064668204
	.word	-888792068
	.word	-794705107
	.word	-58618096
	.word	1397365746
	.word	1002134285
	.word	-1422751491
	.word	2040079956
	.word	-858647827
	.word	2068357544
	.word	54147918
	.word	-1888800175
	.word	42317331
	.word	1413751770
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1198315239
	.word	1163892554
	.word	616787638
	.word	-1851311880
	.word	-427359368
	.word	-1092842505
	.word	-1865855096
	.word	787829629
	.word	-1553762656
	.word	-235400239
	.word	1148039455
	.word	-1093576631
	.word	-948678143
	.word	-1961828023
	.word	1842615715
	.word	93403098
	.type	d25, @object
	.size	d25, 64
d25:
	.word	1565759528
	.word	-1792891782
	.word	-679022517
	.word	-1078344476
	.word	1704549367
	.word	-723744175
	.word	889619474
	.word	904458112
	.word	2069425604
	.word	1373432264
	.word	-1584827985
	.word	-1876854651
	.word	-543237310
	.word	1520937188
	.word	-2073470082
	.word	305641994
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-1571227919
	.word	-474803386
	.word	-2137494373
	.word	-545852095
	.word	485278586
	.word	620410791
	.word	-1256946860
	.word	244626109
	.word	-811252941
	.word	417173253
	.word	434476897
	.word	914333723
	.word	-1093752450
	.word	-1827632423
	.word	-1198480176
	.word	-1798205217
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
