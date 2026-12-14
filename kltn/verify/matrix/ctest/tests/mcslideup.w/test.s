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
	mcslideup.w tr1, tr0, 1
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
	mcslideup.w acc1, acc0, 2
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
	mcslideup.w tr3, tr2, 3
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
	mcslideup.w acc2, acc3, 0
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
	mcslideup.w tr2, tr2, 1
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
	mcslideup.w acc2, acc3, 1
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
	mcslideup.w tr0, tr1, 5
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
	.word 0x8c8a08ab  # mcslideup.w tr1, acc0, 1  [phai bi tu choi]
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
	.word	-1477885254
	.word	-335355283
	.word	-950775539
	.word	623724819
	.word	-1548764048
	.word	-1262912885
	.word	-456501291
	.word	217995107
	.word	-1022255817
	.word	-631238201
	.word	-571991791
	.word	1802101429
	.word	-860170091
	.word	-2065873350
	.word	1953134876
	.word	-1839895781
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1875777358
	.word	1501214479
	.word	1408058908
	.word	-1532294431
	.word	1861319451
	.word	1291005340
	.word	-1820289001
	.word	1127594686
	.word	-1315548513
	.word	1888981928
	.word	52831954
	.word	1911534748
	.word	-295923970
	.word	-460001518
	.word	2087008606
	.word	2143106926
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-451693054
	.word	1434804698
	.word	1533419491
	.word	-1344974429
	.word	-108701151
	.word	-1488697127
	.word	1864443257
	.word	1783383859
	.word	1548036537
	.word	711557489
	.word	-1056885709
	.word	1730570969
	.word	-1665899242
	.word	-1528567976
	.word	-126643264
	.word	209175194
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1894825598
	.word	-1109566859
	.word	-302815965
	.word	-590228847
	.word	1364259493
	.word	-390246787
	.word	-1031670077
	.word	855780911
	.word	242782483
	.word	1125048089
	.word	-846651144
	.word	1169031733
	.word	-1341752193
	.word	2060196433
	.word	-1885504502
	.word	-806654382
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1173947913
	.word	1952993715
	.word	1108233203
	.word	-645145414
	.word	1110367240
	.word	-1156777635
	.word	1781435148
	.word	-145158485
	.word	1320874045
	.word	-2024972897
	.word	1790630777
	.word	-1340124198
	.word	809779344
	.word	-60771446
	.word	-124909905
	.word	-756556817
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-839451028
	.word	-1666415496
	.word	-1762862849
	.word	-1500683053
	.word	-1132567387
	.word	-1389081891
	.word	1795402597
	.word	387914276
	.word	541795618
	.word	1137731254
	.word	1224416643
	.word	-1427484555
	.word	30133164
	.word	-469822369
	.word	1152084865
	.word	-1304454661
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1453278383
	.word	-826544027
	.word	1346980678
	.word	1820270443
	.word	663153548
	.word	-169525092
	.word	-1239564233
	.word	-1726362699
	.word	-1583943167
	.word	1156449838
	.word	300034339
	.word	226999027
	.word	-1002230702
	.word	1288807761
	.word	1612756140
	.word	-21699345
	.type	d7, @object
	.size	d7, 64
d7:
	.word	228901077
	.word	-355635783
	.word	-1366144059
	.word	159682689
	.word	-282288174
	.word	-1084791595
	.word	-886127786
	.word	2134818371
	.word	-874189720
	.word	-98594333
	.word	1641882932
	.word	1786603829
	.word	-1389040904
	.word	907282453
	.word	-767008583
	.word	-1991405241
	.type	d8, @object
	.size	d8, 64
d8:
	.word	1983530631
	.word	-1968241944
	.word	8196303
	.word	1504030005
	.word	-1796266151
	.word	1720720741
	.word	-404704744
	.word	1708465116
	.word	-218117972
	.word	-843397137
	.word	-1959936774
	.word	130576547
	.word	293251863
	.word	-2110939698
	.word	-927462383
	.word	-442866191
	.type	d9, @object
	.size	d9, 64
d9:
	.word	627240424
	.word	-1068967701
	.word	595743852
	.word	-1062880107
	.word	-346155991
	.word	-774019010
	.word	-1779604839
	.word	-855388812
	.word	1115631770
	.word	56463033
	.word	382340298
	.word	1890496273
	.word	-1555341118
	.word	-2037292828
	.word	-2087070850
	.word	404464916
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-211140462
	.word	-1539619358
	.word	-1750472820
	.word	680027919
	.word	801016736
	.word	-853664329
	.word	-1004539694
	.word	2084737965
	.word	-1000889128
	.word	2117882815
	.word	-522301086
	.word	-691197683
	.word	1569591305
	.word	1208651317
	.word	-1865652808
	.word	-1067335656
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-525365110
	.word	-1900313055
	.word	376558745
	.word	-1380860960
	.word	935197722
	.word	-471504918
	.word	1581656912
	.word	-151005314
	.word	892366529
	.word	1161051549
	.word	9730227
	.word	-2132456411
	.word	1240119047
	.word	-1804165319
	.word	-78925266
	.word	-821956493
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1136091148
	.word	780040656
	.word	-1834337245
	.word	926988090
	.word	1057868514
	.word	-926241402
	.word	276062725
	.word	-146390330
	.word	-556583750
	.word	-1779244904
	.word	-360030432
	.word	1608577852
	.word	-1522740065
	.word	-1611259096
	.word	-819355584
	.word	-705708293
	.type	d13, @object
	.size	d13, 64
d13:
	.word	2100540618
	.word	376075255
	.word	204256833
	.word	-208052832
	.word	-171415334
	.word	-1516962695
	.word	-328283292
	.word	1948503843
	.word	-839559563
	.word	-2102785950
	.word	-1260902225
	.word	-391430324
	.word	1225278727
	.word	-26247839
	.word	166289227
	.word	714731192
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1187513208
	.word	-2010751172
	.word	734978949
	.word	-1290395954
	.word	-1192729286
	.word	1723862385
	.word	96718010
	.word	1651743486
	.word	-1940921817
	.word	-1458143333
	.word	-678660520
	.word	1240747268
	.word	723774799
	.word	144418232
	.word	-168998927
	.word	1373923514
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1923903964
	.word	-235720249
	.word	-333706568
	.word	1568343437
	.word	-416211706
	.word	-1853957463
	.word	-1633761177
	.word	-1106451962
	.word	552673810
	.word	-1175673658
	.word	-116530421
	.word	-1051722284
	.word	-1599174113
	.word	1378208069
	.word	663407784
	.word	2027445238
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-364390960
	.word	-2113284630
	.word	-415460734
	.word	-992920347
	.word	1524701849
	.word	-338438507
	.word	442219031
	.word	-395367487
	.word	-672657066
	.word	1358976520
	.word	1570929804
	.word	-508341978
	.word	-497024481
	.word	-1687067505
	.word	-8227442
	.word	-159042502
	.type	d17, @object
	.size	d17, 64
d17:
	.word	359755620
	.word	-1899868416
	.word	981520900
	.word	388470295
	.word	1441123649
	.word	661467055
	.word	526692673
	.word	250831383
	.word	34045453
	.word	495402596
	.word	-269084033
	.word	-578261273
	.word	-1042864340
	.word	-59452843
	.word	-201921616
	.word	2078473176
	.type	d18, @object
	.size	d18, 64
d18:
	.word	214960002
	.word	1162942075
	.word	-7940057
	.word	-430496781
	.word	-1063227727
	.word	1842772083
	.word	114377130
	.word	-1650354871
	.word	481728796
	.word	122514880
	.word	-1414985880
	.word	-1809517925
	.word	-1675838896
	.word	-1850504384
	.word	1008423135
	.word	-1172674548
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-1536318255
	.word	248653115
	.word	-990582616
	.word	530139851
	.word	-1865042714
	.word	846283390
	.word	-958860645
	.word	344510573
	.word	124187149
	.word	2102263542
	.word	-1536484392
	.word	-676106938
	.word	-814661941
	.word	-1455999523
	.word	1966456747
	.word	-1369114801
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-759184419
	.word	1841690963
	.word	2097205614
	.word	1359000755
	.word	1747842052
	.word	-1623155211
	.word	1792038189
	.word	-584578864
	.word	-607193763
	.word	1207757897
	.word	-1383062566
	.word	198885730
	.word	1321287150
	.word	731807144
	.word	1581151967
	.word	1972064902
	.type	d21, @object
	.size	d21, 64
d21:
	.word	2069113017
	.word	894067324
	.word	-940769955
	.word	1296756391
	.word	1002171579
	.word	490721060
	.word	41167220
	.word	-273031817
	.word	-41311541
	.word	1972836501
	.word	-762230392
	.word	-2043663693
	.word	1726977170
	.word	-240806942
	.word	-816308315
	.word	439772605
	.type	d22, @object
	.size	d22, 64
d22:
	.word	688280092
	.word	170474447
	.word	778168304
	.word	-1309736946
	.word	1653353735
	.word	-690000164
	.word	-42645155
	.word	672379049
	.word	1857233352
	.word	-299169219
	.word	1288214424
	.word	264183221
	.word	-350996335
	.word	448374466
	.word	1773865063
	.word	1274265069
	.type	d23, @object
	.size	d23, 64
d23:
	.word	186312879
	.word	-1600258215
	.word	130826377
	.word	-83554901
	.word	-367487076
	.word	-1433671140
	.word	1529744707
	.word	552265152
	.word	1332142041
	.word	-1929320615
	.word	-1546102811
	.word	1451912004
	.word	-340703864
	.word	-600867933
	.word	-1383220429
	.word	1658548367
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1705435723
	.word	-1164031546
	.word	-315097192
	.word	1202076242
	.word	834974734
	.word	-880984447
	.word	1808926086
	.word	368932535
	.word	608213794
	.word	253631934
	.word	969460414
	.word	-1693315841
	.word	-541526418
	.word	-1297783358
	.word	111255292
	.word	1864300604
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1043453887
	.word	-742026213
	.word	-1308148786
	.word	-1902304324
	.word	1503915922
	.word	-456462758
	.word	-2106766084
	.word	-1112591970
	.word	-1218675486
	.word	609027837
	.word	-450853371
	.word	-1257745690
	.word	1159386816
	.word	1207360471
	.word	2011844033
	.word	-859565828
	.type	d26, @object
	.size	d26, 64
d26:
	.word	1806927886
	.word	1982079370
	.word	1763266454
	.word	1034372318
	.word	-1371610708
	.word	1368899894
	.word	-131793100
	.word	-925018127
	.word	-277592280
	.word	1494556069
	.word	744683187
	.word	-1670812049
	.word	1524521821
	.word	1141570137
	.word	-851462133
	.word	611649652
	.type	d27, @object
	.size	d27, 64
d27:
	.word	70113122
	.word	-65787367
	.word	-46233595
	.word	1410667471
	.word	41478432
	.word	-131208333
	.word	1774593428
	.word	-388199082
	.word	-1099956543
	.word	-1053453067
	.word	847630717
	.word	1710425984
	.word	-1734293744
	.word	575068842
	.word	718979592
	.word	-816809665
	.type	d28, @object
	.size	d28, 64
d28:
	.word	361496450
	.word	559827650
	.word	1205688002
	.word	-1227305652
	.word	1163173377
	.word	500795689
	.word	-1966712080
	.word	-1097477602
	.word	515500498
	.word	288845546
	.word	-979581611
	.word	544412857
	.word	-781487384
	.word	-1727785048
	.word	110944280
	.word	923647671
	.type	d29, @object
	.size	d29, 64
d29:
	.word	1121153245
	.word	723215129
	.word	-289144741
	.word	-1014880671
	.word	1316144600
	.word	-597376043
	.word	1724843033
	.word	-644649912
	.word	-1709456032
	.word	41178779
	.word	348588269
	.word	-1516955216
	.word	-1079010798
	.word	-216245922
	.word	1000342840
	.word	-599334260
	.type	d30, @object
	.size	d30, 64
d30:
	.word	-303449997
	.word	-1535605632
	.word	1348954440
	.word	-2140614944
	.word	-1444883489
	.word	1867492423
	.word	-482326890
	.word	-291833133
	.word	255790755
	.word	1349816348
	.word	-1850237657
	.word	2145495128
	.word	-496737683
	.word	-1501033390
	.word	-1489037053
	.word	1056395739
	.type	d31, @object
	.size	d31, 64
d31:
	.word	-1933041537
	.word	-1726022356
	.word	-307121806
	.word	231875613
	.word	-839154398
	.word	-1054136799
	.word	-351210474
	.word	-1128743173
	.word	-690702612
	.word	-1600527429
	.word	424452053
	.word	103845718
	.word	1745898890
	.word	-525077660
	.word	-255936129
	.word	-807373277
	.type	d32, @object
	.size	d32, 64
d32:
	.word	-1712085644
	.word	555443932
	.word	178240340
	.word	585103619
	.word	-328255775
	.word	-993224665
	.word	1366986580
	.word	902162290
	.word	-1081134605
	.word	-777510568
	.word	-378644036
	.word	-1155741697
	.word	-1726455143
	.word	14321841
	.word	1315639304
	.word	-844708905
	.type	d33, @object
	.size	d33, 64
d33:
	.word	-557853627
	.word	16283583
	.word	481522799
	.word	-928278764
	.word	-1100657754
	.word	1062655499
	.word	311107003
	.word	-1098901604
	.word	-2016252735
	.word	-1681643852
	.word	-1028328479
	.word	1119665931
	.word	-600290387
	.word	-760317135
	.word	788070665
	.word	-1089409397
	.type	d34, @object
	.size	d34, 64
d34:
	.word	-531344381
	.word	-569633552
	.word	-930756977
	.word	-741478133
	.word	-1889588840
	.word	385746875
	.word	1355327168
	.word	-1919945034
	.word	1200960121
	.word	1052622148
	.word	-2061231734
	.word	1716981910
	.word	-1948338125
	.word	744322292
	.word	-1994504716
	.word	1222794827
	.type	d35, @object
	.size	d35, 64
d35:
	.word	1336865616
	.word	-656083605
	.word	-60036562
	.word	100391058
	.word	-623901490
	.word	-1220375700
	.word	589492421
	.word	-2096899860
	.word	-973462387
	.word	-1013378824
	.word	-1415172487
	.word	2018611696
	.word	1973609236
	.word	-859534480
	.word	141677136
	.word	1316763040
	.type	d36, @object
	.size	d36, 64
d36:
	.word	826046981
	.word	-306560529
	.word	-403960975
	.word	-2144053858
	.word	228544847
	.word	-157307516
	.word	-1329517393
	.word	377316867
	.word	-1914777932
	.word	-518284239
	.word	755554370
	.word	-1079728281
	.word	-477783687
	.word	163865665
	.word	1627220907
	.word	-16765041
	.type	d37, @object
	.size	d37, 64
d37:
	.word	-1073336951
	.word	-1374970543
	.word	1613600509
	.word	1715632233
	.word	-1301905799
	.word	810521988
	.word	-95364654
	.word	1708728563
	.word	-833266596
	.word	1749793234
	.word	1717289291
	.word	1869680835
	.word	149468157
	.word	1476395999
	.word	1781088757
	.word	-1943895423
	.type	d38, @object
	.size	d38, 64
d38:
	.word	1271374905
	.word	1413613540
	.word	32353387
	.word	1632841295
	.word	-1479911245
	.word	-1084947134
	.word	-476387992
	.word	144210754
	.word	1452400527
	.word	-1142235746
	.word	-1574756342
	.word	1656372118
	.word	895740732
	.word	-652571277
	.word	-498162424
	.word	1801338615
	.type	d39, @object
	.size	d39, 64
d39:
	.word	-1139838050
	.word	-214980621
	.word	631004848
	.word	48092680
	.word	-1347917422
	.word	362364058
	.word	-52374204
	.word	-134571148
	.word	984072110
	.word	-2041268402
	.word	1894191730
	.word	-2125947597
	.word	136503072
	.word	-1420070063
	.word	-1277804449
	.word	223153930
	.type	d40, @object
	.size	d40, 64
d40:
	.word	-1610626755
	.word	-390593
	.word	762964406
	.word	-64634575
	.word	-411539516
	.word	1224855906
	.word	-1740405666
	.word	-183241574
	.word	1724423982
	.word	-1980497468
	.word	-253127601
	.word	-362126181
	.word	-1028806439
	.word	50945930
	.word	-1023264516
	.word	2133004616
	.type	d41, @object
	.size	d41, 64
d41:
	.word	-1598786069
	.word	-716507637
	.word	2009642032
	.word	-1443406284
	.word	-47083619
	.word	1864362716
	.word	-309416400
	.word	536317022
	.word	22759451
	.word	2139966390
	.word	-1563172259
	.word	518917749
	.word	-1661567819
	.word	313831382
	.word	-393850729
	.word	1916316063
	.type	d42, @object
	.size	d42, 64
d42:
	.word	1801971626
	.word	1853594758
	.word	1706966367
	.word	329270393
	.word	-966992469
	.word	-1033733867
	.word	2092496739
	.word	-1107411612
	.word	-1852786346
	.word	1709791551
	.word	-1232630731
	.word	476568794
	.word	1697204508
	.word	-671161806
	.word	1270554070
	.word	-1883073735
	.type	d43, @object
	.size	d43, 64
d43:
	.word	922882621
	.word	-442860504
	.word	-548518453
	.word	1602339905
	.word	776452424
	.word	1779574893
	.word	-1992568783
	.word	100393523
	.word	517561436
	.word	-79227312
	.word	-658746396
	.word	1443090534
	.word	1166930149
	.word	1899703508
	.word	-1374045832
	.word	90530593
	.type	d44, @object
	.size	d44, 64
d44:
	.word	1722387475
	.word	-1863516087
	.word	1333913996
	.word	-1095814986
	.word	592520395
	.word	-1720726888
	.word	-1953313178
	.word	-968158547
	.word	-1301781018
	.word	563788990
	.word	1796536087
	.word	-1920832726
	.word	397339379
	.word	-2021132169
	.word	1197154764
	.word	-1178887138
	.type	d45, @object
	.size	d45, 64
d45:
	.word	-368726444
	.word	-536546713
	.word	1775898211
	.word	-1287802179
	.word	-673773268
	.word	-1733216534
	.word	480206654
	.word	2132019426
	.word	281640083
	.word	1805673246
	.word	1185757239
	.word	-818450763
	.word	-1832383139
	.word	1984428869
	.word	965175507
	.word	811106831
	.type	d46, @object
	.size	d46, 64
d46:
	.word	185792448
	.word	1272990353
	.word	681962443
	.word	1489909310
	.word	1512742288
	.word	-1046629350
	.word	1564869226
	.word	-1718927216
	.word	603978256
	.word	726772470
	.word	-23919374
	.word	134754696
	.word	1124710001
	.word	-1023258126
	.word	-100622725
	.word	-695255880
	.type	d47, @object
	.size	d47, 64
d47:
	.word	-1127558627
	.word	1164029602
	.word	-1161526296
	.word	-140537099
	.word	730885957
	.word	2060354889
	.word	49740254
	.word	217496011
	.word	1360246682
	.word	388235145
	.word	459305484
	.word	54705992
	.word	988389661
	.word	-1430791362
	.word	1226392352
	.word	-771418502
	.type	d48, @object
	.size	d48, 64
d48:
	.word	-526639231
	.word	2107316887
	.word	-1974138748
	.word	1821608068
	.word	-2122889213
	.word	2065379609
	.word	-731588686
	.word	1911662449
	.word	-1908670659
	.word	1629745670
	.word	1564268423
	.word	396789373
	.word	-974818510
	.word	-1854712806
	.word	-2034319963
	.word	1928439900
	.type	d49, @object
	.size	d49, 64
d49:
	.word	-1092362451
	.word	-625759828
	.word	548215694
	.word	1813470992
	.word	-1394752739
	.word	-1208922782
	.word	-1084375771
	.word	-319993938
	.word	1625113050
	.word	-916627719
	.word	-746210725
	.word	-2013434055
	.word	644041309
	.word	1798286103
	.word	-1463383908
	.word	1675685853
	.type	d50, @object
	.size	d50, 64
d50:
	.word	-195553712
	.word	1634222548
	.word	1965164408
	.word	1274528013
	.word	110191909
	.word	1315778353
	.word	-1378239547
	.word	-1170863069
	.word	104575941
	.word	2028210029
	.word	487643094
	.word	1586943384
	.word	-1283203963
	.word	-1532636130
	.word	947399561
	.word	2079907477
	.type	d51, @object
	.size	d51, 64
d51:
	.word	-1707456423
	.word	-1013605828
	.word	-1636989080
	.word	1412912924
	.word	-781290213
	.word	412379798
	.word	-877011947
	.word	-765889736
	.word	-1069567382
	.word	-1687533932
	.word	-635417489
	.word	2126871184
	.word	-1836956413
	.word	1309194067
	.word	1569418484
	.word	262801006
	.type	d52, @object
	.size	d52, 64
d52:
	.word	347869830
	.word	-2007010483
	.word	-944279225
	.word	-972831332
	.word	1924473303
	.word	1933047074
	.word	808791690
	.word	-675323037
	.word	-390974241
	.word	-1571985704
	.word	-1811642538
	.word	-1333040734
	.word	-1640937195
	.word	-1119473598
	.word	-1366556907
	.word	-1686111906
	.type	d53, @object
	.size	d53, 64
d53:
	.word	596041742
	.word	290894069
	.word	-1030555640
	.word	-2090264121
	.word	888691055
	.word	-1524613709
	.word	-745279837
	.word	1956980610
	.word	1465951746
	.word	1968871991
	.word	-963047015
	.word	1139217405
	.word	-1050950261
	.word	-303268420
	.word	1070111794
	.word	1059936347
	.type	d54, @object
	.size	d54, 64
d54:
	.word	-146493877
	.word	968177624
	.word	394477913
	.word	125868174
	.word	-585263820
	.word	-1061366489
	.word	-72404456
	.word	759417309
	.word	-1762087294
	.word	-1486299015
	.word	1734833924
	.word	1027265992
	.word	1273343654
	.word	1490848871
	.word	1814435816
	.word	-374083401
	.type	d55, @object
	.size	d55, 64
d55:
	.word	1966465201
	.word	-744024013
	.word	-1234308685
	.word	541667021
	.word	-1651048699
	.word	-1284547815
	.word	1933350123
	.word	469536120
	.word	445105822
	.word	-453713764
	.word	560181911
	.word	1057512204
	.word	-59113822
	.word	-111272640
	.word	1817511839
	.word	-564603646
	.type	d56, @object
	.size	d56, 64
d56:
	.word	853829843
	.word	1959604439
	.word	1072288717
	.word	1118506437
	.word	1415039358
	.word	1645233144
	.word	-1783215968
	.word	-1930145465
	.word	-1506107967
	.word	1723040160
	.word	-1935767049
	.word	-1980809051
	.word	-1159116709
	.word	-438468091
	.word	900807030
	.word	1664902978
	.type	d57, @object
	.size	d57, 64
d57:
	.word	-972092391
	.word	-1355877415
	.word	539634800
	.word	771484358
	.word	71295243
	.word	1642338983
	.word	-469840057
	.word	648730667
	.word	-546487630
	.word	-476234535
	.word	338836545
	.word	983592489
	.word	-475898954
	.word	1452826248
	.word	1987645172
	.word	108430135
	.type	d58, @object
	.size	d58, 64
d58:
	.word	-2061183459
	.word	2021434731
	.word	-90008826
	.word	-1659323617
	.word	673211586
	.word	1304748491
	.word	857595380
	.word	-714664532
	.word	-1605392373
	.word	492257846
	.word	-1452241482
	.word	-1743758982
	.word	1103056767
	.word	1011408762
	.word	-60753424
	.word	-888309022
	.type	d59, @object
	.size	d59, 64
d59:
	.word	75691118
	.word	-784351349
	.word	-982003820
	.word	-981961908
	.word	1207990653
	.word	1787587898
	.word	1742208202
	.word	250689330
	.word	-1113589325
	.word	-1708632244
	.word	-1904988048
	.word	-504446347
	.word	-197534762
	.word	1546017341
	.word	1481741726
	.word	-2047025169
	.type	d60, @object
	.size	d60, 64
d60:
	.word	-2077115953
	.word	1957552387
	.word	-480078469
	.word	2029386266
	.word	-660753733
	.word	-893542407
	.word	638508674
	.word	1752416987
	.word	947233233
	.word	914504260
	.word	-20696804
	.word	1604689563
	.word	341763961
	.word	821479643
	.word	948912177
	.word	1241886044
	.type	d61, @object
	.size	d61, 64
d61:
	.word	-486165487
	.word	-1358797553
	.word	-1502585164
	.word	-1943897924
	.word	-1152151278
	.word	-1309544596
	.word	1099611695
	.word	668286255
	.word	-1321835860
	.word	-1581073466
	.word	1048116108
	.word	1872538643
	.word	1599480994
	.word	280628471
	.word	596824573
	.word	801564962
	.type	d62, @object
	.size	d62, 64
d62:
	.word	-2105252083
	.word	506789791
	.word	1338503231
	.word	123855162
	.word	360978438
	.word	-1837604021
	.word	-188780101
	.word	1652430529
	.word	271104208
	.word	341404093
	.word	492812969
	.word	-261106861
	.word	1251374783
	.word	1088294103
	.word	-757401033
	.word	-854830832
	.type	d63, @object
	.size	d63, 64
d63:
	.word	-2027696329
	.word	1001416140
	.word	-765785054
	.word	-1948162341
	.word	642385213
	.word	-1366660290
	.word	1455528001
	.word	370048377
	.word	2112375960
	.word	-55509320
	.word	-306545114
	.word	328632449
	.word	793623304
	.word	-1016204926
	.word	-693217712
	.word	-767395892
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4100
ct_out:
	.zero	4100
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
