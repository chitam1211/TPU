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
	msra.w.mm acc0, acc1, acc2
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
	msra.w.mm acc3, acc2, acc0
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
	msra.w.mm acc3, acc1, acc2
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
	msra.w.mm acc0, acc1, acc2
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
	msra.w.mm acc1, acc1, acc2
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
	msra.w.mm acc2, acc2, acc2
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
	msra.w.mm acc1, acc0, acc3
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
	msra.w.mm acc0, acc1, acc2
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
	msra.w.mm acc1, acc3, acc0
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
	.word 0xa7d3122b  # msra.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	-508654734
	.word	510853690
	.word	569199567
	.word	792360206
	.word	113503647
	.word	-272967909
	.word	76524315
	.word	-1952930507
	.word	2012900501
	.word	1152050575
	.word	1632284862
	.word	990344058
	.word	-621716276
	.word	-1631028330
	.word	681748878
	.word	1744117447
	.type	d1, @object
	.size	d1, 64
d1:
	.word	127509396
	.word	-853054431
	.word	1463456472
	.word	-392069330
	.word	-407008079
	.word	1966789002
	.word	631582352
	.word	-1699466342
	.word	1133645632
	.word	-432227031
	.word	997780616
	.word	425918988
	.word	1490510918
	.word	1807190022
	.word	-1942494094
	.word	38666244
	.type	d2, @object
	.size	d2, 64
d2:
	.word	418844805
	.word	182619720
	.word	-1771820891
	.word	584579204
	.word	-1566024417
	.word	-1465742302
	.word	724679727
	.word	-374134127
	.word	1682075259
	.word	-316803013
	.word	376390119
	.word	1727866856
	.word	-1674781734
	.word	-1266774081
	.word	1306443269
	.word	-684881032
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
	.word	861068474
	.word	2068198113
	.word	-535427852
	.word	1198926706
	.word	-521146975
	.word	1184034112
	.word	797769880
	.word	-1574402364
	.word	1175656980
	.word	1241107779
	.word	-1609250460
	.word	1923090176
	.word	882970695
	.word	661399247
	.word	2031911274
	.word	-96923364
	.type	d6, @object
	.size	d6, 64
d6:
	.word	208328537
	.word	1941302278
	.word	-1582335844
	.word	741337529
	.word	1511378042
	.word	1419731655
	.word	155494362
	.word	-381578255
	.word	-2095312135
	.word	-936743209
	.word	334238548
	.word	34043601
	.word	-1198930241
	.word	-1365345488
	.word	-2107541228
	.word	582124930
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-708991115
	.word	-1420850496
	.word	-266044190
	.word	-497905307
	.word	-1761191982
	.word	789836664
	.word	354980802
	.word	-1796257596
	.word	1396716369
	.word	-1618454169
	.word	-1166845823
	.word	353190249
	.word	431801751
	.word	1813573857
	.word	1177208974
	.word	693634725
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
	.word	-972650749
	.word	-1680742201
	.word	1086248782
	.word	391737245
	.word	-1366620505
	.word	1938178459
	.word	1075038409
	.word	-635195647
	.word	1656904264
	.word	-1080035796
	.word	-1124522520
	.word	1230422745
	.word	458384528
	.word	-791521495
	.word	1218838026
	.word	-1287354851
	.type	d11, @object
	.size	d11, 64
d11:
	.word	968157496
	.word	874873359
	.word	918395045
	.word	-1341373286
	.word	1392611433
	.word	426515976
	.word	2115130953
	.word	-1789299226
	.word	172366515
	.word	1063731610
	.word	-1183964635
	.word	-1898632151
	.word	-745110095
	.word	1850586929
	.word	298225083
	.word	58342947
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-15811198
	.word	195673531
	.word	-322405547
	.word	1256425711
	.word	1346633085
	.word	1122043584
	.word	-1776459928
	.word	-306667200
	.word	553876085
	.word	1644636425
	.word	1431656391
	.word	1353467740
	.word	-1754439075
	.word	-1544774570
	.word	-1691301767
	.word	608980253
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1568303204
	.word	1985541229
	.word	-63828813
	.word	-653631523
	.word	-1219350994
	.word	-1751122738
	.word	-442465137
	.word	-1521004614
	.word	-224362016
	.word	-380162437
	.word	-1557531980
	.word	-842658521
	.word	1493897588
	.word	175183876
	.word	2043257259
	.word	123709122
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1131530939
	.word	522625853
	.word	293046937
	.word	-1249816727
	.word	699510313
	.word	-2002374181
	.word	1072414406
	.word	1989791063
	.word	1908256029
	.word	1724908793
	.word	-596450865
	.word	-1924221414
	.word	14694437
	.word	2037919957
	.word	-2121145464
	.word	-1829724263
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1145025317
	.word	-2039144425
	.word	878341496
	.word	-662487057
	.word	-48747072
	.word	309959272
	.word	2142479862
	.word	1460724250
	.word	-657697384
	.word	-2030179670
	.word	407021631
	.word	-1906393034
	.word	-638871925
	.word	1168391199
	.word	1702476413
	.word	934022306
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-2064700097
	.word	284971392
	.word	-869521094
	.word	1746506576
	.word	-910265440
	.word	430252712
	.word	-1254011724
	.word	-2097736811
	.word	915036473
	.word	-493905133
	.word	-1469022034
	.word	1102836981
	.word	-675260917
	.word	-423911123
	.word	-511062117
	.word	-1422145784
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1566171507
	.word	1743797112
	.word	-698877201
	.word	-2101714858
	.word	-281154975
	.word	1181826758
	.word	1778758257
	.word	1850571448
	.word	1592183227
	.word	-373191350
	.word	-720648199
	.word	1870100825
	.word	-1353275791
	.word	-96671009
	.word	-1393410164
	.word	-1475470028
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-64725143
	.word	-101982155
	.word	953505127
	.word	-640191981
	.word	707524962
	.word	1232685402
	.word	276720323
	.word	620054071
	.word	167932273
	.word	-1703604303
	.word	-830862157
	.word	-2086845045
	.word	-327691369
	.word	1105864157
	.word	-1218154943
	.word	-1396541728
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-924378545
	.word	974622288
	.word	1882171871
	.word	-801875065
	.word	-183902579
	.word	-1369517877
	.word	-1381085646
	.word	436896406
	.word	-660718487
	.word	-1116854977
	.word	1631436364
	.word	1631345485
	.word	1915771249
	.word	911567861
	.word	-2094685940
	.word	827269910
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1507261013
	.word	668424723
	.word	-1388391903
	.word	335967190
	.word	-1745761731
	.word	359960854
	.word	-212919551
	.word	989437329
	.word	-1788037578
	.word	-822375161
	.word	1725284883
	.word	1541451176
	.word	-471520045
	.word	1515123779
	.word	1531891650
	.word	1907314210
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1392949777
	.word	-759570924
	.word	797828648
	.word	-875046026
	.word	-1633636959
	.word	446196259
	.word	734871271
	.word	-734240598
	.word	791439051
	.word	2065601756
	.word	-1452938767
	.word	1759687754
	.word	287165364
	.word	-2064603166
	.word	-391264990
	.word	-1114232546
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
