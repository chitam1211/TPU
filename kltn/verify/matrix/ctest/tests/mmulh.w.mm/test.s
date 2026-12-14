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
	mmulh.w.mm acc0, acc1, acc2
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
	mmulh.w.mm acc3, acc2, acc0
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
	mmulh.w.mm acc3, acc1, acc2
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
	mmulh.w.mm acc0, acc1, acc2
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
	mmulh.w.mm acc1, acc1, acc2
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
	mmulh.w.mm acc2, acc2, acc2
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
	mmulh.w.mm acc1, acc0, acc3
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
	mmulh.w.mm acc0, acc1, acc2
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
	mmulh.w.mm acc1, acc3, acc0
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
	.word 0x37d3122b  # mmulh.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	422111491
	.word	1912256382
	.word	2071577289
	.word	-514754499
	.word	-638496763
	.word	1668366273
	.word	-1378086677
	.word	-816404218
	.word	-1111757492
	.word	-680926294
	.word	613961768
	.word	1216559072
	.word	530293607
	.word	-1052477484
	.word	984457901
	.word	-636953790
	.type	d1, @object
	.size	d1, 64
d1:
	.word	867679542
	.word	-644264506
	.word	-281913008
	.word	-824389276
	.word	885004216
	.word	1083555514
	.word	-903022075
	.word	791758705
	.word	-1806508560
	.word	-405758506
	.word	260285486
	.word	16355183
	.word	-1058449546
	.word	-2077585664
	.word	498782945
	.word	-1018537559
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-944988840
	.word	901478644
	.word	-763112307
	.word	861030604
	.word	-643319878
	.word	-806868165
	.word	-1716753212
	.word	692445133
	.word	-1380607085
	.word	285642235
	.word	-1671952949
	.word	1917157135
	.word	1522394701
	.word	-336779871
	.word	-154507539
	.word	-1440295426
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
	.word	1315002357
	.word	1675016063
	.word	-664470742
	.word	1798847980
	.word	-1394070880
	.word	2038530420
	.word	-745112979
	.word	-896766138
	.word	-821420168
	.word	-675345406
	.word	-2139457481
	.word	480928606
	.word	-1977862857
	.word	-637983783
	.word	-223336518
	.word	963630984
	.type	d6, @object
	.size	d6, 64
d6:
	.word	65502936
	.word	-1272579023
	.word	-1630501439
	.word	-1663848037
	.word	-1483152014
	.word	1501928698
	.word	-1932622164
	.word	1407255653
	.word	-476743544
	.word	584107828
	.word	2083025709
	.word	-1178712406
	.word	1983784063
	.word	1260434827
	.word	-1295650543
	.word	-1963239934
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1813514354
	.word	-1910174476
	.word	-1443816092
	.word	290532007
	.word	1517345803
	.word	-1341576299
	.word	1833511628
	.word	-423539239
	.word	-1842493538
	.word	1502724800
	.word	-1441260178
	.word	146420939
	.word	-1630985889
	.word	-1070553936
	.word	606333181
	.word	-47960263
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
	.word	1957240759
	.word	815926913
	.word	1888975841
	.word	240432637
	.word	913908517
	.word	1314918344
	.word	833457952
	.word	-1285359641
	.word	-1551929204
	.word	-842643823
	.word	-311232461
	.word	1727173119
	.word	-1922452626
	.word	-366912704
	.word	1114760346
	.word	-1004557068
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1276654224
	.word	-1580884326
	.word	-1398908472
	.word	460704365
	.word	2113307833
	.word	-1347918910
	.word	-918142438
	.word	-1260834341
	.word	-991696619
	.word	1894877527
	.word	-156344623
	.word	1789048501
	.word	-1082995908
	.word	153162360
	.word	-442364708
	.word	1883878976
	.type	d12, @object
	.size	d12, 64
d12:
	.word	141820907
	.word	1305107781
	.word	-797380329
	.word	1958324777
	.word	-1280126413
	.word	768128457
	.word	963964169
	.word	1124495746
	.word	-1351782830
	.word	-909762817
	.word	1632376889
	.word	1452608841
	.word	-897092156
	.word	-431881849
	.word	2111455172
	.word	-299455365
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1035919893
	.word	46383186
	.word	590334032
	.word	-779092206
	.word	-1366116614
	.word	1901050861
	.word	392159793
	.word	2062728621
	.word	1463255768
	.word	-1219303706
	.word	1257488533
	.word	289526893
	.word	1371909790
	.word	-1884282258
	.word	459143445
	.word	-1801892532
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1763823433
	.word	-1989469021
	.word	-1428739913
	.word	377107815
	.word	457651195
	.word	-1023306494
	.word	1449866713
	.word	348609398
	.word	-1067641310
	.word	-2088238941
	.word	2082494136
	.word	-702926776
	.word	-1630198118
	.word	-1121042134
	.word	-58756270
	.word	98091737
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1664934279
	.word	1303405138
	.word	-1228644537
	.word	791710224
	.word	1019323768
	.word	-1702469581
	.word	-1906566907
	.word	-1344984225
	.word	140988733
	.word	-1515437578
	.word	-2028179208
	.word	1807018479
	.word	-1602479985
	.word	633456117
	.word	1839793597
	.word	1165706210
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-2041391377
	.word	1389614481
	.word	1468556415
	.word	117485148
	.word	-64049412
	.word	-1676461025
	.word	266423581
	.word	-229113827
	.word	939147264
	.word	631640667
	.word	-419821088
	.word	855441755
	.word	831004958
	.word	1662092428
	.word	1398003718
	.word	1677467119
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-816141938
	.word	-2130477389
	.word	-1226689558
	.word	882232528
	.word	1512966922
	.word	-326147306
	.word	154930170
	.word	-1917537835
	.word	770975177
	.word	-52255784
	.word	108019268
	.word	1398977270
	.word	1939367490
	.word	-1184570101
	.word	-1266383084
	.word	-1491904266
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-930663184
	.word	-158438128
	.word	-649889543
	.word	1122530660
	.word	-1814525052
	.word	774231793
	.word	-780461070
	.word	-217581892
	.word	-1721735469
	.word	2024616638
	.word	554852835
	.word	1622768889
	.word	610891349
	.word	-1962491063
	.word	408756990
	.word	-859904798
	.type	d19, @object
	.size	d19, 64
d19:
	.word	334965764
	.word	76561965
	.word	511748048
	.word	-131459613
	.word	1847472765
	.word	-344944888
	.word	-1818146426
	.word	618692592
	.word	-971638638
	.word	-58441550
	.word	323784324
	.word	2121773068
	.word	-24438937
	.word	1819708464
	.word	149650889
	.word	-649340734
	.type	d20, @object
	.size	d20, 64
d20:
	.word	797492460
	.word	-696264654
	.word	863001362
	.word	-1664393750
	.word	2088718806
	.word	1899476865
	.word	1120813278
	.word	-1032490359
	.word	-914132552
	.word	-729024866
	.word	645524695
	.word	-1018672520
	.word	2132941329
	.word	1002141792
	.word	1599117214
	.word	1245499609
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-1786628489
	.word	-683684752
	.word	2030443959
	.word	1406752525
	.word	-1161472406
	.word	-641535765
	.word	338002747
	.word	-1328435422
	.word	-1704721227
	.word	-1898384273
	.word	1499172590
	.word	-938897036
	.word	-1188989698
	.word	1712663160
	.word	-81479597
	.word	251547541
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
