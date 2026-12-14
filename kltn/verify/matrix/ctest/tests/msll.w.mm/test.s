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
	msll.w.mm acc0, acc1, acc2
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
	msll.w.mm acc3, acc2, acc0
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
	msll.w.mm acc3, acc1, acc2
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
	msll.w.mm acc0, acc1, acc2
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
	msll.w.mm acc1, acc1, acc2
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
	msll.w.mm acc2, acc2, acc2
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
	msll.w.mm acc1, acc0, acc3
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
	msll.w.mm acc0, acc1, acc2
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
	msll.w.mm acc1, acc3, acc0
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
	.word 0x97d3122b  # msll.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	-1387022775
	.word	-2004968210
	.word	587760789
	.word	-122475450
	.word	1891840481
	.word	584072447
	.word	1716249878
	.word	-992546708
	.word	-1900626310
	.word	-470691878
	.word	-979624092
	.word	-2124017217
	.word	-2062405928
	.word	471588534
	.word	-398135124
	.word	1580817038
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-2144204634
	.word	-450296287
	.word	895222437
	.word	-1556801846
	.word	1780553956
	.word	-1558727756
	.word	-1151975287
	.word	1802228131
	.word	1643944264
	.word	218259510
	.word	-1022678447
	.word	772719389
	.word	-582779809
	.word	1167805676
	.word	-1970596746
	.word	212178114
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1349086512
	.word	-1390302475
	.word	-1303798569
	.word	615918427
	.word	636487860
	.word	-2100772899
	.word	-877314550
	.word	1460424561
	.word	953006665
	.word	-939254612
	.word	-857345002
	.word	742876231
	.word	532784031
	.word	1101638845
	.word	-1076675188
	.word	-1942499082
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-2147483648
	.word	305419896
	.word	-1
	.word	2147483647
	.word	-252645136
	.word	1
	.word	65535
	.word	-65536
	.word	-2147483647
	.word	-559038737
	.word	256
	.word	1073741824
	.word	-1073741824
	.word	252645135
	.word	3
	.word	-2023406815
	.type	d4, @object
	.size	d4, 64
d4:
	.word	0
	.word	1
	.word	2
	.word	3
	.word	4
	.word	5
	.word	8
	.word	16
	.word	31
	.word	1
	.word	7
	.word	12
	.word	3
	.word	30
	.word	0
	.word	15
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1574448756
	.word	1916293381
	.word	997152638
	.word	-498955183
	.word	-163024141
	.word	1458693346
	.word	1170924430
	.word	-1575286771
	.word	-780034169
	.word	122262615
	.word	-1154625588
	.word	1665441911
	.word	202740455
	.word	-696432186
	.word	296511642
	.word	-166439436
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1471813791
	.word	-1181490595
	.word	905213562
	.word	710959946
	.word	-212116639
	.word	317864992
	.word	-378078600
	.word	1148726720
	.word	-64953755
	.word	-1652660299
	.word	-298542392
	.word	1448486197
	.word	1140765914
	.word	1614341833
	.word	-1069824041
	.word	124240624
	.type	d7, @object
	.size	d7, 64
d7:
	.word	935407161
	.word	-1724105507
	.word	1931911032
	.word	1720104062
	.word	1373600079
	.word	-1672329568
	.word	-1030015826
	.word	1206889045
	.word	427905852
	.word	-144156336
	.word	2108859309
	.word	-598975548
	.word	-1252973541
	.word	-496620478
	.word	-2121274132
	.word	-1260213040
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-1
	.word	2147483647
	.word	-2147483647
	.word	305419896
	.word	1
	.word	-1
	.word	-2147483648
	.word	-1515870811
	.word	2147483647
	.word	-1
	.word	1
	.word	-889275714
	.type	d9, @object
	.size	d9, 64
d9:
	.word	0
	.word	31
	.word	32
	.word	33
	.word	63
	.word	-1
	.word	-2147483648
	.word	2147483617
	.word	1
	.word	16
	.word	31
	.word	0
	.word	32
	.word	63
	.word	-32
	.word	5
	.type	d10, @object
	.size	d10, 64
d10:
	.word	1041382928
	.word	1150418228
	.word	1448293777
	.word	-2116911536
	.word	-1801159353
	.word	955568029
	.word	673712630
	.word	-1506309197
	.word	-1412757615
	.word	-453542161
	.word	718754981
	.word	-220773319
	.word	1753071080
	.word	1946756297
	.word	-1048639418
	.word	-337979935
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1296674867
	.word	471982213
	.word	619511848
	.word	2025162961
	.word	-13461234
	.word	-610132068
	.word	-2214888
	.word	1413279418
	.word	-427303745
	.word	1817597994
	.word	889289220
	.word	-10398090
	.word	202003035
	.word	-1041669344
	.word	2056896998
	.word	-352004097
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1974559533
	.word	566146170
	.word	1172511121
	.word	727826470
	.word	1060054238
	.word	1662186607
	.word	196665759
	.word	1117479092
	.word	1230972246
	.word	1110357785
	.word	-150058702
	.word	-2080495165
	.word	1724492565
	.word	2033509423
	.word	-1525182350
	.word	2008601622
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1219884254
	.word	-169280030
	.word	-408176686
	.word	305116892
	.word	-350768364
	.word	-1873721501
	.word	1821494889
	.word	-1844296971
	.word	-1535236059
	.word	-35809468
	.word	444238810
	.word	850190106
	.word	1835277539
	.word	1487667869
	.word	-412923639
	.word	1731653033
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1983344736
	.word	-1664666914
	.word	-1081705923
	.word	694197652
	.word	1432064090
	.word	1187013122
	.word	-188869618
	.word	-1521965825
	.word	-13852932
	.word	-1447959666
	.word	102684030
	.word	-2116996655
	.word	-154613690
	.word	-419547743
	.word	-652024215
	.word	1605406039
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-672629442
	.word	2144560145
	.word	-991339466
	.word	-580237809
	.word	-1375872316
	.word	-1010417517
	.word	787342376
	.word	-1896218382
	.word	-918979341
	.word	1146783478
	.word	-526841444
	.word	987609673
	.word	-1941052324
	.word	1491610472
	.word	1922339612
	.word	-80280977
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1822102178
	.word	438982810
	.word	774924646
	.word	1715985859
	.word	923041682
	.word	-128311478
	.word	195245833
	.word	-1083992898
	.word	1564131113
	.word	1751413766
	.word	-1861473617
	.word	1286045429
	.word	1784810210
	.word	911002901
	.word	218755034
	.word	1834272747
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-911880141
	.word	-1200976401
	.word	526083635
	.word	288518336
	.word	1420021449
	.word	2123238125
	.word	217759895
	.word	1360373441
	.word	-2014433261
	.word	-926084737
	.word	518552470
	.word	2081990983
	.word	40462886
	.word	-1832119499
	.word	-1597101468
	.word	1160893814
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1113432430
	.word	-1538282958
	.word	769953822
	.word	-742852695
	.word	-602302526
	.word	1622411592
	.word	-1204302360
	.word	-1964143873
	.word	-1248089334
	.word	1585194029
	.word	-129865809
	.word	-1466478817
	.word	-1727546272
	.word	-548296077
	.word	1768973991
	.word	-1161657138
	.type	d19, @object
	.size	d19, 64
d19:
	.word	426623956
	.word	-1442152588
	.word	-1957147148
	.word	-1518349289
	.word	1037237553
	.word	169842828
	.word	-943589418
	.word	-1775907479
	.word	-108787191
	.word	-370725423
	.word	-395772230
	.word	-705112742
	.word	803752234
	.word	323202518
	.word	-1658862376
	.word	-1948580943
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-61932281
	.word	-922500383
	.word	92825114
	.word	-468510692
	.word	-1354630028
	.word	921163894
	.word	1244757572
	.word	-446539026
	.word	-1478697387
	.word	1009586022
	.word	1662305844
	.word	-903635059
	.word	1048435538
	.word	-1147849712
	.word	-2112657094
	.word	2104463981
	.type	d21, @object
	.size	d21, 64
d21:
	.word	2133091736
	.word	-755980122
	.word	-842436111
	.word	357883065
	.word	341318572
	.word	576342559
	.word	952982269
	.word	505086674
	.word	-644899838
	.word	-1989380376
	.word	-1761556537
	.word	1238795079
	.word	-587484932
	.word	112949924
	.word	1784982024
	.word	-1585284668
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
