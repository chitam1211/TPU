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
	mumax.w.mv.i acc0, acc1, acc2, 0  # mumax.w.mv.i acc0, acc1, acc2[0]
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
	mumax.w.mv.i acc3, acc2, acc0, 2  # mumax.w.mv.i acc3, acc2, acc0[2]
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
	mumax.w.mv.i acc3, acc1, acc2, 3  # mumax.w.mv.i acc3, acc1, acc2[3]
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
	mumax.w.mv.i acc0, acc1, acc2, 1  # mumax.w.mv.i acc0, acc1, acc2[1]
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
	mumax.w.mv.i acc0, acc1, acc2, 3  # mumax.w.mv.i acc0, acc1, acc2[3]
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
	mumax.w.mv.i acc1, acc1, acc2, 0  # mumax.w.mv.i acc1, acc1, acc2[0]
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
	mumax.w.mv.i acc2, acc1, acc2, 1  # mumax.w.mv.i acc2, acc1, acc2[1]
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
	mumax.w.mv.i acc1, acc0, acc3, 2  # mumax.w.mv.i acc1, acc0, acc3[2]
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
	mumax.w.mv.i acc0, acc1, acc2, 0  # mumax.w.mv.i acc0, acc1, acc2[0]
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
	mumax.w.mv.i acc1, acc3, acc0, 0  # mumax.w.mv.i acc1, acc3, acc0[0]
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
	.word 0x5453122b  # mumax.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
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
	mumax.w.mv.i acc0, acc1, acc2, 4  # mumax.w.mv.i acc0, acc1, acc2[4]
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
	.word	-1904697458
	.word	-1181644876
	.word	-764231958
	.word	-418483604
	.word	118620675
	.word	-464225648
	.word	-714751823
	.word	-161545619
	.word	704463813
	.word	-95848651
	.word	-1381698620
	.word	1982657618
	.word	-938536406
	.word	-1775462790
	.word	400988815
	.word	1674162341
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1812259797
	.word	2022781644
	.word	-777306166
	.word	-641518881
	.word	-630082032
	.word	574725618
	.word	1272592555
	.word	-1488616215
	.word	-696552738
	.word	1822981639
	.word	-131198896
	.word	1627373788
	.word	-1643824208
	.word	-1384687788
	.word	-1633755603
	.word	-523310644
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-2028250259
	.word	629137413
	.word	1703205528
	.word	-1237970025
	.word	-68207246
	.word	-502862379
	.word	-1123328486
	.word	-1425904937
	.word	-758858758
	.word	-1193417008
	.word	1868409502
	.word	-901439735
	.word	1000811885
	.word	-893328429
	.word	-494300897
	.word	1431477305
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
	.word	552414431
	.word	1378050605
	.word	2092447993
	.word	825025895
	.word	31178497
	.word	-1049150831
	.word	-641930042
	.word	1170472623
	.word	-605609332
	.word	-1361685788
	.word	110546237
	.word	123993714
	.word	1113776340
	.word	-331460869
	.word	-2107383847
	.word	-1901207433
	.type	d6, @object
	.size	d6, 64
d6:
	.word	168803024
	.word	1093779197
	.word	1045195108
	.word	1254315681
	.word	228238435
	.word	-260933395
	.word	-1088575058
	.word	-456482329
	.word	1503924250
	.word	226612110
	.word	-1522156801
	.word	-1566972453
	.word	-413049858
	.word	1929463660
	.word	-2119947502
	.word	1113076570
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1966551484
	.word	2105759346
	.word	-1766600702
	.word	287405332
	.word	1655228105
	.word	1254937723
	.word	-1771407222
	.word	-1708559270
	.word	1430284429
	.word	-994478946
	.word	576828737
	.word	-70586034
	.word	1467928975
	.word	-654678299
	.word	1117656799
	.word	-796533926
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
	.word	1016440946
	.word	218992285
	.word	-754521089
	.word	345642044
	.word	-1951694932
	.word	-432198338
	.word	-1203004158
	.word	-340316783
	.word	153052825
	.word	-891312152
	.word	17323088
	.word	-1820861463
	.word	1422066203
	.word	1541227004
	.word	541745334
	.word	541582721
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-909935851
	.word	-1374326160
	.word	-218641396
	.word	-479792618
	.word	2108315117
	.word	467678621
	.word	1985931601
	.word	-1781696998
	.word	-1007670829
	.word	101451172
	.word	970767685
	.word	1418855420
	.word	-670574194
	.word	1121977265
	.word	1256810458
	.word	-559077947
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1998350959
	.word	-1855826467
	.word	-1089247956
	.word	758119717
	.word	-559026027
	.word	1154243307
	.word	1398937652
	.word	809360803
	.word	1572517222
	.word	1776954451
	.word	1885211754
	.word	-1838118647
	.word	2074866235
	.word	1504557078
	.word	-1942702479
	.word	-204948009
	.type	d15, @object
	.size	d15, 64
d15:
	.word	979148062
	.word	-540202220
	.word	950526886
	.word	877958213
	.word	-534260961
	.word	807535794
	.word	-1504813831
	.word	1351612808
	.word	1688361227
	.word	-1850788842
	.word	1309970096
	.word	1017485190
	.word	-1362080462
	.word	433469352
	.word	-2105949047
	.word	-1785721021
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-483933761
	.word	-1261003157
	.word	-1160389142
	.word	1721289333
	.word	-44946802
	.word	1390987925
	.word	-1631454019
	.word	-62405562
	.word	1036235884
	.word	-900310809
	.word	-1899451261
	.word	-2029416421
	.word	594082701
	.word	-1140925284
	.word	-2015891508
	.word	1149154717
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-2007922739
	.word	1846584388
	.word	1135848339
	.word	1219352457
	.word	-1761219182
	.word	1119012620
	.word	1385223429
	.word	1691808622
	.word	-1096116390
	.word	778561972
	.word	1412455653
	.word	-1671751865
	.word	1621739125
	.word	-2410440
	.word	-425424575
	.word	-49931860
	.type	d18, @object
	.size	d18, 64
d18:
	.word	13880121
	.word	-783454249
	.word	-35909430
	.word	1445432786
	.word	500380957
	.word	477095125
	.word	-1947260309
	.word	-1540460206
	.word	-1074485829
	.word	424578962
	.word	-2059899732
	.word	1024286433
	.word	326061651
	.word	-225076480
	.word	-723054381
	.word	1232093776
	.type	d19, @object
	.size	d19, 64
d19:
	.word	2136430289
	.word	2008184851
	.word	1768604569
	.word	-1272937573
	.word	1021933591
	.word	2052986290
	.word	97639686
	.word	-1943912771
	.word	955136313
	.word	-133137121
	.word	340321585
	.word	-253927455
	.word	-1352467530
	.word	759897725
	.word	1831579600
	.word	16843038
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-770255531
	.word	-768976190
	.word	-1383581325
	.word	-1815087962
	.word	-451548687
	.word	-227396958
	.word	838360661
	.word	407925173
	.word	-1821493802
	.word	957193540
	.word	244464983
	.word	1269249859
	.word	1076394034
	.word	-271847131
	.word	-335736318
	.word	1071249329
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1182607245
	.word	673149730
	.word	795038747
	.word	1153135565
	.word	1250831442
	.word	1824375143
	.word	1467256338
	.word	876459693
	.word	2037946533
	.word	-975043246
	.word	428252695
	.word	1623522891
	.word	-981323009
	.word	-1167005083
	.word	-1298985401
	.word	-1380254798
	.type	d22, @object
	.size	d22, 64
d22:
	.word	1162603248
	.word	1854158987
	.word	-945255567
	.word	1427225724
	.word	60725708
	.word	-879646945
	.word	2141416154
	.word	424100036
	.word	-748764208
	.word	984942197
	.word	785720428
	.word	603932931
	.word	760481652
	.word	1058722824
	.word	-228132178
	.word	2038519706
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-40614697
	.word	-169879172
	.word	-2085944846
	.word	-800107677
	.word	-1689304993
	.word	-1561290329
	.word	-1194944136
	.word	1568029075
	.word	1742617072
	.word	98639614
	.word	-262831250
	.word	-536612289
	.word	1076219406
	.word	-1115136693
	.word	-1885048503
	.word	1717589496
	.type	d24, @object
	.size	d24, 64
d24:
	.word	1252453092
	.word	1395684524
	.word	522883505
	.word	2035006700
	.word	-1729516641
	.word	793554417
	.word	118228147
	.word	-1158730330
	.word	-1492199521
	.word	1856591930
	.word	643786685
	.word	1987051494
	.word	-1059859267
	.word	-507753322
	.word	2062698312
	.word	-522981898
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1569855956
	.word	1929271716
	.word	1033406837
	.word	29821047
	.word	17247805
	.word	-2075652004
	.word	-389469228
	.word	-1178310233
	.word	637149260
	.word	-997053706
	.word	-592672896
	.word	1398547447
	.word	-2141909083
	.word	845678096
	.word	-1256749222
	.word	-680159268
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-911710723
	.word	-1678546452
	.word	-161749131
	.word	254202997
	.word	1892725414
	.word	2070879871
	.word	460726096
	.word	-1648293007
	.word	1607551562
	.word	261200941
	.word	1720859416
	.word	2075455044
	.word	-394732199
	.word	1342180011
	.word	1589277866
	.word	-78411998
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
