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
# 135 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,3
	call	ct_set
	addi	a1,s0,128
	li	a0,1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 140 "test.c" 1
	msettilemi 4
# 0 "" 2
# 142 "test.c" 1
	msettileni 2
# 0 "" 2
# 144 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_src)
	addi	s3,s3,%lo(ct_src)
	addi	s5,s3,256
	mv	t0,s5
	li	t1,16
 #APP
# 146 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x100, stride 16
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
# 151 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,192
	call	ct_set
	addi	a1,s0,256
	li	a0,3
	call	ct_set
	addi	a1,s0,320
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 156 "test.c" 1
	msettilemi 4
# 0 "" 2
# 158 "test.c" 1
	msettileni 2
# 0 "" 2
# 160 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,32
	addi	t0,s3,512
 #APP
# 162 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x200, stride 32
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 167 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	li	a0,3
	call	ct_set
	addi	a1,s0,512
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 172 "test.c" 1
	msettilemi 3
# 0 "" 2
# 174 "test.c" 1
	msettileni 2
# 0 "" 2
# 176 "test.c" 1
	msettileki 8
# 0 "" 2
 #NO_APP
	li	t1,24
	addi	t0,s3,832
 #APP
# 178 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x340, stride 24
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s4,3
	call	ct_dump
	sw	s4,0(s1)
 #APP
# 183 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,576
	call	ct_set
	addi	a1,s0,640
	mv	a0,s4
	call	ct_set
	addi	a1,s0,704
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 188 "test.c" 1
	msettilemi 4
# 0 "" 2
# 190 "test.c" 1
	msettileni 2
# 0 "" 2
# 192 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1024
 #APP
# 194 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x400, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	call	ct_dump
	li	a5,4
	sw	a5,0(s1)
 #APP
# 199 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,768
	call	ct_set
	addi	a1,s0,832
	mv	a0,s4
	call	ct_set
	addi	a1,s0,896
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 204 "test.c" 1
	msettilemi 4
# 0 "" 2
# 206 "test.c" 1
	msettileni 2
# 0 "" 2
# 208 "test.c" 1
	msettileki 3
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1152
 #APP
# 210 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x480, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 215 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,960
	call	ct_set
	addi	a1,s0,1024
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 220 "test.c" 1
	msettilemi 4
# 0 "" 2
# 222 "test.c" 1
	msettileni 2
# 0 "" 2
# 224 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	addi	t0,s3,1280
 #APP
# 226 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x500, stride 0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 231 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1152
	call	ct_set
	addi	a1,s0,1216
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1280
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 236 "test.c" 1
	msettilemi 4
# 0 "" 2
# 238 "test.c" 1
	msettileni 2
# 0 "" 2
# 240 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1984
 #APP
# 242 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x7C0, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	call	ct_dump
	li	a5,7
	sw	a5,0(s1)
 #APP
# 247 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1344
	call	ct_set
	addi	a1,s0,1408
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1472
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 252 "test.c" 1
	msettilemi 0
# 0 "" 2
# 254 "test.c" 1
	msettileni 2
# 0 "" 2
# 256 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 258 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s1)
 #APP
# 263 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1536
	call	ct_set
	addi	a1,s0,1600
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1664
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 268 "test.c" 1
	msettilemi 4
# 0 "" 2
# 270 "test.c" 1
	msettileni 2
# 0 "" 2
# 272 "test.c" 1
	msettileki 0
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 274 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s1)
 #APP
# 279 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1728
	call	ct_set
	addi	a1,s0,1792
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1856
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 284 "test.c" 1
	msettilemi 9
# 0 "" 2
# 286 "test.c" 1
	msettileni 2
# 0 "" 2
# 288 "test.c" 1
	msettileki 20
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1536
 #APP
# 290 "test.c" 1
	mlae8 tr0, (t0), t1  # mlae8 tr0, (t0), t1 - base +0x600, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s1)
 #APP
# 295 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1920
	call	ct_set
	addi	a1,s0,1984
	mv	a0,s4
	lui	s0,%hi(.LANCHOR1)
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR1)
	mv	a0,s2
	addi	a1,s0,-2048
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 300 "test.c" 1
	msettilemi 4
# 0 "" 2
# 302 "test.c" 1
	msettileni 2
# 0 "" 2
# 304 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1792
 #APP
# 306 "test.c" 1
	mlae8 tr3, (t0), t1  # mlae8 tr3, (t0), t1 - base +0x700, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	li	a5,11
	sw	a5,0(s1)
 #APP
# 311 "test.c" 1
	# ---- CASE 12 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,-1984
	call	ct_set
	mv	a0,s4
	addi	a1,s0,-1920
	call	ct_set
	addi	a1,s0,-1856
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 316 "test.c" 1
	msettilemi 4
# 0 "" 2
# 318 "test.c" 1
	msettileni 2
# 0 "" 2
# 320 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 322 "test.c" 1
	.word 0x0462842b  # mlae8 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5636)
	addi	a0,a0,%lo(ct_out+5636)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,12
	sw	a5,0(s1)
	lw	s2,16(sp)
	lw	s1,20(sp)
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
	.set	.LANCHOR1,. + 4096
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-913057917
	.word	-194490398
	.word	-644425221
	.word	-1985209987
	.word	-1038125478
	.word	1226564024
	.word	421461807
	.word	28888343
	.word	-939811362
	.word	1866140357
	.word	-1451593408
	.word	1410271302
	.word	223673553
	.word	1130143871
	.word	-1068091490
	.word	-1377502637
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-726354614
	.word	-347713422
	.word	1196301188
	.word	-1858234099
	.word	-191890627
	.word	475823312
	.word	-1621770527
	.word	1933984523
	.word	-1494461532
	.word	974631081
	.word	-960532597
	.word	335543955
	.word	1967692893
	.word	1125834894
	.word	449794648
	.word	-83596443
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-567229560
	.word	-339792057
	.word	1883043780
	.word	798793659
	.word	1502035019
	.word	2126855716
	.word	988149368
	.word	-793605831
	.word	84906543
	.word	-1139491289
	.word	886059658
	.word	-365039178
	.word	694438816
	.word	1508074374
	.word	960891313
	.word	-2013440868
	.type	d3, @object
	.size	d3, 64
d3:
	.word	1842246779
	.word	-799479227
	.word	492831796
	.word	-940345977
	.word	-1388623898
	.word	-525977746
	.word	1054667477
	.word	15773029
	.word	952558152
	.word	309707738
	.word	-1732096071
	.word	-247506367
	.word	-95505940
	.word	84918035
	.word	-1284719224
	.word	647412615
	.type	d4, @object
	.size	d4, 64
d4:
	.word	791743065
	.word	570209607
	.word	1240605566
	.word	-830447475
	.word	860881428
	.word	-739943514
	.word	-1352412088
	.word	-1186735739
	.word	-1357190841
	.word	317790005
	.word	1763171096
	.word	2088669580
	.word	-82235988
	.word	845929616
	.word	-675729557
	.word	-1698510682
	.type	d5, @object
	.size	d5, 64
d5:
	.word	49751378
	.word	1546585505
	.word	621331713
	.word	-1840846094
	.word	-841289859
	.word	-1258435786
	.word	-1012441673
	.word	-450135268
	.word	711445763
	.word	1021580653
	.word	-1552403591
	.word	963556616
	.word	1572775239
	.word	-522613
	.word	792633340
	.word	425883154
	.type	d6, @object
	.size	d6, 64
d6:
	.word	411951556
	.word	-1980708872
	.word	-1585895991
	.word	-1934266590
	.word	1899957964
	.word	999079111
	.word	414164017
	.word	1358198004
	.word	-216399748
	.word	1958892378
	.word	678898856
	.word	-643602704
	.word	491160792
	.word	1822176247
	.word	-41575747
	.word	551190486
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-145387165
	.word	1426258275
	.word	-1344205878
	.word	-2143272143
	.word	-1684914153
	.word	734763742
	.word	689870463
	.word	-102963037
	.word	52081602
	.word	-1999053883
	.word	1732862189
	.word	-2057368231
	.word	290191468
	.word	-1190244251
	.word	-289936525
	.word	-229991100
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1173467746
	.word	-1487857334
	.word	639537973
	.word	803767001
	.word	-1598247478
	.word	631487677
	.word	-1810869168
	.word	227520919
	.word	-1343917878
	.word	-1342550198
	.word	-899156589
	.word	2104012639
	.word	-1274201169
	.word	-1082380064
	.word	-613291868
	.word	-1726857553
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-249865710
	.word	1894190182
	.word	92548911
	.word	-1746073678
	.word	851087225
	.word	1328302520
	.word	-443644077
	.word	891506135
	.word	-1107276843
	.word	-1992236250
	.word	-503407418
	.word	-1179529950
	.word	1998441635
	.word	29709064
	.word	-1070720067
	.word	-506763278
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-1518125103
	.word	496083536
	.word	-1903411540
	.word	10612102
	.word	70058966
	.word	441729394
	.word	-1395309451
	.word	1055356438
	.word	541251123
	.word	-567214769
	.word	-368520330
	.word	813820235
	.word	1666783278
	.word	1021724084
	.word	1684930865
	.word	-1727974837
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1595671458
	.word	465334800
	.word	-1248138038
	.word	-1666436322
	.word	-1250288308
	.word	153440445
	.word	1860502834
	.word	-1243850039
	.word	602846654
	.word	924748292
	.word	1932641840
	.word	-34405411
	.word	1518218415
	.word	-1673907842
	.word	1149913910
	.word	-258429702
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-812977295
	.word	484689082
	.word	1713632810
	.word	-1401191571
	.word	-1421401811
	.word	-1925602290
	.word	-371505541
	.word	-233865613
	.word	-996264451
	.word	1589294900
	.word	-2037791964
	.word	196582281
	.word	-1392495187
	.word	1805910007
	.word	-1091012568
	.word	-532382277
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1851681082
	.word	-211452679
	.word	1638851436
	.word	1585559100
	.word	-42633317
	.word	-413115033
	.word	622969516
	.word	-1989547117
	.word	-1430784570
	.word	-183009678
	.word	-2016946039
	.word	-735814127
	.word	-1098618816
	.word	513876464
	.word	-881276045
	.word	-590923089
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1568898531
	.word	1907776525
	.word	1273512473
	.word	-1936482329
	.word	-388369232
	.word	-120292642
	.word	-1991482706
	.word	-2056223107
	.word	982828515
	.word	-311096960
	.word	1434260844
	.word	192183221
	.word	253636146
	.word	-1483410661
	.word	50262888
	.word	354371900
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-59531198
	.word	-1511023141
	.word	1984490929
	.word	-369978545
	.word	-132944623
	.word	-2119804883
	.word	1061415233
	.word	343501007
	.word	459586172
	.word	84020851
	.word	1786924563
	.word	353885735
	.word	-594879264
	.word	-881159645
	.word	-1964391467
	.word	-221753903
	.type	d16, @object
	.size	d16, 64
d16:
	.word	373842201
	.word	293218585
	.word	1344050012
	.word	-358315555
	.word	-1978241194
	.word	-1521523591
	.word	-542346020
	.word	2045825633
	.word	1069467477
	.word	1737940414
	.word	-1064794783
	.word	-1345462852
	.word	1423097918
	.word	146398896
	.word	-483222777
	.word	-1570832286
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1150875042
	.word	1150544434
	.word	746592227
	.word	-1372614571
	.word	-1919132197
	.word	-391050551
	.word	-1862948328
	.word	521846
	.word	1458823713
	.word	1045121973
	.word	2045896367
	.word	-912689151
	.word	1841061754
	.word	166363974
	.word	-1170319130
	.word	-1401989145
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1215897133
	.word	-893050624
	.word	815762204
	.word	-1868372368
	.word	988099052
	.word	-1483416732
	.word	1146663267
	.word	-856636106
	.word	-2119136355
	.word	166613641
	.word	415326591
	.word	1884787208
	.word	1075311793
	.word	-561175061
	.word	1478317588
	.word	201555853
	.type	d19, @object
	.size	d19, 64
d19:
	.word	634778778
	.word	1081982770
	.word	1604904802
	.word	1925605322
	.word	1305850645
	.word	-350237248
	.word	658939414
	.word	-1474638213
	.word	-105941171
	.word	-294492171
	.word	-976744214
	.word	-1811411103
	.word	-406698256
	.word	-870176904
	.word	-1353276557
	.word	539637922
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-1420567008
	.word	987585524
	.word	288564475
	.word	1732713002
	.word	2070461329
	.word	-367445585
	.word	-2033056889
	.word	1404771082
	.word	-1463122006
	.word	-1139389033
	.word	-1856006299
	.word	1605754170
	.word	-776868803
	.word	2056592468
	.word	1304209406
	.word	1058619179
	.type	d21, @object
	.size	d21, 64
d21:
	.word	450842257
	.word	-981304946
	.word	-1729533811
	.word	1322908474
	.word	1036928887
	.word	220520495
	.word	-2073590595
	.word	-1056671123
	.word	2061505004
	.word	-873379042
	.word	-670008257
	.word	866740562
	.word	1116824021
	.word	-2130521672
	.word	-1068291614
	.word	1700548684
	.type	d22, @object
	.size	d22, 64
d22:
	.word	1043655456
	.word	1945609592
	.word	2093265418
	.word	-681935107
	.word	-273778383
	.word	-308631833
	.word	-1954838214
	.word	1213354871
	.word	817645281
	.word	1026588498
	.word	1843996768
	.word	1422736368
	.word	-765640165
	.word	-1683176832
	.word	367038507
	.word	-2100480159
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-1336798730
	.word	-2068544864
	.word	2032424526
	.word	184167130
	.word	-985752730
	.word	-1558226411
	.word	-414712352
	.word	1295461905
	.word	2109562299
	.word	821577911
	.word	1575835961
	.word	1430345726
	.word	-849758615
	.word	-1752019071
	.word	305550792
	.word	1155772633
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-418421529
	.word	-1620844263
	.word	-660600147
	.word	1230730891
	.word	-833825407
	.word	2112573062
	.word	-559036533
	.word	-521803037
	.word	-47310935
	.word	2019324015
	.word	-1270876925
	.word	243428024
	.word	1697461352
	.word	1227524329
	.word	-889314549
	.word	-731752456
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1231100390
	.word	-667201136
	.word	-224476431
	.word	1305555112
	.word	112134905
	.word	-1864148524
	.word	-25824830
	.word	575360528
	.word	-333489433
	.word	1171347882
	.word	-375367381
	.word	1308937623
	.word	-1213169764
	.word	-2087103259
	.word	-2075089378
	.word	1833635076
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-821044370
	.word	1010048580
	.word	402546727
	.word	-1629456537
	.word	190483289
	.word	-875388864
	.word	812707255
	.word	-1533363398
	.word	-407104331
	.word	-1461364931
	.word	-1678722386
	.word	1463686771
	.word	-1876194516
	.word	162593545
	.word	-1130940815
	.word	918141055
	.type	d27, @object
	.size	d27, 64
d27:
	.word	1791697947
	.word	-1072791940
	.word	428878616
	.word	1270073809
	.word	1320528045
	.word	-220464278
	.word	369176478
	.word	-1654511643
	.word	137794466
	.word	880428003
	.word	1659442817
	.word	-1806822688
	.word	-601976289
	.word	953922440
	.word	-1693929218
	.word	872702642
	.type	d28, @object
	.size	d28, 64
d28:
	.word	-133784184
	.word	-50104172
	.word	-515995944
	.word	969020073
	.word	-1738573005
	.word	-1335009368
	.word	-464403122
	.word	1895280285
	.word	1094319741
	.word	727065648
	.word	-940190510
	.word	1326549776
	.word	1063543538
	.word	1580413450
	.word	-1361197049
	.word	80449202
	.type	d29, @object
	.size	d29, 64
d29:
	.word	-1085260474
	.word	-770937119
	.word	510561652
	.word	-702542888
	.word	1857397119
	.word	-53796513
	.word	-1767354597
	.word	-625139590
	.word	243456667
	.word	1088173837
	.word	-1801746903
	.word	1429428698
	.word	-1620966529
	.word	1002980554
	.word	794522454
	.word	-1253033937
	.type	d30, @object
	.size	d30, 64
d30:
	.word	1735845854
	.word	1451380617
	.word	-1229899167
	.word	-1250051131
	.word	-1795821762
	.word	938032782
	.word	427654406
	.word	1004263759
	.word	811378656
	.word	1477706880
	.word	-1326452866
	.word	-1856125056
	.word	-1398639247
	.word	-2085951380
	.word	1180318167
	.word	1381790923
	.type	d31, @object
	.size	d31, 64
d31:
	.word	1138009368
	.word	-418242387
	.word	-1175078364
	.word	-1859375673
	.word	-1230385731
	.word	-786468508
	.word	1890057257
	.word	937330585
	.word	-147166548
	.word	1406079047
	.word	663818545
	.word	-784207544
	.word	-542738748
	.word	-374818431
	.word	-1792728729
	.word	-471278475
	.type	d32, @object
	.size	d32, 64
d32:
	.word	922890205
	.word	767357452
	.word	-703986026
	.word	250846989
	.word	-235895030
	.word	-1115179559
	.word	478625196
	.word	-2117285740
	.word	-218207518
	.word	-806377173
	.word	1878275039
	.word	428936283
	.word	1279968616
	.word	2108894114
	.word	-551735926
	.word	1502809622
	.type	d33, @object
	.size	d33, 64
d33:
	.word	317765329
	.word	593572658
	.word	-29537610
	.word	1406904983
	.word	572400075
	.word	-1195556007
	.word	-1445172238
	.word	951313803
	.word	-1822962925
	.word	1889733147
	.word	-263004783
	.word	-1863441489
	.word	-149265656
	.word	1772134560
	.word	-916344206
	.word	1005958922
	.type	d34, @object
	.size	d34, 64
d34:
	.word	1985178495
	.word	430069950
	.word	-1241007888
	.word	-55508779
	.word	-1969533816
	.word	-1915833
	.word	1827116996
	.word	631781382
	.word	-509944326
	.word	-895908163
	.word	-1515080724
	.word	-535343972
	.word	719178542
	.word	546291626
	.word	-607880321
	.word	-1413188866
	.type	d35, @object
	.size	d35, 64
d35:
	.word	-287175880
	.word	-818553039
	.word	726380243
	.word	-1272613320
	.word	-1218638128
	.word	-1581893074
	.word	1322033258
	.word	1480538693
	.word	1873575266
	.word	-743929035
	.word	1735441752
	.word	1527483598
	.word	-930219644
	.word	-706948106
	.word	1840474190
	.word	1983447705
	.type	ct_src, @object
	.size	ct_src, 2048
ct_src:
	.word	-535182492
	.word	-1429109675
	.word	-46031165
	.word	-1906688526
	.word	596959226
	.word	-141805132
	.word	19288874
	.word	-518715626
	.word	-1793513263
	.word	787846924
	.word	979238015
	.word	-1908812797
	.word	-1749201239
	.word	1976963550
	.word	-375650756
	.word	94188620
	.word	-482667284
	.word	354427713
	.word	1890099110
	.word	-626600262
	.word	960897951
	.word	-628104631
	.word	1841016113
	.word	-1085373026
	.word	-112681035
	.word	-200969146
	.word	1717073943
	.word	-1714195539
	.word	1224848197
	.word	2123430265
	.word	-1229811401
	.word	-1473406454
	.word	1941786183
	.word	-1577614081
	.word	-269365741
	.word	-174017305
	.word	1852036211
	.word	-1543199001
	.word	-1209905074
	.word	812504988
	.word	1749066907
	.word	-335559072
	.word	279236035
	.word	1972923193
	.word	102794287
	.word	-1682095930
	.word	386348071
	.word	-284371429
	.word	-850772495
	.word	446755317
	.word	-316581940
	.word	503316003
	.word	1233088250
	.word	1017837895
	.word	1687661160
	.word	-702639194
	.word	-1066948581
	.word	667741239
	.word	1079754050
	.word	1878289268
	.word	288329233
	.word	1259194042
	.word	1952967919
	.word	-616262105
	.word	1462417048
	.word	-785511776
	.word	1561200099
	.word	-1583325733
	.word	-482798401
	.word	1370780520
	.word	282627957
	.word	-2030686393
	.word	-378642520
	.word	-1843902376
	.word	2061964112
	.word	-1205155452
	.word	-694504736
	.word	-770283277
	.word	1944876786
	.word	1375311222
	.word	671000264
	.word	1728970569
	.word	243341572
	.word	-1694312729
	.word	-179855848
	.word	355329767
	.word	993065321
	.word	-1636875149
	.word	-832861997
	.word	1377136250
	.word	-1508375630
	.word	1686862001
	.word	-1440672153
	.word	2083535984
	.word	559502618
	.word	-590074765
	.word	441280792
	.word	-1535637519
	.word	1099129277
	.word	-1431814248
	.word	611825713
	.word	-149133098
	.word	-1962037359
	.word	98336818
	.word	-2082080851
	.word	1150889182
	.word	-631416641
	.word	816769999
	.word	1899409253
	.word	-652305418
	.word	1002121829
	.word	-1774707505
	.word	-2100126468
	.word	-453479500
	.word	-880670544
	.word	1719000429
	.word	1006673353
	.word	-2025249873
	.word	644198130
	.word	-1634084638
	.word	-340590316
	.word	1054189014
	.word	-273613163
	.word	594983899
	.word	-1931435462
	.word	-1704942236
	.word	2037030537
	.word	-371886767
	.word	539563125
	.word	-1238859545
	.word	-1183154022
	.word	1541725546
	.word	2019262381
	.word	-30433931
	.word	-600686421
	.word	1842977987
	.word	1746077338
	.word	-1356347508
	.word	1121901738
	.word	-83574509
	.word	-1531121337
	.word	835137214
	.word	-1596657899
	.word	1236183020
	.word	-1081424855
	.word	-1724691381
	.word	1189161459
	.word	-978325611
	.word	1738245141
	.word	-1752404459
	.word	61099832
	.word	-1174705367
	.word	-2075566468
	.word	-833008952
	.word	-969166423
	.word	762726768
	.word	-1100855713
	.word	2006236468
	.word	1370747436
	.word	-757369791
	.word	-1308781067
	.word	-1575087264
	.word	-1422245200
	.word	490543005
	.word	1570073801
	.word	-1272510634
	.word	1380874752
	.word	789824888
	.word	1101496023
	.word	882189840
	.word	-93786494
	.word	-1442313322
	.word	-829069927
	.word	-713686294
	.word	-2045336836
	.word	-966291003
	.word	481420074
	.word	1207498027
	.word	-1711889750
	.word	-150098589
	.word	2125189424
	.word	-37760331
	.word	1504244095
	.word	-1516398633
	.word	171915547
	.word	1788951028
	.word	-946180432
	.word	854381724
	.word	2105679448
	.word	-75363832
	.word	-1122862211
	.word	-1519102130
	.word	1227214228
	.word	221207186
	.word	2074205497
	.word	1564070753
	.word	364989259
	.word	2050806409
	.word	267998821
	.word	-1096327182
	.word	-588106288
	.word	1595925016
	.word	-1883270893
	.word	-1447548942
	.word	2110840469
	.word	975738019
	.word	-81628441
	.word	476541537
	.word	522814027
	.word	650351411
	.word	40931695
	.word	187619889
	.word	1964682988
	.word	1723781937
	.word	-616697184
	.word	1035397909
	.word	-1673945645
	.word	-601631774
	.word	544145675
	.word	-1153527381
	.word	641757144
	.word	-1701129533
	.word	94374368
	.word	-987753655
	.word	-773901633
	.word	776166255
	.word	1919546622
	.word	-1395357029
	.word	-570260107
	.word	348687727
	.word	1254868123
	.word	231444473
	.word	-1261031541
	.word	1029654822
	.word	-1454221198
	.word	-262967606
	.word	272568822
	.word	-258887775
	.word	1615153823
	.word	1960308055
	.word	1064085378
	.word	-1308945816
	.word	-147966724
	.word	-1084015599
	.word	-241541622
	.word	80651707
	.word	-126230421
	.word	1131640129
	.word	914122112
	.word	1486189331
	.word	-754025385
	.word	-1383873987
	.word	238295149
	.word	1145179488
	.word	-1067018406
	.word	-661566182
	.word	-869717916
	.word	-1163906542
	.word	244968031
	.word	513224046
	.word	2060890708
	.word	-143239134
	.word	-1876032205
	.word	1802350123
	.word	-988404672
	.word	-207606106
	.word	408013543
	.word	-203220143
	.word	-562560664
	.word	-346220458
	.word	784420489
	.word	-2091471664
	.word	-777275533
	.word	-1991448728
	.word	-23431718
	.word	-1315895044
	.word	-517220479
	.word	186631449
	.word	-870786719
	.word	-955088807
	.word	-1844246646
	.word	-2132337632
	.word	-1605496094
	.word	-1095488264
	.word	-1902340797
	.word	991895942
	.word	893475692
	.word	-398096209
	.word	1207807581
	.word	-1106870669
	.word	-2083623142
	.word	-1809560799
	.word	405950590
	.word	-1389781374
	.word	-141097627
	.word	1371392699
	.word	-12172559
	.word	1352860050
	.word	169548863
	.word	751253593
	.word	985757828
	.word	-1765032619
	.word	-1000573829
	.word	-437689044
	.word	-961845131
	.word	902015434
	.word	-1156119956
	.word	2063201335
	.word	943588740
	.word	-922865883
	.word	1708454360
	.word	-709026483
	.word	-957619461
	.word	-176851992
	.word	-857687893
	.word	569972538
	.word	-1408874547
	.word	2049620339
	.word	48256255
	.word	1175527781
	.word	-1292361259
	.word	1998879543
	.word	1704403108
	.word	-1300411360
	.word	998690374
	.word	1831251611
	.word	-1796774883
	.word	-156972225
	.word	580936671
	.word	1115589036
	.word	-879181242
	.word	-1129303718
	.word	979903673
	.word	-1195816592
	.word	-1819734788
	.word	746443222
	.word	315974914
	.word	-1070855750
	.word	-1175926629
	.word	-2131186498
	.word	-252147189
	.word	-997831767
	.word	-93706182
	.word	2045764954
	.word	64862505
	.word	849838488
	.word	1220261260
	.word	-1443641485
	.word	1034901852
	.word	-768312864
	.word	-1194379317
	.word	-1240481614
	.word	-128218243
	.word	-1322076281
	.word	-1347278316
	.word	2112291409
	.word	2122200081
	.word	-1180549107
	.word	-1278551556
	.word	-1224717353
	.word	29305084
	.word	-753865048
	.word	-616104556
	.word	1155487242
	.word	-502436891
	.word	-670592454
	.word	1069112043
	.word	-1823677819
	.word	-945121782
	.word	-1444606314
	.word	239228046
	.word	1077875905
	.word	463172421
	.word	-1507088638
	.word	-1279882080
	.word	-1468066876
	.word	-745182544
	.word	-1948272948
	.word	-31314323
	.word	1003563863
	.word	-1836189461
	.word	-1516471055
	.word	269999389
	.word	-349860780
	.word	271268903
	.word	2120761085
	.word	-141260366
	.word	-1046838739
	.word	51499732
	.word	-1206650347
	.word	-2004979233
	.word	1220090880
	.word	-1482485043
	.word	-1253604788
	.word	547687562
	.word	-1359202455
	.word	-1657593644
	.word	-449357109
	.word	-1082555715
	.word	-213447983
	.word	-613380357
	.word	-1751735884
	.word	672079383
	.word	-1111336927
	.word	2090917822
	.word	1450075271
	.word	133577082
	.word	-1991450134
	.word	105192693
	.word	1749739705
	.word	245258092
	.word	-55129873
	.word	-259336660
	.word	-955140908
	.word	-763104847
	.word	-298442561
	.word	1747919110
	.word	-39011022
	.word	1846842870
	.word	-1499731491
	.word	737502323
	.word	765756729
	.word	-1670257055
	.word	1101921412
	.word	1263453789
	.word	1280336790
	.word	-1032019868
	.word	2026433859
	.word	-1670157334
	.word	329597237
	.word	1288795413
	.word	1971905378
	.word	504273663
	.word	1592502814
	.word	-777132022
	.word	165875787
	.word	-884396600
	.word	-1876902958
	.word	-363272299
	.word	853570471
	.word	1289812837
	.word	-1672169364
	.word	19425033
	.word	-693756685
	.word	-1030987598
	.word	-412486452
	.word	1646930684
	.word	-473133998
	.word	-89824235
	.word	2001635377
	.word	-264698298
	.word	-251789978
	.word	-1942579677
	.word	-995758872
	.word	196758407
	.word	-111330578
	.word	1265627988
	.word	-462669098
	.word	1964036786
	.word	210859765
	.word	-763877956
	.word	-620826586
	.word	1477744355
	.word	1329505402
	.word	-299465276
	.word	440316182
	.word	-2069064713
	.word	1593829248
	.word	134270670
	.word	-293239541
	.word	-439394300
	.word	981078892
	.word	-60878443
	.word	-1757546227
	.word	-1806044309
	.word	-507430999
	.word	588216077
	.word	1289475369
	.word	244343924
	.word	1305770061
	.word	1650987277
	.word	-146310222
	.word	951106558
	.word	-699629462
	.word	-570028838
	.word	343700531
	.word	-64073022
	.word	406327425
	.word	810796942
	.word	1914523348
	.word	387194748
	.word	1792086273
	.word	-770669013
	.word	-2080465690
	.word	-166621174
	.word	1421256755
	.word	-1903900958
	.word	1331740831
	.word	1881096152
	.word	-654914501
	.word	-1691253530
	.word	1019556518
	.word	-719074965
	.word	-2071066656
	.word	1538697
	.word	303205556
	.word	-1735093512
	.word	561945874
	.word	185352569
	.word	-2096457011
	.word	-1418807590
	.word	568231660
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
