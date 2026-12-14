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
	msll.w.mv.i acc0, acc1, acc2, 0  # msll.w.mv.i acc0, acc1, acc2[0]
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
	msll.w.mv.i acc3, acc2, acc0, 2  # msll.w.mv.i acc3, acc2, acc0[2]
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
	msll.w.mv.i acc3, acc1, acc2, 3  # msll.w.mv.i acc3, acc1, acc2[3]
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
	msll.w.mv.i acc0, acc1, acc2, 1  # msll.w.mv.i acc0, acc1, acc2[1]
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
	msll.w.mv.i acc0, acc1, acc2, 3  # msll.w.mv.i acc0, acc1, acc2[3]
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
	msll.w.mv.i acc1, acc1, acc2, 0  # msll.w.mv.i acc1, acc1, acc2[0]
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
	msll.w.mv.i acc2, acc1, acc2, 1  # msll.w.mv.i acc2, acc1, acc2[1]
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
	msll.w.mv.i acc1, acc0, acc3, 2  # msll.w.mv.i acc1, acc0, acc3[2]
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
	msll.w.mv.i acc0, acc1, acc2, 0  # msll.w.mv.i acc0, acc1, acc2[0]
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
	msll.w.mv.i acc1, acc3, acc0, 0  # msll.w.mv.i acc1, acc3, acc0[0]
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
	.word 0x9453122b  # msll.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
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
	msll.w.mv.i acc0, acc1, acc2, 4  # msll.w.mv.i acc0, acc1, acc2[4]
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
	.word	-1723514859
	.word	372653683
	.word	464097435
	.word	-235694973
	.word	180406257
	.word	-2079704897
	.word	-1753458936
	.word	897178094
	.word	-1202294223
	.word	-709509486
	.word	214975231
	.word	-1949378463
	.word	1923968538
	.word	-23994610
	.word	-503295364
	.word	520512767
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1428864273
	.word	-1247274227
	.word	1012804097
	.word	-418820889
	.word	1942765056
	.word	-1955918752
	.word	-965353951
	.word	1581758900
	.word	1948774432
	.word	568437007
	.word	30435348
	.word	-1453076844
	.word	-1339059431
	.word	1951832411
	.word	1402456185
	.word	363898916
	.type	d2, @object
	.size	d2, 64
d2:
	.word	122922900
	.word	-2064944679
	.word	-87918170
	.word	-178362083
	.word	-1806217798
	.word	-1776664468
	.word	-1256606457
	.word	1043930305
	.word	397366824
	.word	-173406323
	.word	-100827970
	.word	54372918
	.word	-1023092227
	.word	1172010335
	.word	-969700518
	.word	-1792902480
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
	.word	1882642802
	.word	823099767
	.word	395186730
	.word	415835915
	.word	-1144988290
	.word	-1807205652
	.word	740298904
	.word	-890816913
	.word	-1102467783
	.word	1107582010
	.word	813000497
	.word	1786637787
	.word	-515463134
	.word	-1579579277
	.word	-708975573
	.word	-111003042
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1084857412
	.word	1148834243
	.word	-735828236
	.word	-1357419163
	.word	-1491264906
	.word	-2089288686
	.word	-1421720117
	.word	-1826099647
	.word	-1845774488
	.word	1812475757
	.word	-1924143528
	.word	826637445
	.word	-10418359
	.word	-9639688
	.word	461815429
	.word	-1359914912
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1624286662
	.word	300753848
	.word	-201323774
	.word	-1233422852
	.word	-309499682
	.word	87603931
	.word	947752059
	.word	-1260282128
	.word	1958918191
	.word	-430092225
	.word	75959605
	.word	-1502329697
	.word	953557268
	.word	-1244830052
	.word	1045814929
	.word	-1526578492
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
	.word	298747294
	.word	-1697554359
	.word	1824789722
	.word	-1805047511
	.word	2134521105
	.word	-1998503596
	.word	-1975106803
	.word	-632566219
	.word	-1183491131
	.word	-1284911858
	.word	-637699016
	.word	-1827779752
	.word	-1792428433
	.word	735420691
	.word	1295986263
	.word	1640505226
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-2129515996
	.word	397021956
	.word	-971745507
	.word	2000930493
	.word	-3277168
	.word	-765282660
	.word	-1921012506
	.word	-2101695460
	.word	-716832456
	.word	1534568566
	.word	-1586625193
	.word	1577542861
	.word	-477698848
	.word	-1091047475
	.word	1719070887
	.word	-1763442165
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1115338809
	.word	924216858
	.word	-363823733
	.word	-325604609
	.word	-1936613877
	.word	-439234884
	.word	-594946795
	.word	713876188
	.word	-1542748453
	.word	-340862050
	.word	1114428929
	.word	-1819543926
	.word	-1587934784
	.word	-247746594
	.word	-1363469583
	.word	-727576102
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1012104454
	.word	-1446257267
	.word	1252162532
	.word	785878324
	.word	-639797143
	.word	-2135172065
	.word	-1409364885
	.word	1503059810
	.word	-1007821192
	.word	-1068561789
	.word	-1124597577
	.word	398474925
	.word	-2012457563
	.word	-859716665
	.word	-1253491571
	.word	-552467657
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-1949530736
	.word	-938739992
	.word	1393558206
	.word	557509453
	.word	393976779
	.word	430711732
	.word	-987038566
	.word	-654927286
	.word	-578678120
	.word	-1673868651
	.word	1753534207
	.word	1907619322
	.word	1443012984
	.word	1806972134
	.word	468307917
	.word	-370966180
	.type	d17, @object
	.size	d17, 64
d17:
	.word	973887357
	.word	281038443
	.word	-1204107645
	.word	1697879980
	.word	-1947536374
	.word	-580620476
	.word	987864127
	.word	925637402
	.word	193124309
	.word	-201515737
	.word	-817514960
	.word	-677633483
	.word	221701316
	.word	223426447
	.word	1875655689
	.word	1553521776
	.type	d18, @object
	.size	d18, 64
d18:
	.word	232919254
	.word	1079055614
	.word	1846525399
	.word	-357407318
	.word	750063240
	.word	-858893692
	.word	-815677272
	.word	491037413
	.word	-545611612
	.word	-527368668
	.word	672684773
	.word	-1190133159
	.word	1949637463
	.word	-1126261870
	.word	-305502109
	.word	-1168260298
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-180618492
	.word	-363458983
	.word	-1243180228
	.word	-1701021688
	.word	-2140123123
	.word	1824557548
	.word	-931160220
	.word	143532550
	.word	1352044890
	.word	-1459438728
	.word	1470444780
	.word	359843078
	.word	-1432026850
	.word	236365863
	.word	-1798497465
	.word	-323148594
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-1631034957
	.word	-104326163
	.word	-14804988
	.word	-1347588507
	.word	-193074317
	.word	738686725
	.word	-2033373457
	.word	199466634
	.word	56950560
	.word	-11035791
	.word	-1045029760
	.word	-790774219
	.word	-678397147
	.word	-1121265432
	.word	-1144141678
	.word	-1612548826
	.type	d21, @object
	.size	d21, 64
d21:
	.word	2135770921
	.word	-648426751
	.word	-1085422967
	.word	-2008081365
	.word	2129605829
	.word	1438754680
	.word	-1857685585
	.word	-49859081
	.word	-397206984
	.word	-2120553236
	.word	1964222399
	.word	-1906956736
	.word	-870086151
	.word	-149345645
	.word	858214671
	.word	487610510
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-1672439651
	.word	-724574374
	.word	-151080450
	.word	1030761396
	.word	-1405048564
	.word	748926341
	.word	730010791
	.word	496599118
	.word	1861045902
	.word	2003109803
	.word	-214247098
	.word	376324036
	.word	1860892457
	.word	-781309580
	.word	-605036209
	.word	-1504564564
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-64349346
	.word	-1218959280
	.word	1470862683
	.word	-1213640439
	.word	-1585651583
	.word	-1696876072
	.word	1703204114
	.word	-22014272
	.word	1788670424
	.word	-1843067243
	.word	-468104850
	.word	-394759582
	.word	2024488560
	.word	1132873661
	.word	-437053781
	.word	-1785163602
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-553129564
	.word	-1320485359
	.word	-1137499562
	.word	-1792986422
	.word	489181478
	.word	2133499191
	.word	-1757588112
	.word	-757607754
	.word	906013114
	.word	-1940340667
	.word	-893718308
	.word	-953673226
	.word	146103920
	.word	-1543682754
	.word	250468095
	.word	-1767439932
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1353525160
	.word	1455337962
	.word	826283079
	.word	-2088869236
	.word	-2086805073
	.word	1986768637
	.word	-138370748
	.word	-1570077154
	.word	1900362314
	.word	-1294727940
	.word	473700281
	.word	394020982
	.word	620312795
	.word	599174142
	.word	392858002
	.word	71973066
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-718050383
	.word	47611147
	.word	893381524
	.word	-1460473879
	.word	-1060763111
	.word	-1562406755
	.word	767372297
	.word	-322463561
	.word	-363079915
	.word	-1583423363
	.word	898252101
	.word	-558076774
	.word	319207243
	.word	-504764795
	.word	-2077428557
	.word	-1128498713
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
