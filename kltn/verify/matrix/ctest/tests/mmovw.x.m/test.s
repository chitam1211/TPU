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
# 38 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s1,%hi(.LANCHOR0)
	addi	a1,s1,%lo(.LANCHOR0)
	li	a0,0
	addi	s1,s1,%lo(.LANCHOR0)
	call	ct_set
	addi	a1,s1,64
	li	a0,1
	call	ct_set
	addi	a1,s1,128
	li	a0,2
	call	ct_set
	addi	a1,s1,192
	li	a0,3
	call	ct_set
	addi	a1,s1,256
	li	a0,4
	call	ct_set
	addi	a1,s1,320
	li	a0,5
	call	ct_set
	addi	a1,s1,384
	li	a0,6
	call	ct_set
	addi	a1,s1,448
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 48 "test.c" 1
	mmovw.x.m x7, tr0, t0  # mmovw.x.m x7, tr0, t0 - t0 = 0
	mv t1, x7
# 0 "" 2
 #NO_APP
	lui	s0,%hi(ct_out)
	lui	a0,%hi(ct_out+8)
	addi	s0,s0,%lo(ct_out)
	addi	a0,a0,%lo(ct_out+8)
	sw	t1,4(s0)
	call	ct_dump
	li	a5,1
	sw	a5,0(s0)
 #APP
# 54 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	t0,6
	li	t1,0
 #APP
# 56 "test.c" 1
	mmovw.x.m x10, acc1, t0  # mmovw.x.m x10, acc1, t0 - t0 = 6
	mv t1, x10
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+524)
	addi	a0,a0,%lo(ct_out+524)
	sw	t1,520(s0)
	call	ct_dump
	li	a5,2
	sw	a5,0(s0)
 #APP
# 62 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	t0,9
	li	t1,0
 #APP
# 64 "test.c" 1
	mmovw.x.m x7, tr2, t0  # mmovw.x.m x7, tr2, t0 - t0 = 9
	mv t1, x7
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1040)
	addi	a0,a0,%lo(ct_out+1040)
	li	s2,3
	sw	t1,1036(s0)
	call	ct_dump
	sw	s2,0(s0)
 #APP
# 70 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	t0,15
	li	t1,0
 #APP
# 72 "test.c" 1
	mmovw.x.m x31, acc3, t0  # mmovw.x.m x31, acc3, t0 - t0 = 15
	mv t1, x31
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1556)
	addi	a0,a0,%lo(ct_out+1556)
	sw	t1,1552(s0)
	call	ct_dump
	li	a5,4
	sw	a5,0(s0)
 #APP
# 78 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s1,512
	mv	a0,s2
	call	ct_set
	li	t0,11
	li	t1,0
 #APP
# 81 "test.c" 1
	mmovw.x.m x29, tr3, t0  # mmovw.x.m x29, tr3, t0 - t0 = 11
	mv t1, x29
# 0 "" 2
 #NO_APP
	li	s1,4096
	lui	a0,%hi(ct_out+2072)
	add	s1,s0,s1
	addi	a0,a0,%lo(ct_out+2072)
	sw	t1,-2028(s1)
	call	ct_dump
	li	a5,5
	sw	a5,0(s0)
 #APP
# 87 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	t1,0
	mv	t0,s2
 #APP
# 89 "test.c" 1
	mmovw.x.m x0, acc0, t0  # mmovw.x.m x0, acc0, t0 - t0 = 3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2584)
	addi	a0,a0,%lo(ct_out+2584)
	call	ct_dump
	li	a5,6
	sw	a5,0(s0)
 #APP
# 94 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	t0,17
	li	t1,0
 #APP
# 96 "test.c" 1
	mmovw.x.m x30, tr1, t0  # mmovw.x.m x30, tr1, t0 - t0 = 17
	mv t1, x30
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3100)
	addi	a0,a0,%lo(ct_out+3100)
	sw	t1,-1000(s1)
	call	ct_dump
	li	a5,7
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
	.word	-1343372178
	.word	-1489064997
	.word	41793310
	.word	-1393098902
	.word	-1845667925
	.word	135762033
	.word	1965756963
	.word	256633398
	.word	1616656298
	.word	-1351409138
	.word	854724038
	.word	1341131705
	.word	866103065
	.word	-172619294
	.word	-673760636
	.word	-749717753
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1278152471
	.word	799712553
	.word	1276359078
	.word	-1277510404
	.word	-1413607977
	.word	879285783
	.word	-2068300705
	.word	1017242588
	.word	-276921431
	.word	438682936
	.word	-705982981
	.word	-657740176
	.word	-1302967740
	.word	182090611
	.word	1978475464
	.word	292022996
	.type	d2, @object
	.size	d2, 64
d2:
	.word	72761908
	.word	500360853
	.word	104436778
	.word	1917291638
	.word	900489243
	.word	-1562909316
	.word	950774796
	.word	1932272061
	.word	-1843626940
	.word	122450943
	.word	116947449
	.word	2060603482
	.word	485769539
	.word	1454610932
	.word	-1198705104
	.word	-76968209
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-688384341
	.word	161564832
	.word	374539990
	.word	-1165989807
	.word	-1436205190
	.word	-700923072
	.word	-1819237537
	.word	297741127
	.word	-1990972508
	.word	301249647
	.word	-1953322077
	.word	574029442
	.word	-2103517632
	.word	1911910008
	.word	-1916561756
	.word	-2096698724
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1231973875
	.word	-1106821420
	.word	69787208
	.word	555614355
	.word	1455176200
	.word	-1268288656
	.word	1819539862
	.word	-2005712215
	.word	-521151104
	.word	-2111655966
	.word	1103197934
	.word	192257596
	.word	-619655266
	.word	1730018341
	.word	-1020726445
	.word	-1607267479
	.type	d5, @object
	.size	d5, 64
d5:
	.word	76445340
	.word	330061041
	.word	1175034784
	.word	-591180982
	.word	-1075719484
	.word	-743472498
	.word	474381790
	.word	798492129
	.word	859865858
	.word	361499605
	.word	-2065762669
	.word	346330021
	.word	1136007356
	.word	-1888942536
	.word	-905695533
	.word	-1477203719
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1799287116
	.word	1764688919
	.word	-481278682
	.word	-536205988
	.word	1147997282
	.word	-1379163183
	.word	2037248607
	.word	1995686396
	.word	804729516
	.word	1719095241
	.word	-1008811987
	.word	1711587532
	.word	-169085722
	.word	-1779425304
	.word	-63995754
	.word	466916389
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1926149820
	.word	-1363192173
	.word	-101144955
	.word	-1883797741
	.word	-1008191237
	.word	1882153750
	.word	302933488
	.word	144804890
	.word	1615252295
	.word	1491757651
	.word	68472677
	.word	-735199639
	.word	1473097129
	.word	-842248632
	.word	91365670
	.word	-1790874097
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-688384341
	.word	161564832
	.word	374539990
	.word	-1165989807
	.word	-1436205190
	.word	-700923072
	.word	-1819237537
	.word	297741127
	.word	-1990972508
	.word	301249647
	.word	-1953322077
	.word	-2147483648
	.word	-2103517632
	.word	1911910008
	.word	-1916561756
	.word	-2096698724
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 3612
ct_out:
	.zero	3612
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
