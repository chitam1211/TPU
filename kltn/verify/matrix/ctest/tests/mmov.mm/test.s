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
# 76 "test.c" 1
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
# 86 "test.c" 1
	mmov.mm tr2, tr1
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
# 91 "test.c" 1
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
# 101 "test.c" 1
	mmov.mm acc3, acc0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	li	s3,2
	call	ct_dump
	sw	s3,0(s1)
 #APP
# 106 "test.c" 1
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
# 116 "test.c" 1
	mmov.mm acc1, tr3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s5,3
	call	ct_dump
	sw	s5,0(s1)
 #APP
# 121 "test.c" 1
	# ---- CASE 04 [normal]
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
	mv	a0,s5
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
# 131 "test.c" 1
	mmov.mm tr0, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s4,4
	call	ct_dump
	sw	s4,0(s1)
 #APP
# 136 "test.c" 1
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
	mv	a0,s5
	call	ct_set
	addi	a1,s0,-1792
	mv	a0,s4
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
# 146 "test.c" 1
	mmov.mm tr1, tr1
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s7,5
	call	ct_dump
	sw	s7,0(s1)
 #APP
# 151 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,-1536
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 154 "test.c" 1
	mmov.mm tr3, acc0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s6,6
	call	ct_dump
	sw	s6,0(s1)
 #APP
# 159 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,-1472
	call	ct_set
	mv	a0,s2
	addi	a1,s0,-1408
	call	ct_set
	mv	a0,s3
	addi	a1,s0,-1344
	call	ct_set
	mv	a0,s5
	addi	a1,s0,-1280
	call	ct_set
	mv	a0,s4
	addi	a1,s0,-1216
	call	ct_set
	mv	a0,s7
	addi	a1,s0,-1152
	call	ct_set
	mv	a0,s6
	addi	a1,s0,-1088
	call	ct_set
	addi	a1,s0,-1024
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 169 "test.c" 1
	msettilemi 1
# 0 "" 2
# 171 "test.c" 1
	msettileni 1
# 0 "" 2
# 173 "test.c" 1
	msettileki 1
# 0 "" 2
# 175 "test.c" 1
	mmov.mm acc2, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	call	ct_dump
	lw	ra,44(sp)
	lw	s0,40(sp)
	li	a5,7
	sw	a5,0(s1)
	lw	s2,32(sp)
	lw	s1,36(sp)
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
	.word	801430322
	.word	-1256253521
	.word	-853402375
	.word	995908320
	.word	-1509456406
	.word	-1236954470
	.word	-1742885742
	.word	-783613790
	.word	-1547574943
	.word	592549009
	.word	-676381656
	.word	-624084407
	.word	-89230418
	.word	513049436
	.word	-571433722
	.word	-1539534383
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1332202100
	.word	399049260
	.word	1447025030
	.word	676493276
	.word	976971816
	.word	-1326173439
	.word	1231811040
	.word	-909522426
	.word	388123743
	.word	2025894540
	.word	1933980780
	.word	-925406027
	.word	1157299353
	.word	275306278
	.word	1810502216
	.word	-1034040986
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-688605985
	.word	-111928634
	.word	-725770293
	.word	-93232992
	.word	353230300
	.word	1845456889
	.word	1404149945
	.word	-419950339
	.word	-685167408
	.word	1671746977
	.word	569267177
	.word	-2116052772
	.word	-1312011453
	.word	-955547394
	.word	-528598075
	.word	-851398732
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-2050544097
	.word	-1361183281
	.word	1888422625
	.word	635772275
	.word	841253913
	.word	19334142
	.word	-1207130277
	.word	-1952693140
	.word	353867721
	.word	2109174898
	.word	252727775
	.word	1351678581
	.word	-1173100710
	.word	-1248743300
	.word	1925364338
	.word	-1821465936
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-237106420
	.word	462097724
	.word	764865342
	.word	-662741843
	.word	-177947356
	.word	110602403
	.word	-2098288065
	.word	-1093612764
	.word	-767159087
	.word	1637386654
	.word	1567074150
	.word	-1524144035
	.word	-1686341393
	.word	1396826803
	.word	-1829003048
	.word	-884021046
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1624973652
	.word	-74680716
	.word	-1243231991
	.word	-2029504156
	.word	-858026919
	.word	1923848243
	.word	238336834
	.word	53495487
	.word	76790077
	.word	736299297
	.word	-880290929
	.word	1689461981
	.word	1017687658
	.word	1594992517
	.word	-102565837
	.word	1500292226
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-813231402
	.word	-1307650151
	.word	1305304422
	.word	634588756
	.word	1381615303
	.word	-790082721
	.word	1711178035
	.word	-1537079075
	.word	-1900534279
	.word	-1719343848
	.word	1978967190
	.word	294827487
	.word	-1421527374
	.word	395217204
	.word	1083715594
	.word	-17937991
	.type	d7, @object
	.size	d7, 64
d7:
	.word	2045686732
	.word	-713406349
	.word	1582299640
	.word	20267829
	.word	1524116653
	.word	-925620422
	.word	317345210
	.word	-537409203
	.word	1338569149
	.word	-1871423043
	.word	-1945259606
	.word	-493479666
	.word	1538243327
	.word	759584616
	.word	-1186674671
	.word	863759240
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1285503812
	.word	625184974
	.word	1106989268
	.word	507224441
	.word	647009572
	.word	658200126
	.word	-1126443939
	.word	-2077481837
	.word	-1451123278
	.word	-1047106962
	.word	30481424
	.word	-1480096097
	.word	1073106151
	.word	1524019546
	.word	513423972
	.word	70119260
	.type	d9, @object
	.size	d9, 64
d9:
	.word	1898526785
	.word	1668203804
	.word	1835711602
	.word	1198375317
	.word	355147545
	.word	-1967664242
	.word	742173624
	.word	1001176960
	.word	257473993
	.word	949267778
	.word	-409234250
	.word	-1157487656
	.word	260236566
	.word	528486316
	.word	863753733
	.word	-945848892
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-399966923
	.word	726156516
	.word	-1056964506
	.word	2036397251
	.word	-1142548154
	.word	-1190848788
	.word	1099020026
	.word	-171989156
	.word	1189959582
	.word	-1341800340
	.word	-1398792304
	.word	-205575572
	.word	-851875054
	.word	-1352044063
	.word	-1052107979
	.word	820881594
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-1361607518
	.word	-786433237
	.word	1731342274
	.word	-1261680396
	.word	1959927378
	.word	1785295856
	.word	8471977
	.word	-1138100631
	.word	-16793309
	.word	-1745294022
	.word	1677751509
	.word	-1067060267
	.word	1018025387
	.word	1602747791
	.word	929961836
	.word	1078511505
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-845334867
	.word	1490855595
	.word	1458366761
	.word	-187121772
	.word	-522211067
	.word	1444664603
	.word	1114052750
	.word	-1441155748
	.word	-1776490360
	.word	1138558538
	.word	-1956222202
	.word	-2125527826
	.word	-1471709959
	.word	954818298
	.word	-1425764259
	.word	-2017522910
	.type	d13, @object
	.size	d13, 64
d13:
	.word	930994539
	.word	2027500343
	.word	-302936213
	.word	1610218221
	.word	1341397510
	.word	-479882485
	.word	1725073245
	.word	-1431065811
	.word	-1277247260
	.word	-113938667
	.word	-230947567
	.word	1900523151
	.word	1461738940
	.word	977592610
	.word	282057316
	.word	-175721812
	.type	d14, @object
	.size	d14, 64
d14:
	.word	107571349
	.word	1495174009
	.word	-1438902092
	.word	1124251849
	.word	-357773401
	.word	1209608044
	.word	-693475045
	.word	1993053343
	.word	-1055683481
	.word	596263775
	.word	314300795
	.word	-1191838317
	.word	230799137
	.word	-630224809
	.word	259652367
	.word	1795330935
	.type	d15, @object
	.size	d15, 64
d15:
	.word	573323845
	.word	1195468647
	.word	585750633
	.word	-1335681635
	.word	1342192621
	.word	-1858052444
	.word	64525543
	.word	-835255639
	.word	1348701893
	.word	-303557594
	.word	2047984610
	.word	1203001338
	.word	903333949
	.word	-705529612
	.word	2071929674
	.word	-704756163
	.type	d16, @object
	.size	d16, 64
d16:
	.word	558400952
	.word	-562250134
	.word	-520927327
	.word	-1010116080
	.word	1828357939
	.word	-1096364630
	.word	2078854646
	.word	-652806377
	.word	-1538959163
	.word	-1342574956
	.word	1431077015
	.word	841138957
	.word	321484992
	.word	648545469
	.word	-983933195
	.word	1175783036
	.type	d17, @object
	.size	d17, 64
d17:
	.word	40343518
	.word	674867598
	.word	-199519224
	.word	-944636106
	.word	-2126953998
	.word	-730654529
	.word	-775292101
	.word	-1465681626
	.word	714866664
	.word	1864309031
	.word	-993214644
	.word	342559581
	.word	1959223070
	.word	2054341227
	.word	1820994678
	.word	-113667888
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1629986604
	.word	1529373398
	.word	-1839301720
	.word	-120145197
	.word	-1579727404
	.word	548724211
	.word	800725650
	.word	773710224
	.word	1896705779
	.word	1214928133
	.word	1033280389
	.word	1159142633
	.word	1261207111
	.word	702283081
	.word	1079330109
	.word	-28226863
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1238480843
	.word	-1198251129
	.word	-1669209950
	.word	93795986
	.word	-462716599
	.word	928540621
	.word	370937435
	.word	-195669174
	.word	527394344
	.word	1931914444
	.word	-1554205447
	.word	-73926733
	.word	-1591216533
	.word	-1519204079
	.word	831177413
	.word	-2144270633
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1647894712
	.word	-1764026833
	.word	-73134998
	.word	1033319265
	.word	-1211736815
	.word	-723119938
	.word	145402305
	.word	-1803806796
	.word	1858040221
	.word	-934382072
	.word	1942400850
	.word	591583660
	.word	647671573
	.word	1646462213
	.word	-315027294
	.word	119016653
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-272404424
	.word	-1247977271
	.word	2094033611
	.word	1353733458
	.word	-466123182
	.word	1987384162
	.word	1971972192
	.word	-840580721
	.word	1223056845
	.word	-1923259086
	.word	705901326
	.word	571683207
	.word	684791795
	.word	708445686
	.word	911113963
	.word	-233892877
	.type	d22, @object
	.size	d22, 64
d22:
	.word	1016894595
	.word	-1979216459
	.word	-415038591
	.word	859789850
	.word	-138887493
	.word	1926560315
	.word	-1627182124
	.word	-1904903651
	.word	-182727343
	.word	-532832699
	.word	1088388295
	.word	489429014
	.word	1543564628
	.word	1163159947
	.word	1799036628
	.word	351303635
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1214691436
	.word	-1526795009
	.word	972131020
	.word	561224343
	.word	-816956869
	.word	-1936453087
	.word	-362433596
	.word	-159751858
	.word	-1896953153
	.word	-785247032
	.word	-1443321985
	.word	752877791
	.word	-300509928
	.word	1748930444
	.word	830936169
	.word	-1865949974
	.type	d24, @object
	.size	d24, 64
d24:
	.word	194144563
	.word	-35752585
	.word	509919485
	.word	-698716667
	.word	-1414056069
	.word	-173356539
	.word	542204114
	.word	1157751354
	.word	1551218612
	.word	-1336031153
	.word	-966400024
	.word	1771871213
	.word	1916098243
	.word	-498325388
	.word	416564468
	.word	612151057
	.type	d25, @object
	.size	d25, 64
d25:
	.word	2125471439
	.word	-915206936
	.word	264383545
	.word	13768365
	.word	417297350
	.word	1552712692
	.word	1119644976
	.word	114964250
	.word	1938021137
	.word	-1003377215
	.word	-305494147
	.word	12553772
	.word	1750970128
	.word	2097380803
	.word	-136377167
	.word	635743939
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-2100660733
	.word	418729427
	.word	-1780987607
	.word	-1023684311
	.word	-744792673
	.word	1699073931
	.word	614721131
	.word	-799892767
	.word	-347443713
	.word	1006552131
	.word	1469851311
	.word	178515980
	.word	203210373
	.word	-488919306
	.word	1477647858
	.word	-91224725
	.type	d27, @object
	.size	d27, 64
d27:
	.word	2111832183
	.word	697618647
	.word	1098465892
	.word	801482479
	.word	-1792767449
	.word	2011957690
	.word	839199234
	.word	736664992
	.word	1610404014
	.word	956612087
	.word	-1162881823
	.word	1242065852
	.word	-973719941
	.word	-1185626878
	.word	767131
	.word	-1928462550
	.type	d28, @object
	.size	d28, 64
d28:
	.word	197281516
	.word	-934064775
	.word	1211267654
	.word	916613029
	.word	1424065016
	.word	-224331808
	.word	1157318764
	.word	-1681443690
	.word	1105662387
	.word	1636936691
	.word	1716267486
	.word	2027122685
	.word	78751977
	.word	543849646
	.word	668236469
	.word	-1424839730
	.type	d29, @object
	.size	d29, 64
d29:
	.word	-1032524972
	.word	829844890
	.word	873061125
	.word	70824565
	.word	1572634150
	.word	585957199
	.word	-380212532
	.word	2053511699
	.word	244882652
	.word	909034182
	.word	1284679732
	.word	1957746946
	.word	-476247860
	.word	1268867290
	.word	-364945001
	.word	-200434650
	.type	d30, @object
	.size	d30, 64
d30:
	.word	-1842090696
	.word	-1667779974
	.word	-2100436731
	.word	901934580
	.word	-575576526
	.word	1372344916
	.word	935545961
	.word	-1328809302
	.word	-1946425633
	.word	413176280
	.word	-926574734
	.word	1936236272
	.word	-2137582855
	.word	1757149243
	.word	126742291
	.word	-549647987
	.type	d31, @object
	.size	d31, 64
d31:
	.word	288164589
	.word	103503885
	.word	199382237
	.word	-684164542
	.word	-1585017245
	.word	1016521242
	.word	-1174165733
	.word	138398770
	.word	429891815
	.word	1728158741
	.word	-2116379110
	.word	-1687385700
	.word	-1335375460
	.word	-1578468357
	.word	-1207699845
	.word	-633090804
	.type	d32, @object
	.size	d32, 64
d32:
	.word	-1879182431
	.word	-348700361
	.word	-1129293976
	.word	-16191044
	.word	-1416002664
	.word	1607748836
	.word	1797576192
	.word	-1779212634
	.word	-886004878
	.word	-1729972881
	.word	-1765274642
	.word	-1183173180
	.word	-227373754
	.word	-320500099
	.word	-969140637
	.word	-2045587240
	.type	d33, @object
	.size	d33, 64
d33:
	.word	-1237327181
	.word	1454529528
	.word	1602608587
	.word	1441043890
	.word	-1582243592
	.word	48183318
	.word	-795805512
	.word	-237679209
	.word	-934957765
	.word	811016573
	.word	1870461884
	.word	-1664444964
	.word	1935433683
	.word	1162737465
	.word	119033567
	.word	2103777063
	.type	d34, @object
	.size	d34, 64
d34:
	.word	533954889
	.word	1205952021
	.word	1083886072
	.word	-1359037783
	.word	1653021401
	.word	751925454
	.word	2083359691
	.word	788881701
	.word	-181119418
	.word	326228732
	.word	644495862
	.word	1443079399
	.word	-610190565
	.word	328912785
	.word	1149329014
	.word	-588374957
	.type	d35, @object
	.size	d35, 64
d35:
	.word	-1846159125
	.word	467479114
	.word	396122315
	.word	834139761
	.word	1752847934
	.word	1579984429
	.word	-803122703
	.word	-217768286
	.word	568975413
	.word	116302022
	.word	48535349
	.word	-992061288
	.word	-366527840
	.word	-387655722
	.word	-1528421209
	.word	1565909812
	.type	d36, @object
	.size	d36, 64
d36:
	.word	453291071
	.word	1875276092
	.word	1606869938
	.word	1166964089
	.word	397778577
	.word	-1137205268
	.word	-563932281
	.word	-882820968
	.word	623030166
	.word	1761344952
	.word	1302875255
	.word	-1214166269
	.word	665502774
	.word	-1950001424
	.word	1018909970
	.word	-1872591391
	.type	d37, @object
	.size	d37, 64
d37:
	.word	944540932
	.word	-1168384342
	.word	-1571816977
	.word	-845449051
	.word	1335337604
	.word	1760424831
	.word	-1790195772
	.word	1731034369
	.word	483680268
	.word	242475104
	.word	-1855674201
	.word	-1252021084
	.word	-309121265
	.word	-1429905722
	.word	-1234692287
	.word	1358555309
	.type	d38, @object
	.size	d38, 64
d38:
	.word	-955073510
	.word	1837184859
	.word	-1478863126
	.word	-853443499
	.word	-791443519
	.word	-1311282561
	.word	-1978787665
	.word	1460886199
	.word	-1703431047
	.word	-385397522
	.word	60417275
	.word	206462740
	.word	-707989179
	.word	-356670233
	.word	612945601
	.word	1074853794
	.type	d39, @object
	.size	d39, 64
d39:
	.word	1870245453
	.word	-1183522227
	.word	-1130918160
	.word	-1371421690
	.word	398217559
	.word	1767121119
	.word	1825287123
	.word	-31331599
	.word	679523548
	.word	-1458153806
	.word	-1705148529
	.word	2019532324
	.word	-1820858836
	.word	-749420185
	.word	-973678959
	.word	-1166197234
	.type	d40, @object
	.size	d40, 64
d40:
	.word	0
	.word	-1
	.word	-2147483648
	.word	2147483647
	.word	-1
	.word	-2147483648
	.word	2147483647
	.word	0
	.word	-2147483648
	.word	2147483647
	.word	0
	.word	-1
	.word	2147483647
	.word	0
	.word	-1
	.word	-2147483648
	.type	d41, @object
	.size	d41, 64
d41:
	.word	-1617775864
	.word	258143450
	.word	-101186967
	.word	1772159811
	.word	864028048
	.word	178910120
	.word	589301861
	.word	-2124219037
	.word	-340966874
	.word	-793787786
	.word	470086653
	.word	1961653509
	.word	1751654769
	.word	-1693915110
	.word	-543988232
	.word	1654220892
	.type	d42, @object
	.size	d42, 64
d42:
	.word	-276664736
	.word	-1504260591
	.word	29333950
	.word	1320038498
	.word	-2104860205
	.word	1375960217
	.word	292821099
	.word	-496923982
	.word	-1046755382
	.word	780382499
	.word	-1597674498
	.word	312043814
	.word	-1221850141
	.word	1650759614
	.word	-550703922
	.word	2094974470
	.type	d43, @object
	.size	d43, 64
d43:
	.word	412208902
	.word	-550769157
	.word	-148849043
	.word	-2134506395
	.word	-1188192963
	.word	-1014653618
	.word	2031372237
	.word	-1301510828
	.word	-139188502
	.word	1755880444
	.word	615077925
	.word	-232674259
	.word	1642132522
	.word	-1677888173
	.word	-309055143
	.word	142789784
	.type	d44, @object
	.size	d44, 64
d44:
	.word	-783241073
	.word	426566847
	.word	-1487608753
	.word	1627111049
	.word	1681995933
	.word	225600592
	.word	89449574
	.word	-544699454
	.word	-710204629
	.word	-586116606
	.word	526968538
	.word	1194372526
	.word	468060741
	.word	-1550738162
	.word	-1406766302
	.word	-601095470
	.type	d45, @object
	.size	d45, 64
d45:
	.word	-930630447
	.word	-1956232528
	.word	-1594184504
	.word	-63797882
	.word	810442560
	.word	1812152920
	.word	-1837003116
	.word	390507715
	.word	-787582335
	.word	-521023342
	.word	1336136321
	.word	-1215829664
	.word	193439800
	.word	-36386349
	.word	-1555746146
	.word	-1340721461
	.type	d46, @object
	.size	d46, 64
d46:
	.word	-187354268
	.word	-604795121
	.word	1170420203
	.word	-232394937
	.word	-204736818
	.word	1623069484
	.word	1530383786
	.word	-1877450330
	.word	-1293481677
	.word	-441207614
	.word	-80550676
	.word	-1427050620
	.word	-896126574
	.word	1822407773
	.word	-1823185574
	.word	1650451977
	.type	d47, @object
	.size	d47, 64
d47:
	.word	-1622935858
	.word	-1471026989
	.word	-422756461
	.word	-2041045684
	.word	-1190904068
	.word	-1839253421
	.word	-1326783403
	.word	-820716964
	.word	1431555548
	.word	2065830677
	.word	-564652967
	.word	1356825546
	.word	2001754518
	.word	-238181306
	.word	2125297491
	.word	-1392904234
	.type	d48, @object
	.size	d48, 64
d48:
	.word	604815425
	.word	925475571
	.word	-1681254123
	.word	-1234858779
	.word	-1467369586
	.word	1502973043
	.word	492385304
	.word	-5010088
	.word	-1311368943
	.word	-1988920846
	.word	-774517856
	.word	267725971
	.word	-2057120946
	.word	-1848923536
	.word	-1900850263
	.word	974072331
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 3588
ct_out:
	.zero	3588
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
