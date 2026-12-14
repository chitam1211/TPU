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
# 60 "test.c" 1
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
# 70 "test.c" 1
	mzero tr1
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	lui	s7,%hi(ct_out)
	addi	a0,a0,%lo(ct_out+4)
	addi	s7,s7,%lo(ct_out)
	li	s2,1
	call	ct_dump
	sw	s2,0(s7)
 #APP
# 75 "test.c" 1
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
# 85 "test.c" 1
	mzero acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	li	s1,2
	call	ct_dump
	sw	s1,0(s7)
 #APP
# 90 "test.c" 1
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
	mv	a0,s1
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
# 100 "test.c" 1
	mzero tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s6,3
	call	ct_dump
	sw	s6,0(s7)
 #APP
# 105 "test.c" 1
	# ---- CASE 04 [normal]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 107 "test.c" 1
	mzero acc3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s5,4
	call	ct_dump
	sw	s5,0(s7)
 #APP
# 112 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 114 "test.c" 1
	mzero acc3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s4,5
	call	ct_dump
	sw	s4,0(s7)
 #APP
# 119 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1536
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 122 "test.c" 1
	msettilemi 1
# 0 "" 2
# 124 "test.c" 1
	msettileni 1
# 0 "" 2
# 126 "test.c" 1
	msettileki 1
# 0 "" 2
# 128 "test.c" 1
	mzero tr2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s3,6
	call	ct_dump
	sw	s3,0(s7)
 #APP
# 133 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1600
	call	ct_set
	mv	a0,s2
	addi	a1,s0,1664
	call	ct_set
	mv	a0,s1
	addi	a1,s0,1728
	call	ct_set
	mv	a0,s6
	addi	a1,s0,1792
	call	ct_set
	mv	a0,s5
	addi	a1,s0,1856
	call	ct_set
	mv	a0,s4
	addi	a1,s0,1920
	call	ct_set
	addi	a1,s0,1984
	mv	a0,s3
	call	ct_set
	lui	a1,%hi(.LANCHOR1-2048)
	addi	a1,a1,%lo(.LANCHOR1-2048)
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 143 "test.c" 1
	.word 0x0c80022b  # mzero2r acc0  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	call	ct_dump
	lw	ra,44(sp)
	lw	s0,40(sp)
	li	a5,7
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
	.set	.LANCHOR1,. + 4096
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-1398103565
	.word	-318588180
	.word	2125637395
	.word	845743717
	.word	450338162
	.word	-1771716611
	.word	-1544611246
	.word	473905261
	.word	-639776436
	.word	-621229422
	.word	1981017136
	.word	2133593236
	.word	-1413800827
	.word	-475280368
	.word	-1483200994
	.word	-1644194564
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-156710996
	.word	469166061
	.word	-489427119
	.word	-1461910312
	.word	-1088819394
	.word	-632006156
	.word	2140537845
	.word	-318413855
	.word	685764502
	.word	1783018157
	.word	257374674
	.word	-1656008985
	.word	1391616438
	.word	515744904
	.word	2118075628
	.word	1538760910
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-875033806
	.word	224187798
	.word	1638615550
	.word	1426113254
	.word	-1547917246
	.word	1142474188
	.word	1735263522
	.word	352716181
	.word	1026950270
	.word	-1388785749
	.word	1687087676
	.word	1411849753
	.word	-1237456784
	.word	-1111498421
	.word	-1267656516
	.word	1876001562
	.type	d3, @object
	.size	d3, 64
d3:
	.word	1041721489
	.word	-1116626626
	.word	1339007535
	.word	1817574580
	.word	-1809668690
	.word	1447634782
	.word	1323015970
	.word	794484751
	.word	1172084669
	.word	1238756266
	.word	1059439293
	.word	-1172557200
	.word	2028294953
	.word	-1049188412
	.word	149541447
	.word	-2040344946
	.type	d4, @object
	.size	d4, 64
d4:
	.word	2018613493
	.word	1440382489
	.word	-1796073216
	.word	-308168358
	.word	-1563574358
	.word	1868539471
	.word	1306992150
	.word	1803772515
	.word	1025496889
	.word	-1009292767
	.word	950448123
	.word	1963298608
	.word	-921049027
	.word	-1676042284
	.word	-1168457110
	.word	1688471789
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1322539326
	.word	-51662913
	.word	-1655328868
	.word	1456652175
	.word	-554589722
	.word	742625054
	.word	1236094718
	.word	1890258723
	.word	1205964196
	.word	1251319053
	.word	-1665693908
	.word	-1169068606
	.word	-874681564
	.word	-860657380
	.word	92643567
	.word	273277834
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-2101521733
	.word	-1889350548
	.word	-1248464793
	.word	1538221446
	.word	-1894963057
	.word	-1371984879
	.word	-1411765558
	.word	1102511601
	.word	1458839655
	.word	127769050
	.word	1505420434
	.word	1997690195
	.word	-550830444
	.word	424083453
	.word	1856640164
	.word	-890749190
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-838674508
	.word	-1982366326
	.word	-817504105
	.word	1367230992
	.word	931031891
	.word	-690291997
	.word	1036037288
	.word	739455342
	.word	1921352090
	.word	-440832916
	.word	453666077
	.word	-1696831512
	.word	-48140568
	.word	419667290
	.word	-1728725084
	.word	1787005843
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-851343269
	.word	1052754850
	.word	-1454450285
	.word	-896115286
	.word	-1315335865
	.word	1144293178
	.word	-1413648991
	.word	269218619
	.word	-1057639106
	.word	-195004823
	.word	700544433
	.word	-315833142
	.word	1397708724
	.word	-1993333499
	.word	-71394484
	.word	-707628205
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-1488836075
	.word	-2092841327
	.word	709739505
	.word	307801248
	.word	-1665445455
	.word	-412659154
	.word	-854087224
	.word	-309276152
	.word	82772700
	.word	1649410906
	.word	-72522969
	.word	13558831
	.word	-290743754
	.word	740056682
	.word	178046353
	.word	1518718799
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-1722469615
	.word	2071999869
	.word	-1157420303
	.word	-214404066
	.word	-2040137107
	.word	-2093679455
	.word	1355513409
	.word	-1940939498
	.word	-2075762286
	.word	-1528153504
	.word	-755697914
	.word	-1950235487
	.word	-1831202237
	.word	1858924514
	.word	-2027616943
	.word	-1381927283
	.type	d11, @object
	.size	d11, 64
d11:
	.word	39888991
	.word	2030851936
	.word	624132384
	.word	-1509861509
	.word	-1492345430
	.word	-696708303
	.word	889147268
	.word	2086975020
	.word	-394522877
	.word	338798255
	.word	-1998119232
	.word	-1031398428
	.word	-1062735699
	.word	-1806029890
	.word	339832430
	.word	845765923
	.type	d12, @object
	.size	d12, 64
d12:
	.word	633227188
	.word	1082749865
	.word	1873155977
	.word	738897107
	.word	-1954959916
	.word	1900068335
	.word	1313791109
	.word	83514118
	.word	599714366
	.word	1997571186
	.word	837100230
	.word	-874932189
	.word	-1552270053
	.word	-1506600525
	.word	-1643032935
	.word	-52278173
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1017032646
	.word	-807668407
	.word	1830192573
	.word	1409304826
	.word	-300373270
	.word	-1889235658
	.word	848220846
	.word	962717136
	.word	-1659402597
	.word	-38159616
	.word	-903171174
	.word	1316835693
	.word	442850674
	.word	-650335093
	.word	55856038
	.word	1694174664
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-560268377
	.word	966347913
	.word	-1562369977
	.word	353577449
	.word	383170321
	.word	-1340592711
	.word	-1533176467
	.word	-452196506
	.word	1863522708
	.word	1606912110
	.word	157853065
	.word	2120325491
	.word	1350751859
	.word	-255615605
	.word	1955628203
	.word	1288081727
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-391709317
	.word	-1316928429
	.word	-2118434196
	.word	-1421227190
	.word	-1743612929
	.word	-52246777
	.word	-229735615
	.word	1189861215
	.word	354976969
	.word	45094158
	.word	2100201048
	.word	-862306567
	.word	1956354317
	.word	238019066
	.word	-471121811
	.word	63669786
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1704681424
	.word	1952913237
	.word	-940289171
	.word	2082832227
	.word	-1816557038
	.word	1899154318
	.word	1405039874
	.word	1279784899
	.word	1686102954
	.word	2146208142
	.word	-869989599
	.word	-822534237
	.word	1856319453
	.word	-1596751754
	.word	-745966906
	.word	1481698513
	.type	d17, @object
	.size	d17, 64
d17:
	.word	742855239
	.word	893423736
	.word	-1802317036
	.word	136833304
	.word	944239930
	.word	1442798198
	.word	1539939087
	.word	881869963
	.word	-1391691159
	.word	1793005612
	.word	-1900356083
	.word	-1126859254
	.word	1594678883
	.word	-329807824
	.word	1889588718
	.word	925476291
	.type	d18, @object
	.size	d18, 64
d18:
	.word	453301469
	.word	-1730798331
	.word	-2030645858
	.word	1249159425
	.word	1975213730
	.word	-1551878486
	.word	-1402602351
	.word	-962882505
	.word	2046903061
	.word	-559394081
	.word	-1247168781
	.word	-1182140755
	.word	752310938
	.word	-1374092374
	.word	1189013878
	.word	1340115745
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-2016119852
	.word	1184620872
	.word	-176593471
	.word	-2056983756
	.word	292314574
	.word	-748705133
	.word	-1074288403
	.word	325329141
	.word	-36350102
	.word	-1236623796
	.word	484034709
	.word	-959700474
	.word	-1667549496
	.word	-723295325
	.word	116299700
	.word	-865099610
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1600574357
	.word	1027738282
	.word	771813487
	.word	242527893
	.word	2058319534
	.word	-900118400
	.word	-211281791
	.word	970897409
	.word	1907978799
	.word	-354442354
	.word	844614113
	.word	-1206799970
	.word	548571684
	.word	1790344155
	.word	-259021603
	.word	712261418
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1856614822
	.word	-1683405351
	.word	1742896533
	.word	2111300306
	.word	2001053382
	.word	656692241
	.word	-448296886
	.word	-869152962
	.word	1516257332
	.word	-758736658
	.word	-1993946591
	.word	759865024
	.word	636637215
	.word	-290184832
	.word	2111258469
	.word	54590152
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-504882440
	.word	255499952
	.word	-415480526
	.word	-1588009374
	.word	421850873
	.word	-379935185
	.word	-950032177
	.word	-797387651
	.word	-137371959
	.word	2021506667
	.word	221894649
	.word	-1513619629
	.word	-2108306674
	.word	-44214611
	.word	-2023728405
	.word	-959121321
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1689441640
	.word	332404909
	.word	660731500
	.word	1303710247
	.word	-1063971665
	.word	1545828117
	.word	1263787481
	.word	-79503205
	.word	579521505
	.word	-109372265
	.word	-475957205
	.word	1882793287
	.word	1135209661
	.word	-268173485
	.word	1761562977
	.word	305267396
	.type	d24, @object
	.size	d24, 64
d24:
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
	.type	d25, @object
	.size	d25, 64
d25:
	.word	1440527191
	.word	515409361
	.word	1894208266
	.word	1213671993
	.word	-62802169
	.word	-914974777
	.word	-884090951
	.word	1006025086
	.word	891751838
	.word	1816639540
	.word	1551918739
	.word	1458351481
	.word	1550711134
	.word	-2025336061
	.word	1631133070
	.word	-490841895
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-209067679
	.word	1488554154
	.word	-1106165436
	.word	-456523944
	.word	1580600277
	.word	855701569
	.word	1482790872
	.word	2088861660
	.word	982940027
	.word	-236241503
	.word	265892126
	.word	-1359020988
	.word	-1600890125
	.word	-528173455
	.word	1461155147
	.word	1662000988
	.type	d27, @object
	.size	d27, 64
d27:
	.word	1917484799
	.word	-490578592
	.word	1128899486
	.word	1383023136
	.word	891364711
	.word	-120916146
	.word	-377158139
	.word	-1782946093
	.word	-1963200654
	.word	1676174783
	.word	-577804542
	.word	-239606189
	.word	228981324
	.word	1385305196
	.word	-66363320
	.word	-1791963828
	.type	d28, @object
	.size	d28, 64
d28:
	.word	-1968543818
	.word	1405329132
	.word	-1734897235
	.word	1659709061
	.word	1506493397
	.word	-465177274
	.word	-289960761
	.word	1724792925
	.word	713761768
	.word	-1237080372
	.word	-1946211086
	.word	710046622
	.word	-1163012560
	.word	849616510
	.word	65515580
	.word	-2128553824
	.type	d29, @object
	.size	d29, 64
d29:
	.word	1941854536
	.word	-183757268
	.word	-1880528400
	.word	-1842745608
	.word	1985641882
	.word	-1673670019
	.word	1375650115
	.word	1336014787
	.word	-1550759888
	.word	-1513448019
	.word	1972828286
	.word	1412777886
	.word	711775245
	.word	1942256026
	.word	900822950
	.word	385137459
	.type	d30, @object
	.size	d30, 64
d30:
	.word	1373199843
	.word	-365145509
	.word	758791877
	.word	1752617074
	.word	1035079495
	.word	1467416701
	.word	-1626279695
	.word	-851228845
	.word	-83804612
	.word	-250631809
	.word	874469089
	.word	-1175685389
	.word	355372459
	.word	1095737192
	.word	1661623816
	.word	-1113098655
	.type	d31, @object
	.size	d31, 64
d31:
	.word	1225155666
	.word	-1921219179
	.word	-1335875396
	.word	-1916166310
	.word	-2104177286
	.word	498775008
	.word	-1435881160
	.word	-690547022
	.word	-1827744500
	.word	-1749676907
	.word	709786803
	.word	-2113989167
	.word	-1467430263
	.word	1495334090
	.word	209968907
	.word	55496086
	.type	d32, @object
	.size	d32, 64
d32:
	.word	32036774
	.word	282091740
	.word	-1197078219
	.word	-256233589
	.word	994916863
	.word	-1222360917
	.word	800329812
	.word	-108146024
	.word	875931038
	.word	1458483014
	.word	934313693
	.word	-1334645033
	.word	872297754
	.word	-761357989
	.word	38132415
	.word	-1873179808
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 3588
ct_out:
	.zero	3588
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
