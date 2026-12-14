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
	msettileki 16
# 0 "" 2
 #NO_APP
	lui	s0,%hi(ct_out)
	addi	s0,s0,%lo(ct_out)
	addi	t0,s0,260
	li	t1,16
 #APP
# 68 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x100, stride 16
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
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,4096
	addi	t0,t0,-1020
	add	t0,s0,t0
	li	t1,32
 #APP
# 84 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x200, stride 32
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
	msettileki 8
# 0 "" 2
 #NO_APP
	li	t0,4096
	addi	t0,t0,1860
	add	t0,s0,t0
	li	t1,24
 #APP
# 100 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x340, stride 24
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
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,8192
	addi	t0,t0,516
	add	t0,s0,t0
	li	t1,16
 #APP
# 116 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x400, stride 16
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
	msettilemi 4
# 0 "" 2
# 128 "test.c" 1
	msettileni 2
# 0 "" 2
# 130 "test.c" 1
	msettileki 3
# 0 "" 2
 #NO_APP
	li	t0,12288
	addi	t0,t0,-892
	add	t0,s0,t0
	li	t1,16
 #APP
# 132 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x480, stride 16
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
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,12288
	addi	t0,t0,1796
	add	t0,s0,t0
 #APP
# 148 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x500, stride 0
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
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,16384
	addi	t0,t0,964
	add	t0,s0,t0
	li	t1,16
 #APP
# 164 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x7C0, stride 16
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
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,16384
	addi	t0,t0,1796
	add	t0,s0,t0
	li	t1,16
 #APP
# 180 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x100, stride 16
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
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x100, stride 16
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
	msettileki 20
# 0 "" 2
 #NO_APP
	li	t0,24576
	addi	t0,t0,4
	add	t0,s0,t0
	li	t1,16
 #APP
# 212 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - base +0x600, stride 16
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
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,28672
	addi	t0,t0,-1276
	add	t0,s0,t0
	li	t1,16
 #APP
# 228 "test.c" 1
	msae8 tr3, (t0), t1  # msae8 tr3, (t0), t1 - base +0x700, stride 16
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
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,28672
	addi	t0,t0,-252
	add	t0,s0,t0
	li	t1,16
 #APP
# 244 "test.c" 1
	.word 0x0662842b  # msae8 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16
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
	.word	801239212
	.word	-803630288
	.word	-407533612
	.word	-1115186013
	.word	2101077793
	.word	1640052006
	.word	-1158293121
	.word	216685980
	.word	-750061628
	.word	22450100
	.word	359699669
	.word	-642043463
	.word	-97744983
	.word	1039474178
	.word	-16445582
	.word	-272947248
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-767927911
	.word	-884086037
	.word	124846996
	.word	-1841439601
	.word	-1669087560
	.word	1993093893
	.word	-1286130478
	.word	-1470178271
	.word	-1704312296
	.word	-11530627
	.word	1439620577
	.word	1088381239
	.word	1828316562
	.word	-1699917894
	.word	-1536476881
	.word	-1266127720
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1239951319
	.word	1537364438
	.word	1479156046
	.word	-1421650227
	.word	848993430
	.word	-2021531659
	.word	1081023139
	.word	-520111562
	.word	-2037467062
	.word	1212301661
	.word	1055680284
	.word	-531332027
	.word	-23407371
	.word	-43184451
	.word	303751462
	.word	-59840234
	.type	d3, @object
	.size	d3, 64
d3:
	.word	243734380
	.word	-1703514460
	.word	363508598
	.word	-2069104271
	.word	-619605547
	.word	-1859737318
	.word	-587665255
	.word	-1755464480
	.word	-1082271521
	.word	523764447
	.word	-1125567267
	.word	-1387864147
	.word	-756757549
	.word	-401991006
	.word	-150840350
	.word	1706587819
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1337287617
	.word	148816206
	.word	-561820533
	.word	1403266315
	.word	702465518
	.word	-1482034772
	.word	1769051759
	.word	1845414032
	.word	397844009
	.word	625191727
	.word	417932837
	.word	-246702958
	.word	1362894096
	.word	-1934264215
	.word	-2124419838
	.word	583916815
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1002294891
	.word	1881399443
	.word	819095373
	.word	-1646842731
	.word	-659531325
	.word	1784838205
	.word	-544028215
	.word	-1366067753
	.word	587316778
	.word	908288030
	.word	1850629757
	.word	-1193164776
	.word	-1115141659
	.word	-2097584467
	.word	-1708050552
	.word	1055070970
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-41859861
	.word	1052348453
	.word	-190489744
	.word	-1380159922
	.word	-1827027208
	.word	1900888812
	.word	1113163893
	.word	783192740
	.word	1124674121
	.word	469313252
	.word	1885403881
	.word	-955211012
	.word	291619611
	.word	1862205300
	.word	714745852
	.word	1178973177
	.type	d7, @object
	.size	d7, 64
d7:
	.word	346256466
	.word	1031355121
	.word	487280258
	.word	-573349929
	.word	1310351953
	.word	-752801500
	.word	484374919
	.word	915990426
	.word	-926764559
	.word	1299048067
	.word	2091883617
	.word	-1797889606
	.word	-1638686405
	.word	-1114081824
	.word	2107264906
	.word	-441614536
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-932103552
	.word	512955061
	.word	-1547047051
	.word	-1590715046
	.word	994612901
	.word	1681679306
	.word	1218239221
	.word	828089329
	.word	-517670102
	.word	1820420270
	.word	2002033623
	.word	1658317504
	.word	380520229
	.word	-702933433
	.word	-2132133166
	.word	-1595823142
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-1887843254
	.word	-2019023765
	.word	1102191581
	.word	-235770242
	.word	877446645
	.word	-492803198
	.word	1262159641
	.word	-1497551910
	.word	-1352460065
	.word	1566432943
	.word	301760265
	.word	-1487059479
	.word	-1252199142
	.word	620717244
	.word	846375445
	.word	-754450231
	.type	d10, @object
	.size	d10, 64
d10:
	.word	1628104539
	.word	-2119675102
	.word	877569297
	.word	-2057402592
	.word	-162237966
	.word	1687634125
	.word	1991993061
	.word	-298647404
	.word	1824461313
	.word	1778901767
	.word	1562526825
	.word	1934070931
	.word	-1710902060
	.word	1764999324
	.word	-1962716827
	.word	-336970207
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-248859504
	.word	-1590856827
	.word	910341364
	.word	1080137085
	.word	986765089
	.word	417064475
	.word	-1381983095
	.word	-400843556
	.word	-286549130
	.word	-1106575660
	.word	-2099622346
	.word	-1591344808
	.word	-549640949
	.word	-38747132
	.word	1744953727
	.word	-1910063257
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-528370313
	.word	-1306864338
	.word	1019115739
	.word	1300173680
	.word	-1702820784
	.word	-1724294916
	.word	-2094383289
	.word	-941445312
	.word	-1147896931
	.word	-114321009
	.word	640514416
	.word	136985657
	.word	-1290460038
	.word	-147187522
	.word	-918538995
	.word	1350363675
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1467353985
	.word	-1894222267
	.word	1515787486
	.word	2139977519
	.word	250140135
	.word	-1421714428
	.word	1145398049
	.word	2098680167
	.word	-1742558958
	.word	-91894613
	.word	-70795109
	.word	-1294158369
	.word	-1644123132
	.word	-1048667126
	.word	644908191
	.word	1231505082
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1126141965
	.word	360002841
	.word	2033295074
	.word	1878603880
	.word	1152174165
	.word	-1399140476
	.word	208846532
	.word	-1197504846
	.word	-1124232538
	.word	-382632742
	.word	476803066
	.word	-1418036755
	.word	-467102613
	.word	-905605603
	.word	-1406704868
	.word	2051065572
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1691872218
	.word	-961929301
	.word	59926793
	.word	-339471569
	.word	-1455757536
	.word	1956854794
	.word	-1425186131
	.word	-1607090387
	.word	2055234406
	.word	-1979283046
	.word	-852935967
	.word	334537290
	.word	-1891433159
	.word	246150133
	.word	414715202
	.word	-1826806079
	.type	d16, @object
	.size	d16, 64
d16:
	.word	651496834
	.word	-1734426377
	.word	-124656801
	.word	3367782
	.word	1140391380
	.word	21952258
	.word	1712167474
	.word	-39492482
	.word	-1011215516
	.word	463149377
	.word	-1205622866
	.word	-804145594
	.word	-217691978
	.word	-1642395706
	.word	-790024379
	.word	1261744235
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1081028707
	.word	40725266
	.word	-1449035168
	.word	-434760416
	.word	-1610787022
	.word	-820187768
	.word	-1155076865
	.word	-302378556
	.word	1899383375
	.word	-816726315
	.word	1560250608
	.word	951561333
	.word	-1169376774
	.word	913207413
	.word	986011694
	.word	-1285012779
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-55021900
	.word	1512411333
	.word	-1777769710
	.word	-1407460370
	.word	-1065537282
	.word	1398778646
	.word	-612278230
	.word	-1940087177
	.word	2131944250
	.word	2050625457
	.word	-1322569727
	.word	-747860210
	.word	382756065
	.word	533409086
	.word	1962867622
	.word	-2001163594
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-1098545170
	.word	-809601559
	.word	2044587580
	.word	1509002578
	.word	-670658035
	.word	-1527671965
	.word	-1106654679
	.word	-137383600
	.word	80746578
	.word	-1679622811
	.word	-528323805
	.word	-302972638
	.word	-391716222
	.word	906843181
	.word	440157324
	.word	695801006
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1327969640
	.word	845482441
	.word	1994182084
	.word	-1144852536
	.word	-446496278
	.word	-56718933
	.word	-1238717417
	.word	1351481272
	.word	-472163484
	.word	555770201
	.word	-1260294462
	.word	1383186187
	.word	1569224
	.word	1671166527
	.word	651761366
	.word	75052914
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-934673410
	.word	536675822
	.word	-184857916
	.word	-339827711
	.word	756362354
	.word	-964527168
	.word	-1749869325
	.word	-2055106157
	.word	1134534810
	.word	470838306
	.word	628242667
	.word	-1936081445
	.word	-1730778560
	.word	1378604123
	.word	1884440457
	.word	-76759090
	.type	d22, @object
	.size	d22, 64
d22:
	.word	1467638318
	.word	982922815
	.word	-946684554
	.word	895622488
	.word	-628911502
	.word	1181922872
	.word	-1283949988
	.word	2115341946
	.word	-1127676854
	.word	-802553533
	.word	550615614
	.word	-1834460412
	.word	961892290
	.word	825779664
	.word	-1864181639
	.word	1136230058
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1262146233
	.word	-881599011
	.word	-1723915975
	.word	-1366174436
	.word	2111192457
	.word	-769301768
	.word	-478073413
	.word	-489572246
	.word	82930931
	.word	2040938186
	.word	-615873282
	.word	-339875600
	.word	1068518790
	.word	-1556926642
	.word	41920332
	.word	1355869800
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 30724
ct_out:
	.zero	30724
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
