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
	addi	sp,sp,-16
	sw	ra,12(sp)
	sw	s0,8(sp)
	sw	s1,4(sp)
	sw	s2,0(sp)
 #APP
# 57 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s1,%hi(.LANCHOR0)
	addi	a1,s1,%lo(.LANCHOR0)
	li	a0,0
	call	ct_set
	addi	s1,s1,%lo(.LANCHOR0)
	addi	a1,s1,64
	li	a0,3
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+4)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+4)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 62 "test.c" 1
	msettilemi 1
# 0 "" 2
# 64 "test.c" 1
	msettileni 4
# 0 "" 2
# 66 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	lui	s0,%hi(ct_out)
	addi	s0,s0,%lo(ct_out)
	addi	t0,s0,260
	li	t1,16
 #APP
# 68 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	call	ct_dump
	li	a5,1
	sw	a5,0(s0)
 #APP
# 73 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,128
	call	ct_set
	addi	a1,s1,192
	li	a0,3
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+2564)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+2564)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 78 "test.c" 1
	msettilemi 1
# 0 "" 2
# 80 "test.c" 1
	msettileni 4
# 0 "" 2
# 82 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t0,4096
	addi	t0,t0,-1020
	add	t0,s0,t0
	li	t1,32
 #APP
# 84 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x200, stride 32
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,2
	sw	a5,0(s0)
 #APP
# 89 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,256
	call	ct_set
	addi	a1,s1,320
	li	a0,3
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+5124)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+5124)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 94 "test.c" 1
	msettilemi 1
# 0 "" 2
# 96 "test.c" 1
	msettileni 3
# 0 "" 2
# 98 "test.c" 1
	msettileki 3
# 0 "" 2
 #NO_APP
	li	t0,4096
	addi	t0,t0,1860
	add	t0,s0,t0
	li	t1,24
 #APP
# 100 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x340, stride 24
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+7172)
	addi	a0,a0,%lo(ct_out+7172)
	li	s2,3
	call	ct_dump
	sw	s2,0(s0)
 #APP
# 105 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,384
	call	ct_set
	addi	a1,s1,448
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+7684)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+7684)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 110 "test.c" 1
	msettilemi 1
# 0 "" 2
# 112 "test.c" 1
	msettileni 4
# 0 "" 2
# 114 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,8192
	addi	t0,t0,516
	add	t0,s0,t0
	li	t1,16
 #APP
# 116 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x400, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+9732)
	addi	a0,a0,%lo(ct_out+9732)
	call	ct_dump
	li	a5,4
	sw	a5,0(s0)
 #APP
# 121 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,512
	call	ct_set
	addi	a1,s1,576
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+10244)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+10244)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 126 "test.c" 1
	msettilemi 1
# 0 "" 2
# 128 "test.c" 1
	msettileni 1
# 0 "" 2
# 130 "test.c" 1
	msettileki 2
# 0 "" 2
 #NO_APP
	li	t0,12288
	addi	t0,t0,-892
	add	t0,s0,t0
	li	t1,16
 #APP
# 132 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x480, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+12292)
	addi	a0,a0,%lo(ct_out+12292)
	call	ct_dump
	li	a5,5
	sw	a5,0(s0)
 #APP
# 137 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,640
	call	ct_set
	addi	a1,s1,704
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+12804)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+12804)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 142 "test.c" 1
	msettilemi 1
# 0 "" 2
# 144 "test.c" 1
	msettileni 4
# 0 "" 2
# 146 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t0,12288
	addi	t0,t0,1796
	add	t0,s0,t0
 #APP
# 148 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x500, stride 0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+14852)
	addi	a0,a0,%lo(ct_out+14852)
	call	ct_dump
	li	a5,6
	sw	a5,0(s0)
 #APP
# 153 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,768
	call	ct_set
	addi	a1,s1,832
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+15364)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+15364)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 158 "test.c" 1
	msettilemi 1
# 0 "" 2
# 160 "test.c" 1
	msettileni 4
# 0 "" 2
# 162 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t0,16384
	addi	t0,t0,964
	add	t0,s0,t0
	li	t1,16
 #APP
# 164 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x7C0, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+17412)
	addi	a0,a0,%lo(ct_out+17412)
	call	ct_dump
	li	a5,7
	sw	a5,0(s0)
 #APP
# 169 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,896
	call	ct_set
	addi	a1,s1,960
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+17924)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+17924)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 174 "test.c" 1
	msettilemi 1
# 0 "" 2
# 176 "test.c" 1
	msettileni 0
# 0 "" 2
# 178 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t0,16384
	addi	t0,t0,1796
	add	t0,s0,t0
	li	t1,16
 #APP
# 180 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+19972)
	addi	a0,a0,%lo(ct_out+19972)
	call	ct_dump
	li	a5,8
	sw	a5,0(s0)
 #APP
# 185 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,1024
	call	ct_set
	addi	a1,s1,1088
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+20484)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+20484)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 190 "test.c" 1
	msettilemi 1
# 0 "" 2
# 192 "test.c" 1
	msettileni 4
# 0 "" 2
# 194 "test.c" 1
	msettileki 0
# 0 "" 2
 #NO_APP
	li	t0,20480
	addi	t0,t0,260
	add	t0,s0,t0
	li	t1,16
 #APP
# 196 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+22532)
	addi	a0,a0,%lo(ct_out+22532)
	call	ct_dump
	li	a5,9
	sw	a5,0(s0)
 #APP
# 201 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,1152
	call	ct_set
	addi	a1,s1,1216
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+23044)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+23044)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 206 "test.c" 1
	msettilemi 1
# 0 "" 2
# 208 "test.c" 1
	msettileni 9
# 0 "" 2
# 210 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t0,24576
	addi	t0,t0,4
	add	t0,s0,t0
	li	t1,16
 #APP
# 212 "test.c" 1
	msbe32 tr0, (t0), t1  # msbe32 tr0, (t0), t1 - base +0x600, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+25092)
	addi	a0,a0,%lo(ct_out+25092)
	call	ct_dump
	li	a5,10
	sw	a5,0(s0)
 #APP
# 217 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,1280
	call	ct_set
	addi	a1,s1,1344
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+25604)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+25604)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 222 "test.c" 1
	msettilemi 1
# 0 "" 2
# 224 "test.c" 1
	msettileni 4
# 0 "" 2
# 226 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t0,28672
	addi	t0,t0,-1276
	add	t0,s0,t0
	li	t1,20
 #APP
# 228 "test.c" 1
	msbe32 tr3, (t0), t1  # msbe32 tr3, (t0), t1 - base +0x700, stride 20
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+27652)
	addi	a0,a0,%lo(ct_out+27652)
	call	ct_dump
	li	a5,11
	sw	a5,0(s0)
 #APP
# 233 "test.c" 1
	# ---- CASE 12 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,1408
	call	ct_set
	addi	a1,s1,1472
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+28164)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+28164)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 238 "test.c" 1
	msettilemi 1
# 0 "" 2
# 240 "test.c" 1
	msettileni 4
# 0 "" 2
# 242 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t0,28672
	addi	t0,t0,-252
	add	t0,s0,t0
	li	t1,16
 #APP
# 244 "test.c" 1
	.word 0x1662842b  # msbe32 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+30212)
	addi	a0,a0,%lo(ct_out+30212)
	call	ct_dump
	li	a5,12
	lw	ra,12(sp)
	sw	a5,0(s0)
	lw	s0,8(sp)
	lw	s1,4(sp)
	lw	s2,0(sp)
	li	a0,0
	addi	sp,sp,16
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-2032160880
	.word	-2007333853
	.word	-1128971710
	.word	181098631
	.word	-1978734166
	.word	-309896481
	.word	1008424834
	.word	-647211244
	.word	1192350894
	.word	-748447007
	.word	-1384969788
	.word	418973645
	.word	-1523445566
	.word	734069395
	.word	-1470850938
	.word	1954632147
	.type	d1, @object
	.size	d1, 64
d1:
	.word	429998426
	.word	549670358
	.word	1632328546
	.word	559131000
	.word	1338103784
	.word	598960747
	.word	-1981294054
	.word	-97307814
	.word	267534253
	.word	96697773
	.word	-1196905057
	.word	1660394267
	.word	-604262275
	.word	1078025287
	.word	1710720615
	.word	-1563738309
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1354718045
	.word	-1846718983
	.word	1886505668
	.word	-1348201980
	.word	-167471338
	.word	1960981184
	.word	-800569017
	.word	-1584514880
	.word	-613940135
	.word	694797676
	.word	-1924133052
	.word	-1071328335
	.word	2022341720
	.word	-1789584060
	.word	835283894
	.word	375100517
	.type	d3, @object
	.size	d3, 64
d3:
	.word	1825383602
	.word	488597569
	.word	47315268
	.word	-1500318947
	.word	1407572243
	.word	-1765052187
	.word	-191863882
	.word	-1563050972
	.word	1856558953
	.word	1917467287
	.word	1446848865
	.word	-630074687
	.word	2083573004
	.word	1312485668
	.word	402212051
	.word	-1738298927
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1734703018
	.word	-62971884
	.word	-16479387
	.word	583492956
	.word	-922064976
	.word	1204178997
	.word	-1442015305
	.word	1586325180
	.word	-351607345
	.word	-100378876
	.word	975069393
	.word	-1155808259
	.word	-1172412584
	.word	547329427
	.word	-1546675045
	.word	-1315110882
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1774892386
	.word	850005147
	.word	1350498265
	.word	972628412
	.word	-147460638
	.word	1982840919
	.word	-156133350
	.word	1670129879
	.word	-67601762
	.word	-666365817
	.word	-1725072903
	.word	-1907047019
	.word	-932281114
	.word	48637767
	.word	-127239854
	.word	-1759850850
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-2045703802
	.word	963419924
	.word	-334106020
	.word	295218727
	.word	-1940160190
	.word	2008871180
	.word	-81924555
	.word	-1670211744
	.word	1738858556
	.word	24155407
	.word	1658622323
	.word	1139851443
	.word	-238715909
	.word	1709847137
	.word	-1467309176
	.word	2133204795
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1790278822
	.word	616996018
	.word	1664142534
	.word	-1612413220
	.word	615806571
	.word	85786592
	.word	799493206
	.word	231527194
	.word	1651228744
	.word	42321764
	.word	1519371163
	.word	-168820554
	.word	665602078
	.word	-1785304102
	.word	537710594
	.word	-2077715172
	.type	d8, @object
	.size	d8, 64
d8:
	.word	1337723014
	.word	-470825444
	.word	201296710
	.word	-933524126
	.word	2050110261
	.word	23183423
	.word	-566415168
	.word	2088874026
	.word	-1377554668
	.word	-411183628
	.word	-2050670693
	.word	-67637037
	.word	381126558
	.word	417345318
	.word	-1645432650
	.word	-1671247004
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-1045955333
	.word	2059717969
	.word	2092092766
	.word	1864698631
	.word	291139838
	.word	-1895285931
	.word	245383471
	.word	-1249349224
	.word	-2114945542
	.word	274849352
	.word	923582350
	.word	1224551216
	.word	-698975488
	.word	1348333188
	.word	953103686
	.word	2057498169
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-1618635024
	.word	-1426527749
	.word	-114452005
	.word	824751259
	.word	-448537493
	.word	-1119916718
	.word	-480528921
	.word	1472627028
	.word	-1378146540
	.word	-715308341
	.word	1984267217
	.word	373024356
	.word	-1294620823
	.word	531076769
	.word	-1033720034
	.word	-229395661
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1849893659
	.word	-272218101
	.word	-2000272082
	.word	1117603962
	.word	-726938536
	.word	-109952129
	.word	901058854
	.word	409382173
	.word	1660922834
	.word	-916474317
	.word	1728946372
	.word	605505916
	.word	1432740799
	.word	692574428
	.word	314913954
	.word	-1253024449
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-145782273
	.word	-990694827
	.word	-520073370
	.word	-726284664
	.word	840292957
	.word	1640209197
	.word	861114790
	.word	771914019
	.word	-820668511
	.word	-551308753
	.word	-988634192
	.word	1335890164
	.word	-1718133703
	.word	1352727920
	.word	184108225
	.word	-1599090452
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1061381346
	.word	-886936628
	.word	-659382275
	.word	-966344743
	.word	558070499
	.word	1817653239
	.word	316023109
	.word	114376637
	.word	-765658769
	.word	-2101034682
	.word	-1003121745
	.word	1705358604
	.word	-883079129
	.word	894966501
	.word	-1934331602
	.word	-1928749246
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-956319765
	.word	36668079
	.word	-1683223298
	.word	981449636
	.word	1139399950
	.word	834841489
	.word	-212251731
	.word	-525630193
	.word	1370691228
	.word	484926633
	.word	-669949356
	.word	878153305
	.word	-1166232755
	.word	-1876217574
	.word	-225210366
	.word	1761821355
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1121259520
	.word	610132603
	.word	1602848871
	.word	519268442
	.word	-156044169
	.word	-888436113
	.word	-1117685096
	.word	-252736639
	.word	119676160
	.word	-441142269
	.word	1606772922
	.word	1204915714
	.word	-753099022
	.word	1578639480
	.word	-1725891919
	.word	-2142787933
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-1308093954
	.word	102713756
	.word	-1465401019
	.word	-1242326613
	.word	1186615863
	.word	-807137772
	.word	-1657164061
	.word	561532844
	.word	-1259654311
	.word	-223450416
	.word	992982292
	.word	-1594266387
	.word	76239500
	.word	-319253958
	.word	1820708004
	.word	-830551257
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-2119456919
	.word	-423167233
	.word	-751799118
	.word	-988201456
	.word	-1671947031
	.word	1532624089
	.word	1277076775
	.word	1843972328
	.word	-1390975585
	.word	128806002
	.word	-141654545
	.word	-1626427782
	.word	-472164573
	.word	626522766
	.word	-1587965551
	.word	1258891548
	.type	d18, @object
	.size	d18, 64
d18:
	.word	127025166
	.word	722256696
	.word	283790624
	.word	-1718430520
	.word	-220570469
	.word	-1805980189
	.word	-1346387295
	.word	-1769183414
	.word	-1430275703
	.word	1643433133
	.word	-1654321256
	.word	1170053572
	.word	1339537714
	.word	-471158
	.word	701415177
	.word	452213949
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-1263276223
	.word	-420054665
	.word	-323566778
	.word	1297823699
	.word	1670152272
	.word	162507113
	.word	1124865445
	.word	33522955
	.word	-656675599
	.word	-868335709
	.word	1843998731
	.word	-1734015341
	.word	1366369447
	.word	2123616336
	.word	-444521701
	.word	-533668633
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1815155020
	.word	1710838052
	.word	1660939234
	.word	1227607154
	.word	-1713874636
	.word	-1425502167
	.word	239828165
	.word	-886975056
	.word	1144872425
	.word	-1992225714
	.word	1680231218
	.word	2068945194
	.word	1446017575
	.word	826089608
	.word	-1983519273
	.word	1980207276
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1200655456
	.word	-1998415794
	.word	1112277404
	.word	321634360
	.word	1407442839
	.word	-392058857
	.word	100371698
	.word	-136960575
	.word	579889323
	.word	-1176759590
	.word	545576936
	.word	2141302465
	.word	1517503731
	.word	-1993780733
	.word	1658514564
	.word	647411679
	.type	d22, @object
	.size	d22, 64
d22:
	.word	881162032
	.word	490805438
	.word	-1259886840
	.word	-550236332
	.word	2042755807
	.word	450545794
	.word	955200000
	.word	2109323163
	.word	-1576557101
	.word	879245250
	.word	-1534617634
	.word	-829902357
	.word	1664003958
	.word	1511452086
	.word	-1049539470
	.word	1490247358
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1760228551
	.word	-530726332
	.word	-1332264583
	.word	-70824860
	.word	-851489025
	.word	239919835
	.word	-1725522072
	.word	-1361198588
	.word	-1094436964
	.word	-2051623510
	.word	-1187305977
	.word	1722514648
	.word	1214556212
	.word	-672414409
	.word	320317978
	.word	-1890894610
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 30724
ct_out:
	.zero	30724
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
