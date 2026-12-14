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
	msettilemi 4
# 0 "" 2
# 64 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x100, stride 16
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
	msettilemi 4
# 0 "" 2
# 80 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x200, stride 32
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
	msettilemi 3
# 0 "" 2
# 96 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x340, stride 24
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
	msettilemi 4
# 0 "" 2
# 112 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x400, stride 16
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
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x480, stride 16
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
	msettilemi 4
# 0 "" 2
# 144 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x500, stride 0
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
	msettilemi 4
# 0 "" 2
# 160 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x7C0, stride 16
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
	msettilemi 0
# 0 "" 2
# 176 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x100, stride 16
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
	msettilemi 4
# 0 "" 2
# 192 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x100, stride 16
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
	msettilemi 9
# 0 "" 2
# 208 "test.c" 1
	msettileni 2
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
	msae32 tr0, (t0), t1  # msae32 tr0, (t0), t1 - base +0x600, stride 16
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
	msettilemi 4
# 0 "" 2
# 224 "test.c" 1
	msettileni 2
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
	msae32 tr3, (t0), t1  # msae32 tr3, (t0), t1 - base +0x700, stride 20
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
	msettilemi 4
# 0 "" 2
# 240 "test.c" 1
	msettileni 2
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
	.word 0x0662842b  # msae32 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16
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
	.word	-482472214
	.word	-448031559
	.word	1485388214
	.word	-984833300
	.word	473062299
	.word	-1088845363
	.word	2030502856
	.word	1736979751
	.word	655859475
	.word	1763096769
	.word	986331221
	.word	2137534022
	.word	1332172738
	.word	-1366692
	.word	-690282902
	.word	898696579
	.type	d1, @object
	.size	d1, 64
d1:
	.word	9740731
	.word	1292602776
	.word	1441125201
	.word	61176285
	.word	1932242
	.word	-265932783
	.word	569026026
	.word	1700627958
	.word	1175610259
	.word	-1648623908
	.word	345512276
	.word	-1477607472
	.word	1173854434
	.word	1858045878
	.word	535160618
	.word	-231917996
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1385114964
	.word	-474171250
	.word	1490370014
	.word	-2099929347
	.word	1340154404
	.word	1877101708
	.word	360246656
	.word	96533482
	.word	685946058
	.word	-91881036
	.word	-1860926443
	.word	-2123822741
	.word	-1507956213
	.word	-1576868311
	.word	-1015286458
	.word	1171148433
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-758551292
	.word	-953795295
	.word	-877496402
	.word	1681601814
	.word	1384073979
	.word	-1166397706
	.word	200607601
	.word	-1558478536
	.word	525896698
	.word	-871229232
	.word	2059276507
	.word	1971548229
	.word	754333159
	.word	1057971417
	.word	831741205
	.word	-371062082
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-673395012
	.word	-30626752
	.word	-1442360253
	.word	-1201628559
	.word	-1247328587
	.word	-246314028
	.word	-1521815194
	.word	-1962000208
	.word	1950529307
	.word	-439608195
	.word	1870955169
	.word	1083824991
	.word	-1383492107
	.word	-2127232454
	.word	2013821147
	.word	-244550446
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1252015773
	.word	1597162958
	.word	828881923
	.word	1419962395
	.word	887576908
	.word	-602484776
	.word	-1736407352
	.word	-900163262
	.word	-482902252
	.word	1970918868
	.word	-422517592
	.word	1033009281
	.word	-969378026
	.word	-1614818281
	.word	-1298448285
	.word	513419289
	.type	d6, @object
	.size	d6, 64
d6:
	.word	146144180
	.word	434418564
	.word	1398554142
	.word	1563648101
	.word	829881550
	.word	-1261481697
	.word	1646499408
	.word	-694362545
	.word	1322144758
	.word	788714307
	.word	-499913422
	.word	1639288167
	.word	83674817
	.word	427834567
	.word	-1665939370
	.word	1128093412
	.type	d7, @object
	.size	d7, 64
d7:
	.word	119185763
	.word	-921896472
	.word	1500453426
	.word	1675593873
	.word	2081952504
	.word	497872684
	.word	680479654
	.word	1992454235
	.word	-569734416
	.word	117047886
	.word	932190838
	.word	1228052738
	.word	-347736536
	.word	1151846738
	.word	1612903876
	.word	-2128884735
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-446087815
	.word	-1544059332
	.word	-1042112460
	.word	-560145420
	.word	1317148336
	.word	754798238
	.word	-690678888
	.word	-1489285040
	.word	780980559
	.word	960178039
	.word	2109880357
	.word	1919455613
	.word	2047104186
	.word	1088980447
	.word	1065182984
	.word	-1646980007
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-800468493
	.word	2056402727
	.word	-1093605355
	.word	-552925554
	.word	-390468477
	.word	1854993782
	.word	-54490870
	.word	178195217
	.word	1995052697
	.word	1251369377
	.word	1934797248
	.word	-929649060
	.word	-1990361134
	.word	-2074237924
	.word	659084144
	.word	-135114208
	.type	d10, @object
	.size	d10, 64
d10:
	.word	213847179
	.word	-110288286
	.word	-843457197
	.word	-1520158209
	.word	1754979817
	.word	-538603130
	.word	1632963656
	.word	-493606626
	.word	-2017247095
	.word	1753776551
	.word	1330870330
	.word	-385065123
	.word	556483070
	.word	1360472213
	.word	-32356571
	.word	-2128915827
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1677647808
	.word	1313391662
	.word	969174650
	.word	721942186
	.word	1286140612
	.word	-636168438
	.word	917068717
	.word	1939577495
	.word	803766766
	.word	-1001458249
	.word	-146799696
	.word	-1068581776
	.word	602284592
	.word	-1712365193
	.word	-1948487140
	.word	1961796221
	.type	d12, @object
	.size	d12, 64
d12:
	.word	527638358
	.word	-852506189
	.word	-963807064
	.word	-524899172
	.word	-354573687
	.word	925399199
	.word	949761096
	.word	1906349989
	.word	1007036057
	.word	484612916
	.word	-1715724266
	.word	-1422098664
	.word	-1330278114
	.word	-1514712526
	.word	970664402
	.word	-214965538
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1323562843
	.word	1863501035
	.word	-1489533321
	.word	-1459701002
	.word	1738570939
	.word	-718204490
	.word	1061674300
	.word	-1407322556
	.word	1301363527
	.word	-1968376285
	.word	-1762255720
	.word	-1755039265
	.word	-1150036692
	.word	877133425
	.word	-1277502903
	.word	2054247521
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1945834527
	.word	-452234822
	.word	1697129470
	.word	-760083835
	.word	-161155296
	.word	-440793006
	.word	1293477987
	.word	1632957443
	.word	-290558032
	.word	-922063887
	.word	440379283
	.word	-1698368498
	.word	518389861
	.word	1609185748
	.word	1005421341
	.word	-666714087
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1224746181
	.word	-219430281
	.word	672581263
	.word	1256148685
	.word	-9589021
	.word	1023794374
	.word	-249685792
	.word	1894250586
	.word	272918319
	.word	1465519847
	.word	292158522
	.word	-83163678
	.word	1381663686
	.word	-1929708540
	.word	-2098598960
	.word	338623329
	.type	d16, @object
	.size	d16, 64
d16:
	.word	2053809015
	.word	-2074551627
	.word	699445650
	.word	-117873782
	.word	-1988025082
	.word	-1228812689
	.word	147039642
	.word	580861248
	.word	1412332509
	.word	-971767379
	.word	-618809455
	.word	-1608674718
	.word	-1345684921
	.word	-753637288
	.word	-1207265762
	.word	1806026318
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1941793279
	.word	1268238178
	.word	-1581065905
	.word	-269536409
	.word	504768702
	.word	626934379
	.word	1869499433
	.word	2032187594
	.word	-222058833
	.word	2094334545
	.word	-836428381
	.word	1690039846
	.word	1704298638
	.word	-1330732318
	.word	-4536565
	.word	-1830452804
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-995963251
	.word	2146172819
	.word	-1257431366
	.word	-975002436
	.word	-1047789043
	.word	121514284
	.word	96442276
	.word	-1907268733
	.word	-1150148610
	.word	2028371821
	.word	1211551094
	.word	1536574811
	.word	-582570175
	.word	259501084
	.word	1854391768
	.word	-1667414858
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-1185821750
	.word	1969663532
	.word	1396712064
	.word	2046034260
	.word	-1388858266
	.word	76684615
	.word	336256679
	.word	1008730127
	.word	1953286938
	.word	300390657
	.word	1826942947
	.word	1515820013
	.word	864982430
	.word	959966358
	.word	343539235
	.word	1846938763
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-1401103338
	.word	2132934049
	.word	-1293954276
	.word	225969009
	.word	1933984223
	.word	-1174724994
	.word	1780642480
	.word	-128964586
	.word	-1791682981
	.word	-279785727
	.word	-1702331037
	.word	-1308173554
	.word	358158755
	.word	-1119229983
	.word	-1507410232
	.word	807304453
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-1518405147
	.word	-1249169563
	.word	1465003248
	.word	-1365397990
	.word	-1343849699
	.word	1458382853
	.word	1320867486
	.word	638904758
	.word	-1243371604
	.word	-190458576
	.word	1747195361
	.word	-1219430508
	.word	281634315
	.word	25567240
	.word	1908101402
	.word	-695396176
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-157528593
	.word	743823868
	.word	-213246523
	.word	-959806585
	.word	-1181768919
	.word	550696162
	.word	1933423774
	.word	-405496446
	.word	528208430
	.word	-1222068105
	.word	1542253666
	.word	-1509193274
	.word	1067482180
	.word	1752726701
	.word	343548163
	.word	-1184667203
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1978687150
	.word	-830179598
	.word	-2109334769
	.word	-1431014748
	.word	-1395077406
	.word	-676068487
	.word	-766797092
	.word	-1957612925
	.word	-1410682746
	.word	-367316817
	.word	-88437308
	.word	-1075403395
	.word	-1128958881
	.word	-1789012815
	.word	-697517307
	.word	-415257317
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 30724
ct_out:
	.zero	30724
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
