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
	sw	s8,8(sp)
 #APP
# 93 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	addi	s0,s0,%lo(.LANCHOR0)
	call	ct_set
	addi	a1,s0,64
	li	a0,1
	call	ct_set
	addi	a1,s0,128
	li	a0,2
	call	ct_set
	addi	a1,s0,192
	li	a0,3
	call	ct_set
	addi	a1,s0,256
	li	a0,4
	call	ct_set
	addi	a1,s0,320
	li	a0,5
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
# 103 "test.c" 1
	mrslideup tr1, tr0, 1
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	lui	s1,%hi(ct_out)
	addi	a0,a0,%lo(ct_out+4)
	addi	s1,s1,%lo(ct_out)
	li	s2,1
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 108 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,512
	call	ct_set
	addi	a1,s0,576
	mv	a0,s2
	call	ct_set
	addi	a1,s0,640
	li	a0,2
	call	ct_set
	addi	a1,s0,704
	li	a0,3
	call	ct_set
	addi	a1,s0,768
	li	a0,4
	call	ct_set
	addi	a1,s0,832
	li	a0,5
	call	ct_set
	addi	a1,s0,896
	li	a0,6
	call	ct_set
	addi	a1,s0,960
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 118 "test.c" 1
	mrslideup acc1, acc0, 2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	li	s3,2
	call	ct_dump
	sw	s3,0(s1)
 #APP
# 123 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1024
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s2
	call	ct_set
	addi	a1,s0,1152
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1216
	li	a0,3
	call	ct_set
	addi	a1,s0,1280
	li	a0,4
	call	ct_set
	addi	a1,s0,1344
	li	a0,5
	call	ct_set
	addi	a1,s0,1408
	li	a0,6
	call	ct_set
	addi	a1,s0,1472
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 133 "test.c" 1
	mrslideup tr3, tr2, 3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s4,3
	call	ct_dump
	sw	s4,0(s1)
 #APP
# 138 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1536
	call	ct_set
	addi	a1,s0,1600
	mv	a0,s2
	call	ct_set
	addi	a1,s0,1664
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1728
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1792
	li	a0,4
	call	ct_set
	addi	a1,s0,1856
	li	a0,5
	call	ct_set
	addi	a1,s0,1920
	li	a0,6
	call	ct_set
	addi	a1,s0,1984
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 148 "test.c" 1
	mrslideup acc2, acc3, 0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s5,4
	call	ct_dump
	sw	s5,0(s1)
 #APP
# 153 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR1)
	addi	s0,s0,%lo(.LANCHOR1)
	addi	a1,s0,-2048
	li	a0,0
	call	ct_set
	addi	a1,s0,-1984
	mv	a0,s2
	call	ct_set
	addi	a1,s0,-1920
	mv	a0,s3
	call	ct_set
	addi	a1,s0,-1856
	mv	a0,s4
	call	ct_set
	addi	a1,s0,-1792
	mv	a0,s5
	call	ct_set
	addi	a1,s0,-1728
	li	a0,5
	call	ct_set
	addi	a1,s0,-1664
	li	a0,6
	call	ct_set
	addi	a1,s0,-1600
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 163 "test.c" 1
	mrslideup tr2, tr2, 1
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s6,5
	call	ct_dump
	sw	s6,0(s1)
 #APP
# 168 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,-1536
	call	ct_set
	addi	a1,s0,-1472
	mv	a0,s2
	call	ct_set
	addi	a1,s0,-1408
	mv	a0,s3
	call	ct_set
	addi	a1,s0,-1344
	mv	a0,s4
	call	ct_set
	addi	a1,s0,-1280
	mv	a0,s5
	call	ct_set
	addi	a1,s0,-1216
	mv	a0,s6
	call	ct_set
	addi	a1,s0,-1152
	li	a0,6
	call	ct_set
	addi	a1,s0,-1088
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 178 "test.c" 1
	msettilemi 1
# 0 "" 2
# 180 "test.c" 1
	msettileni 1
# 0 "" 2
# 182 "test.c" 1
	msettileki 1
# 0 "" 2
# 184 "test.c" 1
	mrslideup acc2, acc3, 1
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s7,6
	call	ct_dump
	sw	s7,0(s1)
 #APP
# 189 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,-1024
	call	ct_set
	addi	a1,s0,-960
	mv	a0,s2
	call	ct_set
	addi	a1,s0,-896
	mv	a0,s3
	call	ct_set
	addi	a1,s0,-832
	mv	a0,s4
	call	ct_set
	addi	a1,s0,-768
	mv	a0,s5
	call	ct_set
	addi	a1,s0,-704
	mv	a0,s6
	call	ct_set
	addi	a1,s0,-640
	mv	a0,s7
	call	ct_set
	addi	a1,s0,-576
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 199 "test.c" 1
	mrslideup tr0, tr1, 5
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s8,7
	call	ct_dump
	sw	s8,0(s1)
 #APP
# 204 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,-512
	call	ct_set
	mv	a0,s2
	addi	a1,s0,-448
	call	ct_set
	mv	a0,s3
	addi	a1,s0,-384
	call	ct_set
	mv	a0,s4
	addi	a1,s0,-320
	call	ct_set
	mv	a0,s5
	addi	a1,s0,-256
	call	ct_set
	mv	a0,s6
	addi	a1,s0,-192
	call	ct_set
	mv	a0,s7
	addi	a1,s0,-128
	call	ct_set
	addi	a1,s0,-64
	mv	a0,s8
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 214 "test.c" 1
	.word 0x6c8200ab  # mrslideup tr1, acc0, 1  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	lw	ra,44(sp)
	lw	s0,40(sp)
	li	a5,8
	sw	a5,0(s1)
	lw	s2,32(sp)
	lw	s1,36(sp)
	lw	s3,28(sp)
	lw	s4,24(sp)
	lw	s5,20(sp)
	lw	s6,16(sp)
	lw	s7,12(sp)
	lw	s8,8(sp)
	li	a0,0
	addi	sp,sp,48
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.set	.LANCHOR1,. + 4096
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-1519603947
	.word	-1037709233
	.word	746829005
	.word	600830371
	.word	-813664283
	.word	-190199121
	.word	859538014
	.word	661598998
	.word	-1879783073
	.word	2135547910
	.word	-1122455209
	.word	-929286404
	.word	-843675723
	.word	-1107156619
	.word	-43340522
	.word	-916253589
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-582307559
	.word	-1205555360
	.word	-174875912
	.word	254232121
	.word	476569989
	.word	1277953726
	.word	-803577825
	.word	1734083909
	.word	1429726625
	.word	667562159
	.word	-85784498
	.word	286653122
	.word	-1192885090
	.word	-457232696
	.word	1155877544
	.word	1013673120
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-777536718
	.word	2060536034
	.word	892504279
	.word	7965599
	.word	-1474347521
	.word	591911036
	.word	-1371672229
	.word	436523051
	.word	1916086230
	.word	-2005305812
	.word	-1163304620
	.word	901406472
	.word	441570964
	.word	1737249340
	.word	1594610256
	.word	453243298
	.type	d3, @object
	.size	d3, 64
d3:
	.word	682218885
	.word	-2024067289
	.word	978392451
	.word	616499113
	.word	1223423286
	.word	1182335507
	.word	1266145440
	.word	1895857517
	.word	-1740709073
	.word	763017154
	.word	1633468415
	.word	635902382
	.word	-804867917
	.word	618452
	.word	1192870876
	.word	757679852
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-98693419
	.word	1278223080
	.word	-836777121
	.word	-1028569931
	.word	-904450128
	.word	6616591
	.word	-1286798359
	.word	854065159
	.word	1699166442
	.word	-1687890533
	.word	2081208334
	.word	-14065936
	.word	-187430300
	.word	591068421
	.word	559526141
	.word	1995481667
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1012130466
	.word	705412751
	.word	-775847340
	.word	-1910678102
	.word	111525997
	.word	-1272246556
	.word	2065593476
	.word	-321509186
	.word	828496899
	.word	679437647
	.word	1943664052
	.word	454928147
	.word	-1719512346
	.word	-1742795947
	.word	-1705434179
	.word	1175297131
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1073601340
	.word	-708472665
	.word	1317081417
	.word	-1995797793
	.word	-2133055312
	.word	865929136
	.word	-284510757
	.word	-746471272
	.word	1127717301
	.word	-1763258192
	.word	-2140980672
	.word	1727363787
	.word	-751605869
	.word	1364226972
	.word	-40729492
	.word	-1718385134
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1458334696
	.word	-2073675827
	.word	-1036318903
	.word	-1526408959
	.word	-2028254566
	.word	2042307561
	.word	-228893428
	.word	-1929134619
	.word	-343600541
	.word	1518667024
	.word	1776935185
	.word	1984788598
	.word	1364657453
	.word	1241681418
	.word	1766994106
	.word	-1488855153
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1406279626
	.word	1822834677
	.word	2118659003
	.word	1665511129
	.word	1865648440
	.word	-1521529899
	.word	-738050143
	.word	-791031452
	.word	-541751844
	.word	1449152138
	.word	-785353124
	.word	-931681739
	.word	-551883485
	.word	822591570
	.word	1580099557
	.word	-112738057
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-826403621
	.word	1634705476
	.word	1987967904
	.word	-364813157
	.word	-1476105911
	.word	-227700472
	.word	746704719
	.word	753910641
	.word	-1990722405
	.word	321653939
	.word	613600549
	.word	-1010378669
	.word	-583085789
	.word	2073079727
	.word	1611827357
	.word	-1654464108
	.type	d10, @object
	.size	d10, 64
d10:
	.word	390852809
	.word	142167328
	.word	1345172744
	.word	-308692948
	.word	209709061
	.word	522307803
	.word	1103366399
	.word	1876691868
	.word	2044651094
	.word	-2032781368
	.word	1428931292
	.word	1041968675
	.word	-1749621518
	.word	-1017389131
	.word	1768454607
	.word	734160115
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-748609365
	.word	645295779
	.word	-978273461
	.word	1818089512
	.word	-1872931031
	.word	-1070911547
	.word	1755877544
	.word	1922898786
	.word	-551007287
	.word	624031664
	.word	-7001708
	.word	358585632
	.word	-707041311
	.word	1378140383
	.word	1888494518
	.word	1883151272
	.type	d12, @object
	.size	d12, 64
d12:
	.word	311021121
	.word	-1987747243
	.word	613950076
	.word	-734684718
	.word	-799027502
	.word	-2053166251
	.word	1891068924
	.word	-8567064
	.word	2123132122
	.word	1128335759
	.word	-60430003
	.word	443578310
	.word	-1542375111
	.word	-1068401036
	.word	-1602375871
	.word	-352892930
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1365762217
	.word	887137674
	.word	50537650
	.word	1883762
	.word	-745097472
	.word	1640976085
	.word	453220594
	.word	1542285176
	.word	709213051
	.word	90758694
	.word	1036986239
	.word	-1786233127
	.word	-1562429338
	.word	2022402929
	.word	218275063
	.word	-608097734
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1519138649
	.word	1186023092
	.word	-1608979346
	.word	-1979085155
	.word	1261871345
	.word	534912659
	.word	-1116719181
	.word	-8402664
	.word	2146717802
	.word	-242124003
	.word	2003154487
	.word	1080447016
	.word	-1521592946
	.word	1811483048
	.word	-200303633
	.word	-931592151
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1390350076
	.word	-272432640
	.word	-359790135
	.word	-1443386732
	.word	595749170
	.word	1988141761
	.word	187634400
	.word	1138625072
	.word	-332073703
	.word	-78296002
	.word	1193620464
	.word	-594737709
	.word	1122496074
	.word	-1525089353
	.word	-380888013
	.word	50389717
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1629579714
	.word	767115410
	.word	109279162
	.word	1371429141
	.word	-135288069
	.word	-861610014
	.word	-709578943
	.word	1024476631
	.word	-545293999
	.word	794673056
	.word	-383164031
	.word	-705154628
	.word	76324505
	.word	-1360875907
	.word	906405277
	.word	-1058622475
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-1652512347
	.word	-702870268
	.word	1217119452
	.word	1947715372
	.word	717301463
	.word	-1974207523
	.word	1852350389
	.word	2117815034
	.word	868525328
	.word	1911672540
	.word	1210710774
	.word	-218212543
	.word	-616169404
	.word	603175702
	.word	-1356873022
	.word	-380716798
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1706220910
	.word	-1910163717
	.word	-285891303
	.word	949884590
	.word	363355732
	.word	-233002774
	.word	1067709179
	.word	-1753493715
	.word	-530308450
	.word	1853338582
	.word	-1679390499
	.word	-1144480868
	.word	-527074804
	.word	784615092
	.word	957503397
	.word	-1472420961
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-676113355
	.word	-40515344
	.word	-1367186433
	.word	811777786
	.word	1846233161
	.word	-756115948
	.word	-1586250302
	.word	-843405558
	.word	171032987
	.word	1529722955
	.word	-1965483891
	.word	-1207828993
	.word	1980949760
	.word	-1576528162
	.word	1894665076
	.word	1232044567
	.type	d20, @object
	.size	d20, 64
d20:
	.word	2068522148
	.word	1304446819
	.word	-570876052
	.word	843678992
	.word	920574859
	.word	1476679072
	.word	-1309503709
	.word	-643872525
	.word	1290434030
	.word	2065799069
	.word	1627762785
	.word	-40755202
	.word	1574981557
	.word	-264222728
	.word	-1529708501
	.word	1150835474
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1565335116
	.word	1404431198
	.word	490700908
	.word	1368531824
	.word	593937230
	.word	-1860403834
	.word	1482347989
	.word	-1834940979
	.word	-1160367908
	.word	202769455
	.word	-1929964787
	.word	1565206018
	.word	664952160
	.word	604816869
	.word	-1121571009
	.word	-241167359
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-226840629
	.word	-1774068647
	.word	608816618
	.word	-480572434
	.word	1380224663
	.word	1387504671
	.word	815986887
	.word	1324469821
	.word	1854108312
	.word	783603375
	.word	-1960761375
	.word	-1825904599
	.word	-1507988655
	.word	-964655339
	.word	-1847321343
	.word	894995538
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1721847853
	.word	-1932727870
	.word	719381070
	.word	-1732152176
	.word	2024390631
	.word	52611094
	.word	859700124
	.word	1615523294
	.word	830287791
	.word	-1477758874
	.word	-1693836610
	.word	-1586975959
	.word	2005588252
	.word	1495123572
	.word	173532462
	.word	312079798
	.type	d24, @object
	.size	d24, 64
d24:
	.word	16170131
	.word	-330531529
	.word	-1933003157
	.word	-999204737
	.word	849758588
	.word	694217307
	.word	-1202355840
	.word	-1759021541
	.word	-2143127263
	.word	-975724569
	.word	-2055423568
	.word	1659621198
	.word	846231900
	.word	-2105869957
	.word	1222938529
	.word	-1257999325
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-454661834
	.word	-1361183024
	.word	-342468087
	.word	-799630158
	.word	1473475635
	.word	1274162369
	.word	967006573
	.word	395956762
	.word	-95427146
	.word	723124898
	.word	1325167933
	.word	-743611455
	.word	-1450287052
	.word	-1090940345
	.word	1704046632
	.word	73914032
	.type	d26, @object
	.size	d26, 64
d26:
	.word	781807620
	.word	-1105329692
	.word	-1684547021
	.word	733565944
	.word	-1564195062
	.word	735391885
	.word	-399848053
	.word	-467938241
	.word	-90697909
	.word	554385650
	.word	-804345261
	.word	795580472
	.word	-1725813487
	.word	-366729863
	.word	-210771015
	.word	-1248702401
	.type	d27, @object
	.size	d27, 64
d27:
	.word	618905184
	.word	-1819694388
	.word	551430274
	.word	-1358579873
	.word	-1673134221
	.word	794549994
	.word	832781314
	.word	1492535799
	.word	55942414
	.word	-1105006844
	.word	-119726698
	.word	-643553244
	.word	1089016614
	.word	1942329622
	.word	874506606
	.word	-748947092
	.type	d28, @object
	.size	d28, 64
d28:
	.word	1347205858
	.word	-1756713610
	.word	1000612912
	.word	-1641190708
	.word	-659527562
	.word	-1221258129
	.word	971183360
	.word	-716950071
	.word	2123136620
	.word	-1784486776
	.word	163009503
	.word	-1763530566
	.word	479312127
	.word	1729878911
	.word	1881245732
	.word	-2068108433
	.type	d29, @object
	.size	d29, 64
d29:
	.word	198151225
	.word	-1122985798
	.word	362701611
	.word	612216111
	.word	1822415624
	.word	1157719915
	.word	2048298167
	.word	-651281511
	.word	-1643966844
	.word	-1576450209
	.word	-1172720526
	.word	1934869506
	.word	-1647970966
	.word	1310078638
	.word	1731974522
	.word	-1512924168
	.type	d30, @object
	.size	d30, 64
d30:
	.word	-419640481
	.word	-81187269
	.word	-1260975594
	.word	926782396
	.word	-285016478
	.word	1168368885
	.word	-1033237959
	.word	-499525703
	.word	-1739363827
	.word	-1693806454
	.word	-1441553493
	.word	515926392
	.word	-1426519887
	.word	-1285561325
	.word	485215250
	.word	-95725378
	.type	d31, @object
	.size	d31, 64
d31:
	.word	-1134494931
	.word	1861846935
	.word	778654109
	.word	2044144094
	.word	-357144613
	.word	68349315
	.word	-1080630310
	.word	829302152
	.word	-973085617
	.word	-1817424334
	.word	-71401892
	.word	-59528972
	.word	-1499726008
	.word	-645208883
	.word	1478590300
	.word	-594867745
	.type	d32, @object
	.size	d32, 64
d32:
	.word	112597312
	.word	1969102705
	.word	832304418
	.word	-1784005180
	.word	197255398
	.word	-1798427461
	.word	1217342754
	.word	1494184879
	.word	-623464604
	.word	103338428
	.word	673458080
	.word	916260425
	.word	1710491780
	.word	677222050
	.word	-219003235
	.word	872155937
	.type	d33, @object
	.size	d33, 64
d33:
	.word	1469233086
	.word	1057472672
	.word	1687284033
	.word	627948107
	.word	1852915946
	.word	1384373459
	.word	-1228174971
	.word	-1583692674
	.word	-1509801274
	.word	-1027634979
	.word	1714819614
	.word	-1764238922
	.word	904148496
	.word	660001032
	.word	-1574257106
	.word	551223690
	.type	d34, @object
	.size	d34, 64
d34:
	.word	2111744898
	.word	429448180
	.word	-832812751
	.word	-1531844955
	.word	-1159930433
	.word	-687304116
	.word	439528690
	.word	-1061173327
	.word	-2030247872
	.word	1639748173
	.word	-1455552380
	.word	119274275
	.word	852869622
	.word	1585882420
	.word	-1266222415
	.word	-535854099
	.type	d35, @object
	.size	d35, 64
d35:
	.word	362341526
	.word	353216688
	.word	1843342123
	.word	-1674830383
	.word	-1808867377
	.word	529865399
	.word	-375603418
	.word	-225316880
	.word	776083638
	.word	-1863225925
	.word	2097073942
	.word	975610456
	.word	-1562334535
	.word	1949778100
	.word	-1885282336
	.word	-380437758
	.type	d36, @object
	.size	d36, 64
d36:
	.word	1735619042
	.word	-2037687934
	.word	510835598
	.word	629518254
	.word	1365520608
	.word	-911687276
	.word	908058367
	.word	782939668
	.word	-114968186
	.word	1729973609
	.word	1484673960
	.word	-1842591218
	.word	-1113272205
	.word	-1953502469
	.word	-843030676
	.word	-2042788704
	.type	d37, @object
	.size	d37, 64
d37:
	.word	-1537309681
	.word	-1596751104
	.word	-988341706
	.word	1098501540
	.word	1668082332
	.word	1229722910
	.word	189145784
	.word	-1872184704
	.word	-1999990881
	.word	1637393870
	.word	-780183887
	.word	546513908
	.word	1258739009
	.word	1933159082
	.word	-185057112
	.word	147719558
	.type	d38, @object
	.size	d38, 64
d38:
	.word	-881758664
	.word	1992158763
	.word	-1138430987
	.word	-1201203968
	.word	499687529
	.word	-1917116335
	.word	-505626059
	.word	-782480742
	.word	-507487999
	.word	1819202466
	.word	-984643745
	.word	1767393078
	.word	1370299547
	.word	949398279
	.word	-1587578320
	.word	-2143759840
	.type	d39, @object
	.size	d39, 64
d39:
	.word	415157088
	.word	280087115
	.word	-1034567329
	.word	-307184280
	.word	-1197981245
	.word	597527363
	.word	104998161
	.word	1895101794
	.word	1036414703
	.word	-1609493431
	.word	-340526147
	.word	1923054759
	.word	-1826364449
	.word	-1820864720
	.word	-339684861
	.word	-657256570
	.type	d40, @object
	.size	d40, 64
d40:
	.word	1984187861
	.word	509267293
	.word	349165867
	.word	-1104182681
	.word	-1457175632
	.word	444670323
	.word	-520184151
	.word	1984521750
	.word	1882233555
	.word	-744069741
	.word	475382246
	.word	-402647170
	.word	-390225748
	.word	-968735160
	.word	-893748207
	.word	-1710776651
	.type	d41, @object
	.size	d41, 64
d41:
	.word	-1584505743
	.word	-1640300831
	.word	-693318288
	.word	-1295009442
	.word	-1473474438
	.word	2110252974
	.word	1557667124
	.word	602381
	.word	296002181
	.word	-1030694223
	.word	1559918663
	.word	919776550
	.word	436495211
	.word	-1995746589
	.word	1691722825
	.word	-932101538
	.type	d42, @object
	.size	d42, 64
d42:
	.word	-3268308
	.word	-419962666
	.word	1476361862
	.word	1628950907
	.word	801676953
	.word	1831812261
	.word	-1556354794
	.word	-518042483
	.word	-779574329
	.word	-513992453
	.word	1891980363
	.word	-1110641364
	.word	-255770693
	.word	-1185967508
	.word	-1525322988
	.word	1717218020
	.type	d43, @object
	.size	d43, 64
d43:
	.word	262501867
	.word	1419790696
	.word	1181765848
	.word	1213431556
	.word	1254624910
	.word	1937154444
	.word	-1087995673
	.word	206031466
	.word	1432133396
	.word	-726253424
	.word	502199988
	.word	1367167667
	.word	306987371
	.word	-453019810
	.word	-295378576
	.word	-123510048
	.type	d44, @object
	.size	d44, 64
d44:
	.word	-1405280213
	.word	-1385832266
	.word	970926765
	.word	1916316357
	.word	1851405913
	.word	-611183578
	.word	488703351
	.word	-86104072
	.word	889854839
	.word	1559529919
	.word	1681229465
	.word	-1528517718
	.word	223650429
	.word	-1771616541
	.word	1155318027
	.word	-1361123437
	.type	d45, @object
	.size	d45, 64
d45:
	.word	-1092075499
	.word	-460625090
	.word	416736350
	.word	1047387693
	.word	526412698
	.word	-1722147043
	.word	52679007
	.word	404493956
	.word	-507392461
	.word	1730235611
	.word	-1646905388
	.word	-1354958887
	.word	170666934
	.word	-1857377236
	.word	-1335921084
	.word	825492483
	.type	d46, @object
	.size	d46, 64
d46:
	.word	369420612
	.word	232628224
	.word	-1724288877
	.word	187903942
	.word	1325341651
	.word	1968320605
	.word	-63490824
	.word	-495882677
	.word	178310840
	.word	-527542498
	.word	764366964
	.word	-161045059
	.word	-235175283
	.word	-1595278291
	.word	-531038953
	.word	-1060263660
	.type	d47, @object
	.size	d47, 64
d47:
	.word	1914991131
	.word	-758219578
	.word	-1561779927
	.word	623467
	.word	843141938
	.word	598548695
	.word	1474483592
	.word	1879074663
	.word	-588409279
	.word	-867716562
	.word	268643340
	.word	-1198791649
	.word	-925218675
	.word	-1678766888
	.word	-2010587757
	.word	892762270
	.type	d48, @object
	.size	d48, 64
d48:
	.word	-1299588871
	.word	1399938215
	.word	-382834309
	.word	365215776
	.word	1222663587
	.word	2045405794
	.word	2033460577
	.word	-1692148114
	.word	-1425588166
	.word	-1504963356
	.word	1090612806
	.word	2094707967
	.word	1100703592
	.word	1219722475
	.word	-802448247
	.word	-1835239511
	.type	d49, @object
	.size	d49, 64
d49:
	.word	2095925169
	.word	1233100999
	.word	-106228575
	.word	-28217495
	.word	704324804
	.word	1959908838
	.word	832177737
	.word	-1661707040
	.word	40577974
	.word	-615257961
	.word	1362435723
	.word	769902680
	.word	-1373030347
	.word	1323328082
	.word	412772479
	.word	-1794895431
	.type	d50, @object
	.size	d50, 64
d50:
	.word	-179909698
	.word	1845726043
	.word	1024541261
	.word	966739727
	.word	-1528669578
	.word	2037696398
	.word	-1477812841
	.word	598880916
	.word	-1656809777
	.word	-1202282660
	.word	2045793849
	.word	2141905383
	.word	-747495463
	.word	-1723328340
	.word	1609724778
	.word	-1020401879
	.type	d51, @object
	.size	d51, 64
d51:
	.word	1515746196
	.word	90044719
	.word	1107272630
	.word	-1662360064
	.word	-632438409
	.word	-588188697
	.word	-1474825235
	.word	314140252
	.word	-1372847904
	.word	-958514499
	.word	-1030023336
	.word	-1488391064
	.word	-828231376
	.word	62595430
	.word	230503319
	.word	140952481
	.type	d52, @object
	.size	d52, 64
d52:
	.word	-561501098
	.word	901643840
	.word	1224177650
	.word	1496535578
	.word	-776256199
	.word	-857939685
	.word	-1837223218
	.word	-390447808
	.word	-482866865
	.word	-524789910
	.word	358739905
	.word	94120311
	.word	-1736903289
	.word	-1969339399
	.word	-195752999
	.word	207057553
	.type	d53, @object
	.size	d53, 64
d53:
	.word	1792692248
	.word	678109769
	.word	222495409
	.word	-142564175
	.word	-586852326
	.word	1418129756
	.word	961132476
	.word	823984553
	.word	1557044770
	.word	-1539541840
	.word	-783560363
	.word	-120163195
	.word	289354080
	.word	-5062270
	.word	828574154
	.word	-518564291
	.type	d54, @object
	.size	d54, 64
d54:
	.word	1035981107
	.word	-62417193
	.word	-1204348222
	.word	-1140920421
	.word	69790769
	.word	-383806525
	.word	1395369349
	.word	2006434655
	.word	1238122844
	.word	-168823816
	.word	-1281087652
	.word	-945990527
	.word	-1925314803
	.word	57415761
	.word	1295695667
	.word	165320185
	.type	d55, @object
	.size	d55, 64
d55:
	.word	1052352648
	.word	338687033
	.word	932256420
	.word	-1857679734
	.word	-2019210390
	.word	-1010149002
	.word	1369863492
	.word	719840070
	.word	-1155780125
	.word	-1163850554
	.word	-1601885233
	.word	-1564693218
	.word	1140276227
	.word	1992947340
	.word	1043374072
	.word	-212805035
	.type	d56, @object
	.size	d56, 64
d56:
	.word	-724067
	.word	936031032
	.word	600882658
	.word	-2023078465
	.word	1944292414
	.word	-1246089792
	.word	1654597155
	.word	-803164717
	.word	1104672459
	.word	86510060
	.word	-1860645446
	.word	253320992
	.word	-780880508
	.word	-1712718910
	.word	1960309378
	.word	-756525648
	.type	d57, @object
	.size	d57, 64
d57:
	.word	-786866624
	.word	-1460970640
	.word	287862389
	.word	263307448
	.word	1493232703
	.word	-1538788836
	.word	1412469157
	.word	-1197916519
	.word	-1356290249
	.word	-1468605663
	.word	408754450
	.word	-1920862914
	.word	-582954906
	.word	373970340
	.word	1904048763
	.word	505521884
	.type	d58, @object
	.size	d58, 64
d58:
	.word	-1222583005
	.word	602063870
	.word	541209897
	.word	-155136079
	.word	-1304139104
	.word	-860112709
	.word	-1639136534
	.word	-474463197
	.word	-333517179
	.word	2055501834
	.word	1300479504
	.word	-2054657515
	.word	895503549
	.word	-1266423597
	.word	1651349095
	.word	-516548130
	.type	d59, @object
	.size	d59, 64
d59:
	.word	1891856771
	.word	1936612462
	.word	-364935261
	.word	530963217
	.word	-1346826142
	.word	1943198448
	.word	-1677366019
	.word	-1380957884
	.word	-1879200930
	.word	-954930933
	.word	1203167466
	.word	285921063
	.word	-1782783807
	.word	1340073808
	.word	-1594357381
	.word	792860395
	.type	d60, @object
	.size	d60, 64
d60:
	.word	1750725688
	.word	1638874144
	.word	-1318028648
	.word	-1251941994
	.word	-738836893
	.word	-246182175
	.word	-1629145592
	.word	1888614005
	.word	294740600
	.word	-547390093
	.word	-2133889275
	.word	541989646
	.word	-87880066
	.word	2060539928
	.word	-928217477
	.word	1920179845
	.type	d61, @object
	.size	d61, 64
d61:
	.word	1507028679
	.word	695210273
	.word	846959980
	.word	225255754
	.word	-1520716358
	.word	1063347708
	.word	1349204467
	.word	-1023327561
	.word	-132977296
	.word	-805450734
	.word	1255195179
	.word	1010413526
	.word	1963117157
	.word	1811378765
	.word	-292477614
	.word	1680757627
	.type	d62, @object
	.size	d62, 64
d62:
	.word	-2088733700
	.word	1921548169
	.word	762773470
	.word	970750858
	.word	-600887649
	.word	1028326978
	.word	-798950737
	.word	862629561
	.word	910116112
	.word	-895361037
	.word	-1309939291
	.word	563144745
	.word	1698248105
	.word	1114178760
	.word	-810933077
	.word	1990510649
	.type	d63, @object
	.size	d63, 64
d63:
	.word	-2128891430
	.word	763075889
	.word	1836142954
	.word	1309359266
	.word	1370486322
	.word	-880375136
	.word	1723416947
	.word	885241371
	.word	-428091444
	.word	-60333951
	.word	-1794324380
	.word	695954322
	.word	1643508620
	.word	1859055344
	.word	-173777103
	.word	-1701626660
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4100
ct_out:
	.zero	4100
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
