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
# 59 "test.c" 1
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
# 64 "test.c" 1
	msettilemi 4
# 0 "" 2
# 66 "test.c" 1
	msettileni 4
# 0 "" 2
# 68 "test.c" 1
	msettileki 4
# 0 "" 2
# 70 "test.c" 1
	madd.w.mv.i acc0, acc1, acc2, 0  # madd.w.mv.i acc0, acc1, acc2[0]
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
# 75 "test.c" 1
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
# 79 "test.c" 1
	msettilemi 4
# 0 "" 2
# 81 "test.c" 1
	msettileni 4
# 0 "" 2
# 83 "test.c" 1
	msettileki 4
# 0 "" 2
# 85 "test.c" 1
	madd.w.mv.i acc3, acc2, acc0, 2  # madd.w.mv.i acc3, acc2, acc0[2]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s5)
 #APP
# 90 "test.c" 1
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
# 95 "test.c" 1
	msettilemi 2
# 0 "" 2
# 97 "test.c" 1
	msettileni 3
# 0 "" 2
# 99 "test.c" 1
	msettileki 4
# 0 "" 2
# 101 "test.c" 1
	madd.w.mv.i acc3, acc1, acc2, 3  # madd.w.mv.i acc3, acc1, acc2[3]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s5)
 #APP
# 106 "test.c" 1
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
# 110 "test.c" 1
	msettilemi 4
# 0 "" 2
# 112 "test.c" 1
	msettileni 4
# 0 "" 2
# 114 "test.c" 1
	msettileki 4
# 0 "" 2
# 116 "test.c" 1
	madd.w.mv.i acc0, acc1, acc2, 1  # madd.w.mv.i acc0, acc1, acc2[1]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s3,4
	call	ct_dump
	sw	s3,0(s5)
 #APP
# 121 "test.c" 1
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
# 125 "test.c" 1
	msettilemi 4
# 0 "" 2
# 127 "test.c" 1
	msettileni 4
# 0 "" 2
# 129 "test.c" 1
	msettileki 4
# 0 "" 2
# 131 "test.c" 1
	madd.w.mv.i acc0, acc1, acc2, 3  # madd.w.mv.i acc0, acc1, acc2[3]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s1,5
	call	ct_dump
	sw	s1,0(s5)
 #APP
# 136 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s1
	call	ct_set
	addi	a1,s0,832
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 140 "test.c" 1
	msettilemi 4
# 0 "" 2
# 142 "test.c" 1
	msettileni 4
# 0 "" 2
# 144 "test.c" 1
	msettileki 4
# 0 "" 2
# 146 "test.c" 1
	madd.w.mv.i acc1, acc1, acc2, 0  # madd.w.mv.i acc1, acc1, acc2[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s2,6
	call	ct_dump
	sw	s2,0(s5)
 #APP
# 151 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,896
	mv	a0,s1
	call	ct_set
	addi	a1,s0,960
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 155 "test.c" 1
	msettilemi 4
# 0 "" 2
# 157 "test.c" 1
	msettileni 4
# 0 "" 2
# 159 "test.c" 1
	msettileki 4
# 0 "" 2
# 161 "test.c" 1
	madd.w.mv.i acc2, acc1, acc2, 1  # madd.w.mv.i acc2, acc1, acc2[1]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s4,7
	call	ct_dump
	sw	s4,0(s5)
 #APP
# 166 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1024
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1152
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 171 "test.c" 1
	msettilemi 1
# 0 "" 2
# 173 "test.c" 1
	msettileni 1
# 0 "" 2
# 175 "test.c" 1
	msettileki 4
# 0 "" 2
# 177 "test.c" 1
	madd.w.mv.i acc1, acc0, acc3, 2  # madd.w.mv.i acc1, acc0, acc3[2]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s5)
 #APP
# 182 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1216
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1280
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 186 "test.c" 1
	msettilemi 0
# 0 "" 2
# 188 "test.c" 1
	msettileni 4
# 0 "" 2
# 190 "test.c" 1
	msettileki 4
# 0 "" 2
# 192 "test.c" 1
	madd.w.mv.i acc0, acc1, acc2, 0  # madd.w.mv.i acc0, acc1, acc2[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s5)
 #APP
# 197 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s4
	addi	a1,s0,1344
	call	ct_set
	mv	a0,s3
	addi	a1,s0,1408
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 201 "test.c" 1
	msettilemi 7
# 0 "" 2
# 203 "test.c" 1
	msettileni 9
# 0 "" 2
# 205 "test.c" 1
	msettileki 4
# 0 "" 2
# 207 "test.c" 1
	madd.w.mv.i acc1, acc3, acc0, 0  # madd.w.mv.i acc1, acc3, acc0[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s5)
 #APP
# 212 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1472
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1536
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 216 "test.c" 1
	msettilemi 4
# 0 "" 2
# 218 "test.c" 1
	msettileni 4
# 0 "" 2
# 220 "test.c" 1
	msettileki 4
# 0 "" 2
# 222 "test.c" 1
	.word 0x0453122b  # madd.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	li	a5,11
	sw	a5,0(s5)
 #APP
# 227 "test.c" 1
	# ---- CASE 12 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s1
	addi	a1,s0,1600
	call	ct_set
	addi	a1,s0,1664
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 231 "test.c" 1
	msettilemi 4
# 0 "" 2
# 233 "test.c" 1
	msettileni 4
# 0 "" 2
# 235 "test.c" 1
	msettileki 4
# 0 "" 2
# 237 "test.c" 1
	madd.w.mv.i acc0, acc1, acc2, 4  # madd.w.mv.i acc0, acc1, acc2[4]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5636)
	addi	a0,a0,%lo(ct_out+5636)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,12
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
	.word	-496436700
	.word	-1986999820
	.word	324523263
	.word	-118318625
	.word	-406059494
	.word	-1546208926
	.word	-75854663
	.word	1962076437
	.word	-873264224
	.word	-1882458626
	.word	713270087
	.word	660256968
	.word	796773856
	.word	1473169318
	.word	-66542233
	.word	-2091173173
	.type	d1, @object
	.size	d1, 64
d1:
	.word	247728132
	.word	444699285
	.word	1143120128
	.word	-775655763
	.word	50053004
	.word	2014919283
	.word	91049206
	.word	1758087157
	.word	1671740774
	.word	68243938
	.word	-1717510261
	.word	1099571900
	.word	-1325474138
	.word	1258419583
	.word	365323798
	.word	-33621022
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-8569155
	.word	124669956
	.word	2007728464
	.word	-752998494
	.word	354623919
	.word	27068272
	.word	-1616549311
	.word	1472654088
	.word	863364627
	.word	816893578
	.word	2121917001
	.word	-1874400088
	.word	228139969
	.word	-1244677986
	.word	-1696065878
	.word	526882221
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
	.word	1698682902
	.word	-350812522
	.word	-359471776
	.word	-569923708
	.word	1868960323
	.word	-1814454905
	.word	-125196264
	.word	2121021240
	.word	-1371499928
	.word	-1682574454
	.word	-949275700
	.word	-1966907539
	.word	-1558193271
	.word	-261311036
	.word	1963299703
	.word	-1629903664
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1390300566
	.word	-214907687
	.word	-1609579352
	.word	-748863277
	.word	-1505142829
	.word	-1280238058
	.word	-1847461660
	.word	1527752269
	.word	97709757
	.word	726193881
	.word	1286831219
	.word	1925670470
	.word	-1041472381
	.word	-858779509
	.word	304690076
	.word	2004810934
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1105197044
	.word	-836737677
	.word	861256309
	.word	-1144892763
	.word	-1361409136
	.word	-942041430
	.word	-1312053021
	.word	1772423277
	.word	-1890178898
	.word	-1069336582
	.word	-1705033918
	.word	685931883
	.word	-241676272
	.word	-1362490125
	.word	-510267078
	.word	-2091576289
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
	.type	d11, @object
	.size	d11, 64
d11:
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
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-2084360822
	.word	1440971805
	.word	-193429958
	.word	2027543138
	.word	1465234204
	.word	-577524865
	.word	-2090251724
	.word	1145858517
	.word	598106563
	.word	-338368997
	.word	891418223
	.word	-900903395
	.word	-873128683
	.word	823240321
	.word	-1099301310
	.word	-1514870658
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1872822078
	.word	-844606023
	.word	-1893671854
	.word	1709425420
	.word	-1163858981
	.word	1722170570
	.word	-1180643061
	.word	853535361
	.word	-1355168121
	.word	1848671261
	.word	299475297
	.word	-2122510265
	.word	-1237412082
	.word	-1442628186
	.word	-1444449340
	.word	-341690594
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1078214757
	.word	2045496538
	.word	-1860065709
	.word	1998778595
	.word	7699270
	.word	2002077858
	.word	1606075123
	.word	46465209
	.word	-202199028
	.word	1401716970
	.word	-1675142561
	.word	1187732701
	.word	-1532349710
	.word	-1488741259
	.word	-2017965149
	.word	-1771349434
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-661628005
	.word	2084094859
	.word	1509132031
	.word	-2089052932
	.word	-1641379112
	.word	-1958802249
	.word	-1545514671
	.word	-1056739385
	.word	-2128639767
	.word	1263129063
	.word	-1731561505
	.word	1271580543
	.word	-661333301
	.word	-2069577990
	.word	-365524810
	.word	1688413320
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1174075512
	.word	-1668441497
	.word	-605312306
	.word	-1314166644
	.word	-894980225
	.word	-750673868
	.word	1383811806
	.word	-628681344
	.word	2005921681
	.word	1950409872
	.word	-912903707
	.word	-183902515
	.word	-683006333
	.word	-1315467693
	.word	48434968
	.word	396462029
	.type	d17, @object
	.size	d17, 64
d17:
	.word	471076122
	.word	-1474527202
	.word	-1628497322
	.word	-2073847668
	.word	-1718395462
	.word	1877273695
	.word	1291885955
	.word	-1069362582
	.word	-517397803
	.word	383675036
	.word	1479566396
	.word	-71847602
	.word	-222161331
	.word	505290686
	.word	2051308614
	.word	-63682628
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-243888458
	.word	-1495492327
	.word	1163452150
	.word	477003951
	.word	-1203677770
	.word	1437177989
	.word	944019337
	.word	1440002939
	.word	-424111489
	.word	-1029701932
	.word	1734735353
	.word	1681175697
	.word	1960655661
	.word	299773525
	.word	-432576840
	.word	1629695841
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-1634628443
	.word	-834476005
	.word	912603682
	.word	-304061687
	.word	1470080878
	.word	-1202034234
	.word	-868169568
	.word	-975820560
	.word	1361003240
	.word	-1063696375
	.word	-762269560
	.word	-57639887
	.word	903401156
	.word	-301199223
	.word	-743552670
	.word	179189618
	.type	d20, @object
	.size	d20, 64
d20:
	.word	890397373
	.word	-1831943315
	.word	1003358163
	.word	-394875382
	.word	2090176840
	.word	85765025
	.word	1005833997
	.word	-305802657
	.word	2132933927
	.word	-2147255272
	.word	-1310100155
	.word	-633263021
	.word	2014209353
	.word	-1369069841
	.word	-1055081071
	.word	860968259
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1440622919
	.word	-1237601808
	.word	53861847
	.word	-1184708699
	.word	731408535
	.word	1290915245
	.word	2130407536
	.word	401348394
	.word	-987612923
	.word	-351711620
	.word	-1654829864
	.word	1631170904
	.word	843456728
	.word	1141328900
	.word	-663522801
	.word	630259426
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-432677843
	.word	-453415124
	.word	1907789385
	.word	-117535748
	.word	1951475029
	.word	1938442969
	.word	-613341764
	.word	-806103864
	.word	778404082
	.word	427405662
	.word	1230919556
	.word	862296295
	.word	2137744951
	.word	-125582696
	.word	28827135
	.word	-1822905491
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-1822081331
	.word	-2002424681
	.word	542480315
	.word	-832851709
	.word	-979477201
	.word	-323783110
	.word	1112003598
	.word	-1676765197
	.word	-211660488
	.word	1357928350
	.word	-1217156182
	.word	-1933130068
	.word	-1216778880
	.word	1088647173
	.word	-1366756274
	.word	-1195889878
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1780146014
	.word	797707425
	.word	-767292295
	.word	-327669280
	.word	1933680516
	.word	1654844716
	.word	-342054350
	.word	-1294978954
	.word	-107238529
	.word	788718446
	.word	-968996747
	.word	1538086969
	.word	1735780215
	.word	1673604359
	.word	-400736137
	.word	653390158
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-769086243
	.word	145450431
	.word	1549422189
	.word	-846643744
	.word	1957058385
	.word	-410112274
	.word	500215898
	.word	-414826519
	.word	-1483047979
	.word	-1474128032
	.word	1277564692
	.word	573303582
	.word	-736859762
	.word	-1775897915
	.word	-136167602
	.word	1819810502
	.type	d26, @object
	.size	d26, 64
d26:
	.word	478762203
	.word	1066683589
	.word	1365688111
	.word	-596359969
	.word	2136165141
	.word	-587178803
	.word	-1739372673
	.word	1470953460
	.word	-1829784854
	.word	699594857
	.word	1150077563
	.word	1041540833
	.word	-1133503679
	.word	-1897336125
	.word	-1645206676
	.word	-1391728369
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
