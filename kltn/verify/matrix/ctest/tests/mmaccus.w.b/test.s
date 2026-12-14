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
	addi	sp,sp,-48
	sw	ra,44(sp)
	sw	s0,40(sp)
	sw	s1,36(sp)
	sw	s2,32(sp)
	sw	s3,28(sp)
	sw	s4,24(sp)
	sw	s5,20(sp)
	sw	s6,16(sp)
	sw	s7,12(sp)
 #APP
# 59 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,1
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
	msettileki 16
# 0 "" 2
# 70 "test.c" 1
	mmaccus.w.b acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	lui	s7,%hi(ct_out)
	addi	a0,a0,%lo(ct_out+4)
	addi	s7,s7,%lo(ct_out)
	li	s1,1
	call	ct_dump
	sw	s1,0(s7)
 #APP
# 75 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,2
	addi	a1,s0,192
	call	ct_set
	addi	a1,s0,256
	li	a0,3
	call	ct_set
	addi	a1,s0,320
	li	a0,5
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 80 "test.c" 1
	msettilemi 4
# 0 "" 2
# 82 "test.c" 1
	msettileni 4
# 0 "" 2
# 84 "test.c" 1
	msettileki 4
# 0 "" 2
# 86 "test.c" 1
	mmaccus.w.b acc1, tr3, tr2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	li	s4,2
	call	ct_dump
	sw	s4,0(s7)
 #APP
# 91 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	mv	a0,s4
	call	ct_set
	addi	a1,s0,512
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 96 "test.c" 1
	msettilemi 2
# 0 "" 2
# 98 "test.c" 1
	msettileni 3
# 0 "" 2
# 100 "test.c" 1
	msettileki 7
# 0 "" 2
# 102 "test.c" 1
	mmaccus.w.b acc2, tr2, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s2,3
	call	ct_dump
	sw	s2,0(s7)
 #APP
# 107 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,576
	call	ct_set
	addi	a1,s0,640
	mv	a0,s1
	call	ct_set
	addi	a1,s0,704
	li	a0,4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 112 "test.c" 1
	msettilemi 4
# 0 "" 2
# 114 "test.c" 1
	msettileni 4
# 0 "" 2
# 116 "test.c" 1
	msettileki 16
# 0 "" 2
# 118 "test.c" 1
	mmaccus.w.b acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s6,4
	call	ct_dump
	sw	s6,0(s7)
 #APP
# 123 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,768
	call	ct_set
	addi	a1,s0,832
	mv	a0,s1
	call	ct_set
	addi	a1,s0,896
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 128 "test.c" 1
	msettilemi 4
# 0 "" 2
# 130 "test.c" 1
	msettileni 4
# 0 "" 2
# 132 "test.c" 1
	msettileki 16
# 0 "" 2
# 134 "test.c" 1
	mmaccus.w.b acc3, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s3,5
	call	ct_dump
	sw	s3,0(s7)
 #APP
# 139 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,960
	call	ct_set
	addi	a1,s0,1024
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s3
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 144 "test.c" 1
	msettilemi 4
# 0 "" 2
# 146 "test.c" 1
	msettileni 4
# 0 "" 2
# 148 "test.c" 1
	msettileki 1
# 0 "" 2
# 150 "test.c" 1
	mmaccus.w.b acc1, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s5,6
	call	ct_dump
	sw	s5,0(s7)
 #APP
# 155 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s4
	addi	a1,s0,1152
	call	ct_set
	addi	a1,s0,1216
	mv	a0,s2
	call	ct_set
	mv	a0,s6
	addi	a1,s0,1280
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 160 "test.c" 1
	msettilemi 4
# 0 "" 2
# 162 "test.c" 1
	msettileni 4
# 0 "" 2
# 164 "test.c" 1
	msettileki 5
# 0 "" 2
# 166 "test.c" 1
	mmaccus.w.b acc0, tr3, tr2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s4,7
	call	ct_dump
	sw	s4,0(s7)
 #APP
# 171 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1344
	mv	a0,s1
	call	ct_set
	mv	a0,s5
	addi	a1,s0,1408
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 175 "test.c" 1
	msettilemi 4
# 0 "" 2
# 177 "test.c" 1
	msettileni 4
# 0 "" 2
# 179 "test.c" 1
	msettileki 16
# 0 "" 2
# 181 "test.c" 1
	mmaccus.w.b acc2, tr1, tr1
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s7)
 #APP
# 186 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1472
	call	ct_set
	mv	a0,s1
	addi	a1,s0,1536
	call	ct_set
	mv	a0,s3
	addi	a1,s0,1600
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 191 "test.c" 1
	msettilemi 4
# 0 "" 2
# 193 "test.c" 1
	msettileni 4
# 0 "" 2
# 195 "test.c" 1
	msettileki 0
# 0 "" 2
# 197 "test.c" 1
	mmaccus.w.b acc1, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s7)
 #APP
# 202 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,1664
	call	ct_set
	addi	a1,s0,1728
	li	a0,0
	call	ct_set
	addi	a1,s0,1792
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 207 "test.c" 1
	msettilemi 9
# 0 "" 2
# 209 "test.c" 1
	msettileni 6
# 0 "" 2
# 211 "test.c" 1
	msettileki 20
# 0 "" 2
# 213 "test.c" 1
	mmaccus.w.b acc3, tr0, tr3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s7)
 #APP
# 218 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 220 "test.c" 1
	msettilemi 4
# 0 "" 2
# 222 "test.c" 1
	msettileni 4
# 0 "" 2
# 224 "test.c" 1
	msettileki 16
# 0 "" 2
# 226 "test.c" 1
	.word 0x1a900a2b  # mmaccus.w.b acc0, tr1, tr0 (int4)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	lw	ra,44(sp)
	lw	s0,40(sp)
	li	a5,11
	sw	a5,0(s7)
	lw	s1,36(sp)
	lw	s2,32(sp)
	lw	s3,28(sp)
	lw	s4,24(sp)
	lw	s5,20(sp)
	lw	s6,16(sp)
	lw	s7,12(sp)
	li	a0,0
	addi	sp,sp,48
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-1894024813
	.word	2128463700
	.word	-1305301167
	.word	-494692580
	.word	288097301
	.word	658542912
	.word	832960795
	.word	45006237
	.word	-100136615
	.word	709718120
	.word	558430690
	.word	-1795669853
	.word	1130363774
	.word	2147128211
	.word	883340101
	.word	-1850456979
	.type	d1, @object
	.size	d1, 64
d1:
	.word	2132962200
	.word	2140341302
	.word	1571995164
	.word	-289568563
	.word	-1417706502
	.word	50946085
	.word	104135518
	.word	57057505
	.word	170350781
	.word	1604711840
	.word	140271060
	.word	-1205777322
	.word	1632329697
	.word	64176963
	.word	1169585700
	.word	1457659855
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-279018958
	.word	-965388223
	.word	462546885
	.word	-1567765776
	.word	-655382725
	.word	1539186682
	.word	376328220
	.word	842133646
	.word	-812649527
	.word	1392065957
	.word	1672623626
	.word	934757070
	.word	1235917475
	.word	-433512106
	.word	-225768855
	.word	-1785217165
	.type	d3, @object
	.size	d3, 64
d3:
	.word	67305985
	.word	2139062143
	.word	2139062143
	.word	2139062143
	.word	134678021
	.word	2139062143
	.word	2139062143
	.word	2139062143
	.word	673059850
	.word	2139062143
	.word	2139062143
	.word	2139062143
	.word	50463076
	.word	2139062143
	.word	2139062143
	.word	2139062143
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1
	.word	-2122219135
	.word	-2122219135
	.word	-2122219135
	.word	256
	.word	-2122219135
	.word	-2122219135
	.word	-2122219135
	.word	16843009
	.word	-2122219135
	.word	-2122219135
	.word	-2122219135
	.word	-83559166
	.word	-2122219135
	.word	-2122219135
	.word	-2122219135
	.type	d5, @object
	.size	d5, 64
d5:
	.zero	64
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1842593728
	.word	2062055649
	.word	1858780386
	.word	562509843
	.word	2119061333
	.word	-1450775810
	.word	-138129232
	.word	1566290141
	.word	-1425946404
	.word	401357078
	.word	938769594
	.word	1064368892
	.word	526832310
	.word	-690180199
	.word	2090487477
	.word	-1242096667
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-704283555
	.word	-795167725
	.word	1421283803
	.word	508696998
	.word	-50786674
	.word	1670961368
	.word	-354848493
	.word	1204158788
	.word	1834131917
	.word	938938445
	.word	1611965643
	.word	1633702379
	.word	-66220481
	.word	-2107979185
	.word	-944973645
	.word	611513340
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-994815161
	.word	25292313
	.word	1686191541
	.word	-1878991628
	.word	-967893723
	.word	832031538
	.word	-653069637
	.word	-1228131773
	.word	-169800367
	.word	1902384244
	.word	981395525
	.word	-1046131876
	.word	395957008
	.word	306524011
	.word	-2247700
	.word	626954956
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.type	d11, @object
	.size	d11, 64
d11:
	.zero	64
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.type	d14, @object
	.size	d14, 64
d14:
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.type	d16, @object
	.size	d16, 64
d16:
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-2031565562
	.word	-281041369
	.word	349294919
	.word	874391956
	.word	1204062710
	.word	-1341029954
	.word	161726641
	.word	-1969801408
	.word	1457983819
	.word	-2109020015
	.word	1881918937
	.word	1513545965
	.word	-139543519
	.word	-673427630
	.word	-1792748006
	.word	766071345
	.type	d18, @object
	.size	d18, 64
d18:
	.word	70296834
	.word	2084678196
	.word	-1042531941
	.word	-1476114045
	.word	-1757643013
	.word	1008494503
	.word	-46251929
	.word	733925905
	.word	-36914791
	.word	1859074342
	.word	-492546408
	.word	-1053410277
	.word	1553466235
	.word	1321553374
	.word	-1645792456
	.word	1276596565
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1601580012
	.word	1854292090
	.word	-1936273864
	.word	1694096947
	.word	-1767092175
	.word	-2040162727
	.word	-2099503168
	.word	1616157465
	.word	1622157595
	.word	706158980
	.word	610034534
	.word	-293459571
	.word	30581870
	.word	1948528106
	.word	-2094161688
	.word	-1207689254
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-190351396
	.word	-198522081
	.word	586705575
	.word	-1346743954
	.word	-133626916
	.word	-324110821
	.word	1209777954
	.word	-11378060
	.word	-288754816
	.word	-558470116
	.word	1017279118
	.word	-1747903205
	.word	-1339948411
	.word	1770471531
	.word	679499653
	.word	-1599898972
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-301955248
	.word	-1014987767
	.word	550908915
	.word	-630643603
	.word	-11624095
	.word	1946040283
	.word	1089171319
	.word	500879503
	.word	936841946
	.word	1367183331
	.word	1087968296
	.word	-2092977998
	.word	2096027370
	.word	560698696
	.word	-928938493
	.word	-1014931618
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-678609354
	.word	-1009910888
	.word	-631173499
	.word	-467238761
	.word	2118566718
	.word	457338436
	.word	-1123319788
	.word	1329976004
	.word	2117140163
	.word	1525857562
	.word	-1354461292
	.word	-2009090130
	.word	1783355911
	.word	-979745483
	.word	-1293007845
	.word	2055864917
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1726836262
	.word	-220304341
	.word	430928865
	.word	2020462514
	.word	-1645704752
	.word	1604147599
	.word	269450133
	.word	339827582
	.word	1528956516
	.word	-392854023
	.word	850535004
	.word	-88856775
	.word	-154833934
	.word	-1115674161
	.word	-698437042
	.word	-756203243
	.type	d24, @object
	.size	d24, 64
d24:
	.word	658260466
	.word	-1291565710
	.word	2035593127
	.word	231745071
	.word	-2053161199
	.word	1879978356
	.word	911846100
	.word	-2015002088
	.word	-1835708870
	.word	-908376802
	.word	1024886118
	.word	-366841890
	.word	1229676579
	.word	-1515810405
	.word	-1902798781
	.word	-212127630
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1546371758
	.word	4640146
	.word	-1853684948
	.word	-32688943
	.word	-1720716330
	.word	-337969175
	.word	-1489222968
	.word	-1035663409
	.word	1341331017
	.word	1474319743
	.word	515679987
	.word	-1927768120
	.word	-463506101
	.word	-1638692969
	.word	-135659543
	.word	2144244681
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-707536559
	.word	1261319697
	.word	-1399075286
	.word	101648647
	.word	-1229820267
	.word	-1113580668
	.word	-1794983102
	.word	-128246198
	.word	-1197552376
	.word	-580298762
	.word	-1611428569
	.word	992342041
	.word	1966515383
	.word	-1021383453
	.word	-49863748
	.word	-1196841480
	.type	d27, @object
	.size	d27, 64
d27:
	.word	1386366936
	.word	1772738081
	.word	1737057584
	.word	-160546409
	.word	-1648059257
	.word	-1140340296
	.word	857745786
	.word	-1167384932
	.word	-991722769
	.word	1743299333
	.word	-286447664
	.word	1825146927
	.word	18232116
	.word	906061354
	.word	-713187638
	.word	-1966459557
	.type	d28, @object
	.size	d28, 64
d28:
	.word	492862209
	.word	146326926
	.word	1622837314
	.word	-64438539
	.word	861110360
	.word	715558790
	.word	559083186
	.word	-358135686
	.word	-2074573391
	.word	-2015138895
	.word	-1624159113
	.word	1833206217
	.word	1528987558
	.word	459359019
	.word	1063676218
	.word	-761866297
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5636
ct_out:
	.zero	5636
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
