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
	mcslidedown.w tr1, tr0, 1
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
	mcslidedown.w acc1, acc0, 2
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
	mcslidedown.w tr3, tr2, 3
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
	mcslidedown.w acc2, acc3, 0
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
	mcslidedown.w tr2, tr2, 1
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
	mcslidedown.w acc2, acc3, 1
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
	mcslidedown.w tr0, tr1, 5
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
	.word 0x7c8a08ab  # mcslidedown.w tr1, acc0, 1  [phai bi tu choi]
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
	.word	-1439044251
	.word	1620801908
	.word	-343939943
	.word	-397491766
	.word	-747569355
	.word	-276464926
	.word	-693498061
	.word	-38659394
	.word	-286132631
	.word	-762660603
	.word	-1134045368
	.word	-397508821
	.word	16865824
	.word	1110996591
	.word	762429030
	.word	1595276515
	.type	d1, @object
	.size	d1, 64
d1:
	.word	528672631
	.word	-458669186
	.word	-1955370231
	.word	-1326618093
	.word	1890002990
	.word	160834018
	.word	1007731937
	.word	713202162
	.word	67374052
	.word	-414700762
	.word	1140150263
	.word	-538441327
	.word	123556271
	.word	-1585142975
	.word	494025117
	.word	-791636725
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1152837625
	.word	-901251290
	.word	-1142862552
	.word	1094871858
	.word	-43392899
	.word	332215837
	.word	1186885575
	.word	410961703
	.word	755729654
	.word	-21265911
	.word	-1887804437
	.word	1154944148
	.word	825420052
	.word	470458214
	.word	-1673223526
	.word	-1591778439
	.type	d3, @object
	.size	d3, 64
d3:
	.word	863902254
	.word	1229897272
	.word	-127672741
	.word	-1327038113
	.word	1858284830
	.word	381445740
	.word	-1270061226
	.word	1865210648
	.word	49315177
	.word	-48084852
	.word	381218358
	.word	-209442669
	.word	-1914835680
	.word	564491281
	.word	316415108
	.word	479069707
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-1796493439
	.word	1334082963
	.word	-283055510
	.word	-1674413915
	.word	481010545
	.word	470981214
	.word	1317177890
	.word	962825239
	.word	-41526250
	.word	86297673
	.word	1213843663
	.word	-798127907
	.word	1201672602
	.word	-641047472
	.word	-1367331584
	.word	-1200342047
	.type	d5, @object
	.size	d5, 64
d5:
	.word	172683302
	.word	591417370
	.word	-1396018575
	.word	1250256990
	.word	1268347464
	.word	-28401482
	.word	334567112
	.word	-1574726124
	.word	-1175950056
	.word	-1132342475
	.word	1011083465
	.word	-1673492909
	.word	850656031
	.word	583386393
	.word	212851983
	.word	-1689542295
	.type	d6, @object
	.size	d6, 64
d6:
	.word	940074087
	.word	723894179
	.word	-397073940
	.word	1972298832
	.word	-698768030
	.word	-943198685
	.word	892800651
	.word	1264835845
	.word	1431049427
	.word	1232388138
	.word	1478123776
	.word	-2128147487
	.word	-1960227789
	.word	990422513
	.word	-1436629985
	.word	-1830996
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1502602220
	.word	-1851200054
	.word	-1861824108
	.word	1429243016
	.word	1050040561
	.word	-1992808684
	.word	-2064697720
	.word	1591709932
	.word	1946918533
	.word	174128024
	.word	1067622919
	.word	-121081218
	.word	-980972908
	.word	997906915
	.word	-1152467993
	.word	623789091
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-684442870
	.word	-2138932677
	.word	1421589362
	.word	-2129822310
	.word	1209333019
	.word	-1895904725
	.word	1138945502
	.word	-964566206
	.word	-1452109813
	.word	-1271230974
	.word	-1526988567
	.word	-470010375
	.word	-475276175
	.word	753617580
	.word	-1023565997
	.word	916646529
	.type	d9, @object
	.size	d9, 64
d9:
	.word	1733219713
	.word	1886758336
	.word	-371497514
	.word	-148818323
	.word	1131805565
	.word	-2112317039
	.word	-945856940
	.word	1802204899
	.word	365029322
	.word	-1535489144
	.word	-744165219
	.word	-1109884637
	.word	-1556219415
	.word	654654685
	.word	946654614
	.word	-200337729
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-1945343071
	.word	883280434
	.word	-1970095020
	.word	613389675
	.word	1546802772
	.word	-1478157404
	.word	1458988470
	.word	1071799045
	.word	-583553693
	.word	896843598
	.word	1685597760
	.word	1771140045
	.word	-1042046196
	.word	2042178291
	.word	-1831222552
	.word	-798455774
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-254408685
	.word	623656881
	.word	-1856366710
	.word	-1727744782
	.word	1519566205
	.word	-926623904
	.word	-606749533
	.word	-1944652250
	.word	-1747281680
	.word	1370741988
	.word	-458384911
	.word	-645850508
	.word	-1051099262
	.word	-1159492841
	.word	770966557
	.word	-252148299
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1586474415
	.word	-1301748642
	.word	-861577845
	.word	-1623889076
	.word	709370844
	.word	-43170378
	.word	130465865
	.word	1961940538
	.word	1676893059
	.word	1338446902
	.word	658951992
	.word	-296618811
	.word	192122640
	.word	23950447
	.word	985064121
	.word	1101814133
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1281391397
	.word	340135344
	.word	-1005941916
	.word	251320275
	.word	-1777324233
	.word	-1716836805
	.word	1159656094
	.word	-1385652064
	.word	864485949
	.word	-1707212862
	.word	-1469299129
	.word	1095562763
	.word	2020500318
	.word	-558593175
	.word	1666328642
	.word	-1002107319
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1826884889
	.word	1518637519
	.word	1026632287
	.word	516556074
	.word	-835322233
	.word	1282515286
	.word	-2129469517
	.word	1344779345
	.word	-26077279
	.word	1111907617
	.word	1559774639
	.word	-453775210
	.word	-607612153
	.word	-1979464333
	.word	766530383
	.word	-1630849317
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1551749346
	.word	-1856809422
	.word	3050606
	.word	-1206704300
	.word	-230281134
	.word	997149157
	.word	527851046
	.word	-1501867721
	.word	-1412102053
	.word	1944673788
	.word	-955470324
	.word	-1186418749
	.word	1615732068
	.word	663479824
	.word	-1653560276
	.word	-1879731765
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-696691073
	.word	414594646
	.word	-1971465998
	.word	-549162994
	.word	555498459
	.word	1122417520
	.word	-2138839355
	.word	266201699
	.word	-830527867
	.word	630144354
	.word	-1537380785
	.word	989179127
	.word	1216881821
	.word	-152377319
	.word	-481731024
	.word	645374822
	.type	d17, @object
	.size	d17, 64
d17:
	.word	337163557
	.word	-1861276298
	.word	-984448109
	.word	-1694141380
	.word	1740046338
	.word	-1015549550
	.word	1823420672
	.word	1256641320
	.word	513988624
	.word	25642537
	.word	-1441937309
	.word	2107688758
	.word	-1261285969
	.word	-778637102
	.word	789670524
	.word	-541875422
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1485677162
	.word	-2039886534
	.word	1638156254
	.word	521520444
	.word	534281754
	.word	-1788717357
	.word	-2039293668
	.word	-834195240
	.word	-239678013
	.word	-258978255
	.word	-130356043
	.word	412108159
	.word	-1271031705
	.word	16743651
	.word	740408220
	.word	-349183099
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-1479583557
	.word	1277522334
	.word	-765321307
	.word	503557886
	.word	-571488779
	.word	-1401640919
	.word	-412499244
	.word	93967548
	.word	1746988408
	.word	-1042903939
	.word	2072937971
	.word	-652390942
	.word	-1646761653
	.word	861247277
	.word	1169901174
	.word	-467912464
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1572501846
	.word	-1979652491
	.word	427646883
	.word	1549411329
	.word	-1900620729
	.word	834748365
	.word	1882877586
	.word	-721784914
	.word	-1423631749
	.word	393288247
	.word	314274075
	.word	-597489607
	.word	716683112
	.word	1999207402
	.word	1888765573
	.word	-1934830215
	.type	d21, @object
	.size	d21, 64
d21:
	.word	736762965
	.word	1323004450
	.word	1651119282
	.word	-346464310
	.word	-1049138798
	.word	1746461396
	.word	-1148102508
	.word	1737845625
	.word	-120835314
	.word	1719526297
	.word	-1231959136
	.word	400408555
	.word	-316029905
	.word	1219906095
	.word	-340185842
	.word	1289372789
	.type	d22, @object
	.size	d22, 64
d22:
	.word	1708349972
	.word	1459010781
	.word	-355684694
	.word	-372635444
	.word	-1909894378
	.word	291745366
	.word	-320081858
	.word	388539833
	.word	214177817
	.word	-302274702
	.word	1200995532
	.word	-702186426
	.word	-1216781728
	.word	-1563962135
	.word	905632352
	.word	2114788319
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-1891544606
	.word	428187116
	.word	2051606368
	.word	-2072871563
	.word	473145891
	.word	1162943968
	.word	1158781382
	.word	384547197
	.word	-1055490442
	.word	675098553
	.word	-792726756
	.word	-421235724
	.word	1539979466
	.word	383528303
	.word	1741950740
	.word	-2143348186
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1880906133
	.word	1664549870
	.word	-1200117916
	.word	-286195751
	.word	-1099604866
	.word	-1721238729
	.word	-1495262178
	.word	842397359
	.word	1758422328
	.word	825566247
	.word	-403851924
	.word	159975847
	.word	967550105
	.word	-670736549
	.word	1813088504
	.word	1151535470
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1659351036
	.word	-898838627
	.word	1719997987
	.word	-1768924866
	.word	-800055099
	.word	-1696462530
	.word	-1099823568
	.word	443463497
	.word	2138121533
	.word	-1014000846
	.word	-1507414037
	.word	244779566
	.word	493515255
	.word	1090001301
	.word	-1759433011
	.word	-49036370
	.type	d26, @object
	.size	d26, 64
d26:
	.word	141354097
	.word	-779846149
	.word	67592673
	.word	-1253417614
	.word	163383613
	.word	1858099195
	.word	-1284214369
	.word	-1795739110
	.word	178486239
	.word	-1276571897
	.word	1678433279
	.word	177360806
	.word	802494759
	.word	-300079735
	.word	-14601638
	.word	-353290235
	.type	d27, @object
	.size	d27, 64
d27:
	.word	-739079594
	.word	850506599
	.word	2134060276
	.word	-756396097
	.word	-416529495
	.word	-850443239
	.word	53132206
	.word	1736937953
	.word	-787102763
	.word	505663689
	.word	1000326138
	.word	2033425192
	.word	-1226526130
	.word	713676195
	.word	1209326493
	.word	1581716496
	.type	d28, @object
	.size	d28, 64
d28:
	.word	922829216
	.word	-849910411
	.word	-853787967
	.word	183944817
	.word	-2077509259
	.word	-880514292
	.word	1413681083
	.word	1172356530
	.word	230030758
	.word	709846626
	.word	-1016493814
	.word	390105282
	.word	-521997986
	.word	-1199202191
	.word	1893709431
	.word	2025780643
	.type	d29, @object
	.size	d29, 64
d29:
	.word	-2006185478
	.word	-73094341
	.word	-1759636774
	.word	-222818747
	.word	-1711452569
	.word	-536786993
	.word	-872977606
	.word	638926606
	.word	1307566503
	.word	-2066092688
	.word	-276923259
	.word	1670342003
	.word	1494888416
	.word	-466394576
	.word	1786582544
	.word	348009403
	.type	d30, @object
	.size	d30, 64
d30:
	.word	-650371690
	.word	215776301
	.word	2038380036
	.word	226045521
	.word	1233213532
	.word	-1469468532
	.word	1219844116
	.word	-2069411369
	.word	-831221653
	.word	773638039
	.word	-1089309566
	.word	-2056360024
	.word	-388464965
	.word	921575549
	.word	1772982790
	.word	1455314508
	.type	d31, @object
	.size	d31, 64
d31:
	.word	-1473339725
	.word	639239368
	.word	145376199
	.word	-374190164
	.word	241411643
	.word	-1070460318
	.word	2058055991
	.word	-1352489413
	.word	-835518208
	.word	-1360188545
	.word	-127593029
	.word	-565279766
	.word	1278666521
	.word	1037861934
	.word	1570496473
	.word	1040443805
	.type	d32, @object
	.size	d32, 64
d32:
	.word	862394357
	.word	-1324070341
	.word	-2056839932
	.word	-1687979426
	.word	1903569889
	.word	1068938913
	.word	-290419437
	.word	316408212
	.word	1553051515
	.word	-1428780733
	.word	-352357930
	.word	-1645233790
	.word	583638577
	.word	774454190
	.word	-1142715466
	.word	-1093187770
	.type	d33, @object
	.size	d33, 64
d33:
	.word	-2144567097
	.word	731136713
	.word	877215973
	.word	-746387958
	.word	-1142553125
	.word	373714400
	.word	333107457
	.word	1196231811
	.word	1006102605
	.word	-1698521527
	.word	-8660255
	.word	2002598297
	.word	-114510579
	.word	542830246
	.word	-589103517
	.word	1691283938
	.type	d34, @object
	.size	d34, 64
d34:
	.word	-1643677560
	.word	414905370
	.word	1795777541
	.word	22063271
	.word	-586740707
	.word	957983971
	.word	-744691337
	.word	-1953374527
	.word	-394033626
	.word	1615312932
	.word	926111574
	.word	1515951180
	.word	849973384
	.word	-1837551081
	.word	1291508638
	.word	799707171
	.type	d35, @object
	.size	d35, 64
d35:
	.word	1480304469
	.word	1172720965
	.word	2023991092
	.word	898888050
	.word	-530445650
	.word	-1074558163
	.word	-816665894
	.word	1107507212
	.word	1472822131
	.word	1677534978
	.word	-1700622690
	.word	-634914628
	.word	191342863
	.word	-2082941696
	.word	-1696699286
	.word	732701859
	.type	d36, @object
	.size	d36, 64
d36:
	.word	-1745054225
	.word	-369024859
	.word	250870577
	.word	353414120
	.word	2018726831
	.word	-188356672
	.word	-854442917
	.word	972694429
	.word	-943553998
	.word	2078222721
	.word	-1682836818
	.word	601004033
	.word	-1831328603
	.word	2031642074
	.word	1930420755
	.word	-173648355
	.type	d37, @object
	.size	d37, 64
d37:
	.word	1673915050
	.word	-1297900095
	.word	-1877782331
	.word	-465313980
	.word	1365790902
	.word	-17162734
	.word	-1481220165
	.word	-1796476902
	.word	-2015378057
	.word	1058610117
	.word	1385983415
	.word	1554784333
	.word	2042017493
	.word	336924435
	.word	-1710484215
	.word	-915499595
	.type	d38, @object
	.size	d38, 64
d38:
	.word	-350326260
	.word	1635687742
	.word	-353210771
	.word	299049151
	.word	112497584
	.word	-1013131710
	.word	105673041
	.word	-2034381284
	.word	-51504854
	.word	1532514640
	.word	-1132961136
	.word	-1472500935
	.word	1252766922
	.word	509270678
	.word	-143629922
	.word	31920575
	.type	d39, @object
	.size	d39, 64
d39:
	.word	1553766996
	.word	291334408
	.word	-955121618
	.word	1253202010
	.word	-1300642672
	.word	-370542147
	.word	606258866
	.word	1547677812
	.word	955513824
	.word	-562560237
	.word	-1304287593
	.word	-662934393
	.word	-1498701493
	.word	-177342355
	.word	-1578022739
	.word	-1669454791
	.type	d40, @object
	.size	d40, 64
d40:
	.word	455897603
	.word	1831330278
	.word	-1612536497
	.word	1165072828
	.word	-1464978510
	.word	1267440633
	.word	-1997582542
	.word	1795938539
	.word	1364290661
	.word	-170619086
	.word	332325224
	.word	2139490275
	.word	2140595393
	.word	689555355
	.word	-611367234
	.word	180570881
	.type	d41, @object
	.size	d41, 64
d41:
	.word	-69104659
	.word	285068357
	.word	1803713896
	.word	884138140
	.word	958796149
	.word	895601693
	.word	-2097241489
	.word	1178517815
	.word	927348929
	.word	-2112710982
	.word	558778051
	.word	-97456208
	.word	-518885506
	.word	1868693897
	.word	-1527475953
	.word	-664769634
	.type	d42, @object
	.size	d42, 64
d42:
	.word	-1588900625
	.word	-1329257144
	.word	-185077361
	.word	1301933521
	.word	1635331935
	.word	-475074490
	.word	-197882520
	.word	1953296078
	.word	-382993396
	.word	-1223612765
	.word	930002856
	.word	-1180444927
	.word	1461456451
	.word	-1597610895
	.word	-1181750299
	.word	1750670061
	.type	d43, @object
	.size	d43, 64
d43:
	.word	1972268483
	.word	496531518
	.word	-1467321485
	.word	2103052051
	.word	668226371
	.word	-1014158401
	.word	-134676494
	.word	744815155
	.word	-331958517
	.word	-238707558
	.word	-1259921128
	.word	-1568946437
	.word	-1804395134
	.word	278510949
	.word	1367350798
	.word	-994419502
	.type	d44, @object
	.size	d44, 64
d44:
	.word	-781801783
	.word	1866833526
	.word	-1944297371
	.word	252601476
	.word	-1076386956
	.word	-669692147
	.word	1090504574
	.word	-944580696
	.word	-1358534115
	.word	-1684070853
	.word	-83921376
	.word	2045840019
	.word	-152327625
	.word	-714515129
	.word	-1785712189
	.word	635388296
	.type	d45, @object
	.size	d45, 64
d45:
	.word	1192541750
	.word	917066875
	.word	-1801488739
	.word	-887131387
	.word	1135104900
	.word	-715697774
	.word	-158008629
	.word	1207293086
	.word	736984174
	.word	-1367392767
	.word	273380389
	.word	923156792
	.word	471285400
	.word	-1939895624
	.word	-1331579589
	.word	875987933
	.type	d46, @object
	.size	d46, 64
d46:
	.word	1409454729
	.word	-192554444
	.word	1344085681
	.word	296837610
	.word	1489249890
	.word	476260629
	.word	1223752151
	.word	2109384913
	.word	-1849908829
	.word	1026909068
	.word	1621305901
	.word	-162869186
	.word	-1831960165
	.word	1013618336
	.word	1283270171
	.word	1873235584
	.type	d47, @object
	.size	d47, 64
d47:
	.word	-1163520192
	.word	-342980406
	.word	-1342673688
	.word	-632053673
	.word	1861981969
	.word	2017682676
	.word	-2112612649
	.word	3643021
	.word	1677352969
	.word	1598846470
	.word	-1057461651
	.word	-2013908544
	.word	-128302172
	.word	-2122203424
	.word	758374815
	.word	1115548016
	.type	d48, @object
	.size	d48, 64
d48:
	.word	-110145211
	.word	1697825422
	.word	-1762995024
	.word	-14669736
	.word	1992414927
	.word	1554466750
	.word	1157428953
	.word	-894708693
	.word	2009181086
	.word	1668528758
	.word	1054688433
	.word	-1905508722
	.word	-1614784437
	.word	596354999
	.word	468417790
	.word	1892519104
	.type	d49, @object
	.size	d49, 64
d49:
	.word	-1060080455
	.word	-768766125
	.word	-825187568
	.word	-910231656
	.word	1175052752
	.word	420521885
	.word	-1958724431
	.word	830811913
	.word	-1137314283
	.word	817106501
	.word	-429508408
	.word	-150334800
	.word	303346
	.word	-399728165
	.word	1781892772
	.word	273836312
	.type	d50, @object
	.size	d50, 64
d50:
	.word	-1079170903
	.word	-1245312190
	.word	1886025675
	.word	849635420
	.word	1766262428
	.word	964568697
	.word	-1671143763
	.word	1247100973
	.word	412489872
	.word	361184218
	.word	-1599978616
	.word	1691790676
	.word	-1275570730
	.word	860456736
	.word	938246411
	.word	-1292573279
	.type	d51, @object
	.size	d51, 64
d51:
	.word	-2051482919
	.word	-1623243058
	.word	77142299
	.word	78296662
	.word	456004500
	.word	-478396222
	.word	2135481733
	.word	-1990411580
	.word	242165085
	.word	-1810694865
	.word	1987218973
	.word	1349161525
	.word	-2010295205
	.word	-270015318
	.word	867864526
	.word	689336042
	.type	d52, @object
	.size	d52, 64
d52:
	.word	-661376989
	.word	92119855
	.word	-1045248780
	.word	-1947748638
	.word	1537798826
	.word	1827236423
	.word	-1750668010
	.word	79700291
	.word	-140425557
	.word	1466779191
	.word	-659526662
	.word	-1631216885
	.word	-434564766
	.word	19165196
	.word	991396958
	.word	722582205
	.type	d53, @object
	.size	d53, 64
d53:
	.word	-646844053
	.word	-48021494
	.word	255211335
	.word	-194788569
	.word	-1701161195
	.word	-1696866258
	.word	-469387301
	.word	-348111159
	.word	-1023709976
	.word	-1493361084
	.word	638842851
	.word	227355724
	.word	2074969439
	.word	-1244650590
	.word	-393637810
	.word	1209528595
	.type	d54, @object
	.size	d54, 64
d54:
	.word	58896428
	.word	760550646
	.word	-1855053156
	.word	-286959152
	.word	-321193265
	.word	-341325725
	.word	217989067
	.word	-1287811711
	.word	-1363568897
	.word	-1464497078
	.word	-1455670873
	.word	-559730462
	.word	31406409
	.word	609809717
	.word	-1719255119
	.word	503693404
	.type	d55, @object
	.size	d55, 64
d55:
	.word	487144235
	.word	-594508017
	.word	1636037303
	.word	-1412614559
	.word	1410128093
	.word	-1587890708
	.word	-171666366
	.word	1380585706
	.word	-794191258
	.word	-967601759
	.word	833865784
	.word	242163732
	.word	-249529042
	.word	1149424705
	.word	-1462947150
	.word	1610212700
	.type	d56, @object
	.size	d56, 64
d56:
	.word	91943637
	.word	973286232
	.word	-606609587
	.word	-705932872
	.word	2107082619
	.word	1333420729
	.word	-437701108
	.word	-1935271948
	.word	-1141025418
	.word	-559571979
	.word	1750353190
	.word	-1775697400
	.word	437215871
	.word	861781809
	.word	926210570
	.word	2045442578
	.type	d57, @object
	.size	d57, 64
d57:
	.word	1147622976
	.word	1437951929
	.word	-339228874
	.word	-153690710
	.word	1380370309
	.word	1320076275
	.word	585752859
	.word	-850285060
	.word	-1722289142
	.word	238134301
	.word	-1509992335
	.word	1409817520
	.word	-661993234
	.word	-1066068929
	.word	-1803508949
	.word	1569919511
	.type	d58, @object
	.size	d58, 64
d58:
	.word	-100781129
	.word	2125576277
	.word	-708115208
	.word	-481267069
	.word	918901189
	.word	-1747723631
	.word	1545157477
	.word	972268869
	.word	-1554772007
	.word	-519490622
	.word	-1148130949
	.word	494049687
	.word	-1749255802
	.word	-272720644
	.word	-191204110
	.word	1010267861
	.type	d59, @object
	.size	d59, 64
d59:
	.word	410259770
	.word	-1634322507
	.word	1898916095
	.word	1511026507
	.word	2080065272
	.word	1571851729
	.word	-866930985
	.word	936455946
	.word	-225603759
	.word	-747371479
	.word	-1363030966
	.word	-1230896682
	.word	-1980527374
	.word	1814261359
	.word	-433841447
	.word	-258682266
	.type	d60, @object
	.size	d60, 64
d60:
	.word	1469540736
	.word	1427538498
	.word	1377351825
	.word	188905598
	.word	-2016440817
	.word	466201468
	.word	-1799288399
	.word	-1390238324
	.word	1664010821
	.word	-813094389
	.word	763061487
	.word	-737462724
	.word	892049475
	.word	-1848627000
	.word	-119043852
	.word	-1340037671
	.type	d61, @object
	.size	d61, 64
d61:
	.word	632527974
	.word	724521347
	.word	381641753
	.word	1208509420
	.word	-69969829
	.word	-1170289381
	.word	-382986952
	.word	496750173
	.word	-568491419
	.word	-1964201411
	.word	-1194747684
	.word	817261516
	.word	-812533731
	.word	-1016098354
	.word	1895144238
	.word	-818860370
	.type	d62, @object
	.size	d62, 64
d62:
	.word	-2133334150
	.word	134139420
	.word	-161937596
	.word	-502253180
	.word	-1137014049
	.word	-1590149755
	.word	-1315507114
	.word	109363463
	.word	-917288751
	.word	-439319422
	.word	172303679
	.word	-2069197736
	.word	1404846944
	.word	-25120033
	.word	1105836091
	.word	-2073948701
	.type	d63, @object
	.size	d63, 64
d63:
	.word	1992447924
	.word	16324495
	.word	-1919096602
	.word	-804436746
	.word	1936527412
	.word	902950531
	.word	-230041155
	.word	-516177392
	.word	-60831950
	.word	2029110230
	.word	821374654
	.word	-1984305274
	.word	-1853942957
	.word	-706456161
	.word	537882523
	.word	-19860378
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4100
ct_out:
	.zero	4100
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
