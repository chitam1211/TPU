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
	mmaccsu.w.b acc0, tr1, tr0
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
	mmaccsu.w.b acc1, tr3, tr2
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
	mmaccsu.w.b acc2, tr2, tr0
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
	mmaccsu.w.b acc0, tr1, tr0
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
	mmaccsu.w.b acc3, tr1, tr0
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
	mmaccsu.w.b acc1, tr1, tr0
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
	mmaccsu.w.b acc0, tr3, tr2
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
	mmaccsu.w.b acc2, tr1, tr1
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
	mmaccsu.w.b acc1, tr1, tr0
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
	mmaccsu.w.b acc3, tr0, tr3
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
	.word 0x1b100a2b  # mmaccsu.w.b acc0, tr1, tr0 (int4)  [phai bi tu choi]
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
	.word	-113624945
	.word	-1809022998
	.word	263345774
	.word	-92543662
	.word	605480357
	.word	1202042868
	.word	1823825491
	.word	1639809009
	.word	-250836708
	.word	-1247979971
	.word	-162248987
	.word	-1223780651
	.word	-287298990
	.word	927082734
	.word	1339082543
	.word	1186215154
	.type	d1, @object
	.size	d1, 64
d1:
	.word	246177342
	.word	-282199694
	.word	-245266396
	.word	-310757553
	.word	399119667
	.word	1843677652
	.word	970842298
	.word	-248796452
	.word	-736824869
	.word	787160530
	.word	-602113453
	.word	-349221564
	.word	-358854289
	.word	412263920
	.word	-159123838
	.word	965856151
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1827946696
	.word	-2135213147
	.word	-405207670
	.word	953714806
	.word	-1742672311
	.word	-1782015221
	.word	-273412004
	.word	393705432
	.word	214884483
	.word	-1018357191
	.word	448879944
	.word	96542775
	.word	-840449775
	.word	1669278150
	.word	2010763222
	.word	-1050556323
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
	.word	66978204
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
	.word	84148994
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
	.word	-749190671
	.word	1932785368
	.word	1322411919
	.word	-1405107664
	.word	-348413783
	.word	517024183
	.word	1080077523
	.word	1742442151
	.word	1699495901
	.word	490495117
	.word	2113727536
	.word	-2018016867
	.word	215044324
	.word	1478828350
	.word	-384719448
	.word	-372904486
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1937113283
	.word	1575432091
	.word	1110864788
	.word	-1909857281
	.word	-647155912
	.word	-1450133518
	.word	1483936551
	.word	945660886
	.word	1729570132
	.word	-1345976978
	.word	1656227502
	.word	-268181045
	.word	1189500932
	.word	-539507463
	.word	1786900803
	.word	910691837
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1258936189
	.word	-648661325
	.word	986963704
	.word	-840616106
	.word	855180559
	.word	1930591979
	.word	-1765050643
	.word	138519818
	.word	-1474966676
	.word	1789525506
	.word	1262832167
	.word	-796025523
	.word	-919384425
	.word	-1130989783
	.word	1892670528
	.word	1295878158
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
	.word	1242056223
	.word	-853764832
	.word	1323457246
	.word	-105467196
	.word	268197515
	.word	722681761
	.word	-185867773
	.word	1971600755
	.word	-679483947
	.word	1604124554
	.word	1127315254
	.word	-1050729324
	.word	-66219277
	.word	-689273146
	.word	-1156451199
	.word	-1060132633
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1007356700
	.word	1781659243
	.word	-1819897329
	.word	-1693736287
	.word	1146835188
	.word	1545318187
	.word	-1853149345
	.word	-698682954
	.word	767389263
	.word	1002374805
	.word	-370941850
	.word	1921322994
	.word	-745066423
	.word	-506434556
	.word	788135650
	.word	1255614935
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1088747749
	.word	261726862
	.word	1559671846
	.word	-1237486426
	.word	-1461630184
	.word	-2004862484
	.word	1155103722
	.word	-1447054318
	.word	519095615
	.word	1307338648
	.word	846431357
	.word	661785437
	.word	769030432
	.word	-859102242
	.word	1825730347
	.word	1576207266
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-694739472
	.word	-1916917617
	.word	1702711470
	.word	-148433964
	.word	106296124
	.word	1061573734
	.word	-1746783934
	.word	-581163920
	.word	-959442884
	.word	-1954391927
	.word	-329171341
	.word	-25440676
	.word	-1633680293
	.word	1353259624
	.word	-1800385037
	.word	-358907371
	.type	d21, @object
	.size	d21, 64
d21:
	.word	918908092
	.word	-1717282752
	.word	1703475817
	.word	-967079123
	.word	146979328
	.word	489742480
	.word	-2042458098
	.word	-1377873436
	.word	-1692802147
	.word	1475779658
	.word	1295996839
	.word	-782875350
	.word	-1765964842
	.word	599493278
	.word	-1226542523
	.word	-1250514703
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-945500570
	.word	1131135673
	.word	1779929971
	.word	-1197761413
	.word	-1445506022
	.word	1927216716
	.word	-1216910963
	.word	881459695
	.word	-204172393
	.word	-32031208
	.word	148742259
	.word	-1546816738
	.word	1675262909
	.word	1900091930
	.word	-1382267384
	.word	1776066412
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-1145763393
	.word	-593924498
	.word	-366850476
	.word	-637109748
	.word	-1241079655
	.word	-962660448
	.word	1107391376
	.word	891725841
	.word	-347379449
	.word	-242006932
	.word	638473253
	.word	482124054
	.word	-1398219030
	.word	-674639586
	.word	-349671007
	.word	-761392314
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1370374174
	.word	2017189505
	.word	578671953
	.word	1538013232
	.word	2133733187
	.word	1446894165
	.word	-525183531
	.word	-445401340
	.word	798916751
	.word	-21243959
	.word	-1086990532
	.word	1822292211
	.word	-127146546
	.word	-1404638047
	.word	728977347
	.word	-502222934
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1855949897
	.word	1229809665
	.word	2071632024
	.word	2032478637
	.word	-46376104
	.word	1859368102
	.word	723720867
	.word	-104509977
	.word	20266665
	.word	203796576
	.word	-171634402
	.word	148443929
	.word	2144255342
	.word	583504408
	.word	-1822448092
	.word	-909058837
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-1781255364
	.word	-1368778947
	.word	-1381239917
	.word	-1108660415
	.word	-1216465438
	.word	-14835279
	.word	-1866503765
	.word	1487482422
	.word	488047955
	.word	-656546259
	.word	35972629
	.word	421123574
	.word	-756073738
	.word	67141925
	.word	1431206348
	.word	98120968
	.type	d27, @object
	.size	d27, 64
d27:
	.word	-414335800
	.word	1093831752
	.word	1870561450
	.word	-1055427429
	.word	-1858566921
	.word	-860877284
	.word	686457953
	.word	-641393412
	.word	-2028588873
	.word	-1676814658
	.word	1434368578
	.word	-695526574
	.word	-398267316
	.word	-401420222
	.word	-451649938
	.word	-2018513
	.type	d28, @object
	.size	d28, 64
d28:
	.word	1957616858
	.word	-1790273928
	.word	-1693101789
	.word	95954467
	.word	-1421562294
	.word	55342750
	.word	638939161
	.word	2085516644
	.word	-1962931977
	.word	-868944597
	.word	339460597
	.word	1025688032
	.word	60080972
	.word	-561208172
	.word	-385789843
	.word	-1286889762
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5636
ct_out:
	.zero	5636
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
