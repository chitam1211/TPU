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
	mrslidedown tr1, tr0, 1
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
	mrslidedown acc1, acc0, 2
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
	mrslidedown tr3, tr2, 3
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
	mrslidedown acc2, acc3, 0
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
	mrslidedown tr2, tr2, 1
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
	mrslidedown acc2, acc3, 1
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
	mrslidedown tr0, tr1, 5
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
	.word 0x5c8200ab  # mrslidedown tr1, acc0, 1  [phai bi tu choi]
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
	.word	35525550
	.word	-553847212
	.word	1689515516
	.word	1530586514
	.word	-1387997182
	.word	419412324
	.word	1668300343
	.word	528121152
	.word	-1074234112
	.word	1272491465
	.word	-1248496962
	.word	-1612251085
	.word	-1418640506
	.word	-43419306
	.word	-558622448
	.word	-456457872
	.type	d1, @object
	.size	d1, 64
d1:
	.word	398863034
	.word	-1836361779
	.word	867837292
	.word	1285279877
	.word	-1398054178
	.word	177063299
	.word	-1664230206
	.word	-744896294
	.word	672908617
	.word	1121929025
	.word	-1476368850
	.word	-1745407674
	.word	-989648287
	.word	732452864
	.word	-2046358105
	.word	-1495903216
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1537824709
	.word	-1368232947
	.word	-1604897638
	.word	-164667023
	.word	1036425480
	.word	-1508445786
	.word	1238958310
	.word	405710178
	.word	845210218
	.word	-371367983
	.word	-1605324187
	.word	708014491
	.word	1396375097
	.word	-428005656
	.word	-1737175087
	.word	726924608
	.type	d3, @object
	.size	d3, 64
d3:
	.word	1995413302
	.word	-739621066
	.word	1209795724
	.word	-1804084007
	.word	-431076221
	.word	-2018556306
	.word	-1015403519
	.word	-2064875245
	.word	863766800
	.word	-522468943
	.word	844420138
	.word	1470363617
	.word	-1949844540
	.word	-560538585
	.word	406377607
	.word	917227156
	.type	d4, @object
	.size	d4, 64
d4:
	.word	95146365
	.word	-1174687182
	.word	-749467587
	.word	1638524171
	.word	2074558347
	.word	300813357
	.word	-1948639225
	.word	-2000854946
	.word	1236618466
	.word	1128754969
	.word	-554650668
	.word	1907259779
	.word	-98096266
	.word	-365360201
	.word	-1663802380
	.word	-1695603676
	.type	d5, @object
	.size	d5, 64
d5:
	.word	649492993
	.word	-724291850
	.word	-1339108016
	.word	-2131739719
	.word	748189861
	.word	446338246
	.word	-493148818
	.word	-1054313526
	.word	683094167
	.word	337824355
	.word	1705857457
	.word	2085439510
	.word	-1465166140
	.word	110879732
	.word	412834310
	.word	-155871619
	.type	d6, @object
	.size	d6, 64
d6:
	.word	350195645
	.word	-1653398838
	.word	393430770
	.word	1472196139
	.word	-1136400362
	.word	821414941
	.word	1079820710
	.word	-678094363
	.word	944092306
	.word	1937738109
	.word	1842390714
	.word	-1016513169
	.word	36776699
	.word	825881754
	.word	606312210
	.word	-224878981
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1631581766
	.word	668829631
	.word	-1880798988
	.word	-199428614
	.word	-1134762176
	.word	-91039055
	.word	-1042963155
	.word	733841139
	.word	1844933014
	.word	-788789968
	.word	-520127521
	.word	1458132512
	.word	728182830
	.word	716711821
	.word	-1983433622
	.word	-577344153
	.type	d8, @object
	.size	d8, 64
d8:
	.word	2053392212
	.word	-1285116465
	.word	1761264249
	.word	290997833
	.word	487687755
	.word	887348066
	.word	-570878045
	.word	-1179172871
	.word	-753556690
	.word	549252085
	.word	-225025369
	.word	-796258770
	.word	2122731191
	.word	2029109246
	.word	104907541
	.word	-263114461
	.type	d9, @object
	.size	d9, 64
d9:
	.word	1826042123
	.word	-1627275708
	.word	-1987439811
	.word	-608067003
	.word	1793728976
	.word	962242037
	.word	313221666
	.word	-1748484074
	.word	1120025335
	.word	-738872765
	.word	429134563
	.word	281277097
	.word	-1474956597
	.word	-2110924927
	.word	-2006010801
	.word	-1311397533
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-1588499287
	.word	804338472
	.word	1168825698
	.word	-155438298
	.word	1626559071
	.word	1881984356
	.word	1759078492
	.word	1864792976
	.word	-1456043462
	.word	-394038219
	.word	-1767743688
	.word	1075777692
	.word	2073642420
	.word	1118907684
	.word	1009899976
	.word	-61015066
	.type	d11, @object
	.size	d11, 64
d11:
	.word	2010446269
	.word	-1491370914
	.word	-458788601
	.word	-1052477660
	.word	-1872534819
	.word	1374045855
	.word	-48885329
	.word	-368230421
	.word	2034901697
	.word	330280783
	.word	694953055
	.word	2044070970
	.word	-1143900628
	.word	-485721863
	.word	-304589962
	.word	21652787
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-139182818
	.word	-1212063876
	.word	-1327847182
	.word	-900221815
	.word	326649361
	.word	1403227724
	.word	1795065754
	.word	-782159299
	.word	813784389
	.word	-602164849
	.word	-79294860
	.word	1668470710
	.word	-1900568719
	.word	-424073320
	.word	918112007
	.word	-935961887
	.type	d13, @object
	.size	d13, 64
d13:
	.word	431521214
	.word	1774014143
	.word	-41872525
	.word	-1257785683
	.word	-808387120
	.word	886341122
	.word	-967966371
	.word	-473008388
	.word	-553357920
	.word	-1656849973
	.word	-1071112708
	.word	-1324601631
	.word	-1416476900
	.word	-1064388263
	.word	1485490387
	.word	268226258
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-2066816276
	.word	560423362
	.word	-903099677
	.word	370589098
	.word	1398731019
	.word	-550679153
	.word	-24200739
	.word	-1028924295
	.word	692917349
	.word	-1642715508
	.word	399200305
	.word	112036708
	.word	-1085676079
	.word	-1470658886
	.word	271904165
	.word	-1421636332
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-885794190
	.word	-392498925
	.word	-905148712
	.word	-1712260149
	.word	-1437488998
	.word	-1007918486
	.word	857639974
	.word	-1718708405
	.word	2079740519
	.word	837134375
	.word	225919152
	.word	1870884924
	.word	-1400499152
	.word	-2041345869
	.word	-1846943566
	.word	1564958093
	.type	d16, @object
	.size	d16, 64
d16:
	.word	72745931
	.word	-390201666
	.word	845161780
	.word	-1744452679
	.word	-2042433125
	.word	419145789
	.word	-1398584730
	.word	1516651184
	.word	429685701
	.word	1619623208
	.word	659595299
	.word	1143449261
	.word	-1491111360
	.word	-119247991
	.word	-434250791
	.word	369818370
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-1074130273
	.word	-303352869
	.word	-957251674
	.word	-1125472796
	.word	198398621
	.word	907814126
	.word	-1357751669
	.word	243029369
	.word	-505744086
	.word	-1983062630
	.word	973330165
	.word	882224208
	.word	115123698
	.word	2057168586
	.word	1584078869
	.word	747111925
	.type	d18, @object
	.size	d18, 64
d18:
	.word	952535884
	.word	-30217097
	.word	-665860210
	.word	777855046
	.word	313052712
	.word	1892816553
	.word	6634143
	.word	1848975527
	.word	-573961645
	.word	-863723915
	.word	140420904
	.word	-1248749266
	.word	-1708983269
	.word	1523875923
	.word	1087325163
	.word	1519161076
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-964979052
	.word	-234549885
	.word	-1409805306
	.word	683436398
	.word	-1783492033
	.word	988250924
	.word	817292
	.word	-641955823
	.word	426127002
	.word	-1122310918
	.word	688571567
	.word	-582768469
	.word	-1483593204
	.word	974976379
	.word	-1448431895
	.word	279268271
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1923381272
	.word	1191615430
	.word	-1965943930
	.word	-465191231
	.word	-1970143288
	.word	-1280208462
	.word	499066761
	.word	-1552033315
	.word	1490187512
	.word	1807643358
	.word	1332814269
	.word	-286264819
	.word	-1013676154
	.word	-1883369139
	.word	-1480807167
	.word	1846993375
	.type	d21, @object
	.size	d21, 64
d21:
	.word	346348117
	.word	1452681827
	.word	2129532292
	.word	1871499712
	.word	2029137693
	.word	-475963463
	.word	1165448371
	.word	-400348500
	.word	421766407
	.word	1784003283
	.word	1916625572
	.word	-124674036
	.word	2077032935
	.word	1970768701
	.word	1000295372
	.word	-685841076
	.type	d22, @object
	.size	d22, 64
d22:
	.word	132006591
	.word	2003190758
	.word	132230057
	.word	-1454887874
	.word	-348620343
	.word	1983494053
	.word	-1044766770
	.word	-1416110042
	.word	394007936
	.word	-581654850
	.word	345123988
	.word	1120001540
	.word	2140313099
	.word	1276408435
	.word	-698508534
	.word	175937040
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-1902998762
	.word	-531888703
	.word	-74747587
	.word	104998549
	.word	1898395937
	.word	-1784864851
	.word	-2102790563
	.word	-382543830
	.word	817445747
	.word	422586428
	.word	-1221289644
	.word	947925000
	.word	261037834
	.word	1015889377
	.word	379030083
	.word	278177195
	.type	d24, @object
	.size	d24, 64
d24:
	.word	321041011
	.word	656239411
	.word	1837025354
	.word	1937096961
	.word	1651632105
	.word	314951341
	.word	-607542359
	.word	358433866
	.word	780224009
	.word	1695414497
	.word	545980530
	.word	685844832
	.word	124602669
	.word	960016018
	.word	793816492
	.word	-1216433122
	.type	d25, @object
	.size	d25, 64
d25:
	.word	685003350
	.word	1047209495
	.word	-970783311
	.word	-1260469676
	.word	1120531337
	.word	430434414
	.word	-468084922
	.word	-1032705541
	.word	-1611599636
	.word	96913447
	.word	1525297976
	.word	-1543515852
	.word	-1643184642
	.word	-693415222
	.word	-410039420
	.word	-1900480073
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-2003006980
	.word	611219025
	.word	-1381944196
	.word	461117094
	.word	1349449170
	.word	1084380159
	.word	-704451643
	.word	174515122
	.word	1266980504
	.word	-1974621489
	.word	-200261378
	.word	1138623360
	.word	-347073544
	.word	-2128875299
	.word	-2145176859
	.word	1356014293
	.type	d27, @object
	.size	d27, 64
d27:
	.word	-1186458471
	.word	-182984647
	.word	-2016485049
	.word	-1099922453
	.word	-1773847863
	.word	169040888
	.word	-1371439675
	.word	-1814580798
	.word	513447703
	.word	825108123
	.word	-345704060
	.word	-1026985843
	.word	-2132266552
	.word	-1885782907
	.word	-820114805
	.word	-1486825192
	.type	d28, @object
	.size	d28, 64
d28:
	.word	1161992649
	.word	1654570447
	.word	2092903547
	.word	696392741
	.word	875055210
	.word	-1464602990
	.word	588347086
	.word	-320811237
	.word	1081024816
	.word	-939756331
	.word	1472795948
	.word	1947111286
	.word	-928692069
	.word	-1194274541
	.word	-330160991
	.word	-1272816494
	.type	d29, @object
	.size	d29, 64
d29:
	.word	-1760887157
	.word	-201956620
	.word	1224929366
	.word	409586684
	.word	-330310130
	.word	-651834715
	.word	-68192003
	.word	71882188
	.word	-1833108524
	.word	1287357732
	.word	727300204
	.word	-2000182171
	.word	2137125582
	.word	-1115229113
	.word	1888761233
	.word	430835765
	.type	d30, @object
	.size	d30, 64
d30:
	.word	-536495887
	.word	1327159930
	.word	-247137695
	.word	-453403418
	.word	588268333
	.word	-364545604
	.word	-1149155553
	.word	959715049
	.word	1912976092
	.word	-1723009651
	.word	1591060738
	.word	-1489883675
	.word	-488057894
	.word	520906689
	.word	1815336983
	.word	509619120
	.type	d31, @object
	.size	d31, 64
d31:
	.word	-55601514
	.word	692730782
	.word	-1259500029
	.word	-1511036088
	.word	600037594
	.word	-1065268124
	.word	1247662830
	.word	1306529613
	.word	-929425729
	.word	-264799895
	.word	-829603177
	.word	1428781791
	.word	-265304061
	.word	-119508540
	.word	479799098
	.word	-1460330308
	.type	d32, @object
	.size	d32, 64
d32:
	.word	-495444415
	.word	-1515754543
	.word	850069214
	.word	-269250609
	.word	-300191266
	.word	-1736881787
	.word	388525577
	.word	514947141
	.word	302901768
	.word	-207233184
	.word	825083496
	.word	-395504419
	.word	292830830
	.word	-331045614
	.word	-538118112
	.word	25510738
	.type	d33, @object
	.size	d33, 64
d33:
	.word	1147143085
	.word	1100250768
	.word	1136880821
	.word	1007926577
	.word	689780622
	.word	-1327878676
	.word	-466866714
	.word	1099937887
	.word	1001627019
	.word	1838197477
	.word	-1318917416
	.word	-1860648665
	.word	80155830
	.word	-1458691226
	.word	2034901186
	.word	-477217181
	.type	d34, @object
	.size	d34, 64
d34:
	.word	775458684
	.word	859591671
	.word	1858372859
	.word	240384968
	.word	212059674
	.word	-30104015
	.word	29945128
	.word	892766223
	.word	399171571
	.word	211406518
	.word	-672994521
	.word	762865763
	.word	1029027350
	.word	-654978980
	.word	1933850292
	.word	-1323892951
	.type	d35, @object
	.size	d35, 64
d35:
	.word	1339579686
	.word	-1420072247
	.word	848842423
	.word	2109853686
	.word	2097372333
	.word	-1626979561
	.word	1267837769
	.word	1032679401
	.word	900910275
	.word	-97718205
	.word	783379446
	.word	1967577097
	.word	1171538673
	.word	1928085380
	.word	-999852528
	.word	-720925036
	.type	d36, @object
	.size	d36, 64
d36:
	.word	-131016111
	.word	-531415040
	.word	910170091
	.word	187874633
	.word	-2065224803
	.word	-1448449062
	.word	29176081
	.word	-2029397318
	.word	173921743
	.word	833472490
	.word	1663969574
	.word	-2115897667
	.word	1957058729
	.word	-791613361
	.word	-286875366
	.word	1858042571
	.type	d37, @object
	.size	d37, 64
d37:
	.word	-1193776559
	.word	1480086398
	.word	-850636371
	.word	-1787933234
	.word	-1135375559
	.word	2074525660
	.word	1313425792
	.word	-554346947
	.word	-95337446
	.word	2129704243
	.word	426325148
	.word	-1731042648
	.word	1049221414
	.word	668191985
	.word	-9960599
	.word	2061340709
	.type	d38, @object
	.size	d38, 64
d38:
	.word	-260580082
	.word	-1328640980
	.word	-1250896089
	.word	360831145
	.word	-652787828
	.word	-507149311
	.word	-1912979172
	.word	-1769656950
	.word	-1146127486
	.word	-1183199252
	.word	907551251
	.word	70018234
	.word	1720022364
	.word	1574826184
	.word	144671078
	.word	-563753998
	.type	d39, @object
	.size	d39, 64
d39:
	.word	1351178626
	.word	445604531
	.word	694075192
	.word	454185934
	.word	-8558474
	.word	1248655454
	.word	-551873245
	.word	1079044048
	.word	2058033083
	.word	-1388663958
	.word	695332958
	.word	672546104
	.word	-957050972
	.word	1443430231
	.word	5272958
	.word	-1700770055
	.type	d40, @object
	.size	d40, 64
d40:
	.word	-1766828046
	.word	-2120210866
	.word	1210933507
	.word	-1251582088
	.word	1410908636
	.word	-741242280
	.word	1410343722
	.word	-1098885106
	.word	472421030
	.word	717631018
	.word	971947140
	.word	-2002828402
	.word	-1436129671
	.word	1196369651
	.word	1745256164
	.word	1896737073
	.type	d41, @object
	.size	d41, 64
d41:
	.word	-1711192870
	.word	400791698
	.word	-1574269802
	.word	-115379216
	.word	-1225346032
	.word	-450997061
	.word	-1405060134
	.word	1621400001
	.word	127697864
	.word	1607001494
	.word	2130793148
	.word	1313816272
	.word	13635030
	.word	-1463666238
	.word	-1410993140
	.word	1007999729
	.type	d42, @object
	.size	d42, 64
d42:
	.word	332223350
	.word	997211157
	.word	1699721528
	.word	594422659
	.word	183522646
	.word	1474641154
	.word	-851204024
	.word	1030278228
	.word	-519749124
	.word	694425036
	.word	604436783
	.word	1235507153
	.word	-2139262860
	.word	449146731
	.word	590604271
	.word	1711438768
	.type	d43, @object
	.size	d43, 64
d43:
	.word	2022063648
	.word	2052977183
	.word	1943858077
	.word	-921099970
	.word	-1547278509
	.word	-120318894
	.word	-1179866180
	.word	830050957
	.word	-172238033
	.word	824755505
	.word	-1566022711
	.word	-783664106
	.word	1781312788
	.word	1184646260
	.word	-71112350
	.word	2114221832
	.type	d44, @object
	.size	d44, 64
d44:
	.word	-108611482
	.word	-613607678
	.word	-1090687645
	.word	-1640898947
	.word	150969011
	.word	1018378232
	.word	1490691943
	.word	-1464479719
	.word	-1698792713
	.word	-1070479074
	.word	1645988576
	.word	-458026874
	.word	-822802998
	.word	-1080696309
	.word	1786691422
	.word	-1782382948
	.type	d45, @object
	.size	d45, 64
d45:
	.word	-1287607399
	.word	1053618678
	.word	-1791720057
	.word	-1125584435
	.word	-929612112
	.word	457724987
	.word	1018170966
	.word	832766403
	.word	451336364
	.word	-462355637
	.word	-1955334797
	.word	-1999262121
	.word	1805948647
	.word	585983819
	.word	1030235361
	.word	-552463224
	.type	d46, @object
	.size	d46, 64
d46:
	.word	-1272662575
	.word	-856223058
	.word	-1485598934
	.word	-1968799532
	.word	2027740812
	.word	1425167533
	.word	-2053274861
	.word	1259533609
	.word	140383435
	.word	-621312882
	.word	-996045940
	.word	-983998618
	.word	-1884570062
	.word	1628601770
	.word	-286528076
	.word	326976330
	.type	d47, @object
	.size	d47, 64
d47:
	.word	-57839262
	.word	484786248
	.word	-1939577627
	.word	353264632
	.word	-1400475856
	.word	378349953
	.word	-1411211186
	.word	954179787
	.word	2052575083
	.word	-249376147
	.word	-606185596
	.word	-1255812315
	.word	901258382
	.word	416052728
	.word	653841101
	.word	728467394
	.type	d48, @object
	.size	d48, 64
d48:
	.word	-711093888
	.word	-1597657465
	.word	-151246484
	.word	763873958
	.word	-2041355331
	.word	313449964
	.word	-241266743
	.word	42873915
	.word	1402692485
	.word	-1528022293
	.word	-1638627182
	.word	-2004671034
	.word	905411560
	.word	-219191033
	.word	-1201660057
	.word	-1906315101
	.type	d49, @object
	.size	d49, 64
d49:
	.word	-1959237179
	.word	-105076921
	.word	1744640222
	.word	1258034391
	.word	-1816420145
	.word	-80541663
	.word	-1505155023
	.word	-1829576733
	.word	2093545902
	.word	158245566
	.word	-1989228964
	.word	163049378
	.word	-514979745
	.word	-1002480002
	.word	1793815699
	.word	-1064184627
	.type	d50, @object
	.size	d50, 64
d50:
	.word	945436332
	.word	1601185803
	.word	-660548857
	.word	-768624707
	.word	-1857467211
	.word	523317826
	.word	1379168700
	.word	-1280557882
	.word	1492052825
	.word	1325413564
	.word	-449053999
	.word	890017598
	.word	-763899007
	.word	1591218779
	.word	-1513310906
	.word	-770150977
	.type	d51, @object
	.size	d51, 64
d51:
	.word	-1810794183
	.word	1008395975
	.word	-1482269750
	.word	344106153
	.word	-461727684
	.word	1948224866
	.word	-406328554
	.word	-494036939
	.word	103506875
	.word	13934204
	.word	1169575896
	.word	-392320057
	.word	1987895490
	.word	948978879
	.word	-1083546064
	.word	1433635376
	.type	d52, @object
	.size	d52, 64
d52:
	.word	650020747
	.word	251563461
	.word	1506094101
	.word	1353489194
	.word	99218750
	.word	312923957
	.word	-1724766197
	.word	714544668
	.word	804895180
	.word	-560382273
	.word	1642917064
	.word	1254624551
	.word	-1941499945
	.word	-379800653
	.word	1483122999
	.word	-1566530253
	.type	d53, @object
	.size	d53, 64
d53:
	.word	-1298646252
	.word	991971837
	.word	480087707
	.word	1302550822
	.word	-610980962
	.word	1559559405
	.word	17195691
	.word	-74126377
	.word	-1688176240
	.word	-695125975
	.word	-1496129634
	.word	485629605
	.word	1994015237
	.word	241296718
	.word	1563329172
	.word	732589356
	.type	d54, @object
	.size	d54, 64
d54:
	.word	300607093
	.word	-575276637
	.word	-519081207
	.word	1751547273
	.word	-906114024
	.word	136980786
	.word	318858869
	.word	1083839352
	.word	1674687678
	.word	-1836236942
	.word	737066427
	.word	1660286681
	.word	1821071267
	.word	-300786913
	.word	1124873293
	.word	-491241311
	.type	d55, @object
	.size	d55, 64
d55:
	.word	-166859605
	.word	-1517099746
	.word	731689984
	.word	-1698690001
	.word	-1157918372
	.word	-2119539375
	.word	1420057290
	.word	1414716136
	.word	1845658745
	.word	-558928294
	.word	1102706205
	.word	175618552
	.word	-795443047
	.word	1484439501
	.word	-859815629
	.word	1378396881
	.type	d56, @object
	.size	d56, 64
d56:
	.word	530421765
	.word	-826061112
	.word	-1876339624
	.word	1605160986
	.word	-1049858458
	.word	1066941347
	.word	-1154408601
	.word	-1834336018
	.word	-535742645
	.word	1340430747
	.word	2021696925
	.word	1968834441
	.word	118086433
	.word	-1672619917
	.word	-1206866850
	.word	548104127
	.type	d57, @object
	.size	d57, 64
d57:
	.word	234905447
	.word	-820595679
	.word	-1862105128
	.word	-157788058
	.word	9694370
	.word	117612320
	.word	-1445578415
	.word	1210514994
	.word	1176956173
	.word	58636887
	.word	-321818814
	.word	1206602619
	.word	-719614258
	.word	2086898071
	.word	-1233429455
	.word	140964810
	.type	d58, @object
	.size	d58, 64
d58:
	.word	-1797871385
	.word	278865280
	.word	-406469167
	.word	1763452512
	.word	-1601074569
	.word	-1994946473
	.word	220163392
	.word	-2069447420
	.word	11612198
	.word	2052293818
	.word	-321236417
	.word	207156211
	.word	-131020832
	.word	1611040998
	.word	-863839031
	.word	-1097652277
	.type	d59, @object
	.size	d59, 64
d59:
	.word	484814356
	.word	-1353969854
	.word	1224506939
	.word	-189998947
	.word	2112143194
	.word	814075985
	.word	-1095656429
	.word	-1252580954
	.word	1947293621
	.word	-887582004
	.word	1250706202
	.word	-456453857
	.word	1187630973
	.word	-27048311
	.word	348075433
	.word	-1604959252
	.type	d60, @object
	.size	d60, 64
d60:
	.word	1062538822
	.word	727702778
	.word	952000690
	.word	818799675
	.word	901004895
	.word	2066309963
	.word	345101122
	.word	-282358177
	.word	-1976666128
	.word	-473363117
	.word	1239934921
	.word	-2085094213
	.word	1132176532
	.word	-684617612
	.word	-1375326924
	.word	407060261
	.type	d61, @object
	.size	d61, 64
d61:
	.word	-403076218
	.word	-994389247
	.word	-1605918469
	.word	96983610
	.word	-343703484
	.word	-1862067092
	.word	-1299682575
	.word	-110803033
	.word	-353315870
	.word	404616297
	.word	1915727204
	.word	1170868466
	.word	578128771
	.word	2113383424
	.word	-893038061
	.word	1797747696
	.type	d62, @object
	.size	d62, 64
d62:
	.word	1879822569
	.word	-917123520
	.word	349960940
	.word	-880386894
	.word	-1082588019
	.word	1006496919
	.word	200256399
	.word	1132816751
	.word	564596575
	.word	-234303200
	.word	1750854867
	.word	896088388
	.word	1364032299
	.word	-338941049
	.word	-1039150229
	.word	-475391518
	.type	d63, @object
	.size	d63, 64
d63:
	.word	483593147
	.word	-1384507669
	.word	-1266831220
	.word	-474471338
	.word	209496944
	.word	1903010583
	.word	-531104845
	.word	1549707499
	.word	509770861
	.word	-2128780155
	.word	186247548
	.word	-611935025
	.word	1047535454
	.word	1971151661
	.word	1048772303
	.word	1140449610
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4100
ct_out:
	.zero	4100
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
