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
 #APP
# 49 "test.c" 1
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
	li	t0,0
	li	t1,0
 #APP
# 53 "test.c" 1
	msettilemi 4
# 0 "" 2
# 55 "test.c" 1
	msettileni 4
# 0 "" 2
# 57 "test.c" 1
	msettileki 4
# 0 "" 2
# 59 "test.c" 1
	mfmin.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	addi	a0,a0,%lo(ct_out+4)
	call	ct_dump
	lui	s3,%hi(ct_out)
	addi	s3,s3,%lo(ct_out)
	li	a5,1
	sw	a5,0(s3)
 #APP
# 64 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,6
	addi	a1,s0,128
	call	ct_set
	addi	a1,s0,192
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 68 "test.c" 1
	msettilemi 4
# 0 "" 2
# 70 "test.c" 1
	msettileni 4
# 0 "" 2
# 72 "test.c" 1
	msettileki 4
# 0 "" 2
# 74 "test.c" 1
	mfmin.s.mm acc1, acc2, acc3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s3)
 #APP
# 79 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,256
	call	ct_set
	addi	a1,s0,320
	li	a0,6
	call	ct_set
	addi	a1,s0,384
	li	a0,4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 84 "test.c" 1
	msettilemi 2
# 0 "" 2
# 86 "test.c" 1
	msettileni 3
# 0 "" 2
# 88 "test.c" 1
	msettileki 4
# 0 "" 2
# 90 "test.c" 1
	mfmin.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s3)
 #APP
# 95 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,448
	call	ct_set
	addi	a1,s0,512
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 99 "test.c" 1
	msettilemi 4
# 0 "" 2
# 101 "test.c" 1
	msettileni 4
# 0 "" 2
# 103 "test.c" 1
	msettileki 4
# 0 "" 2
# 105 "test.c" 1
	mfmin.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	call	ct_dump
	li	a5,4
	sw	a5,0(s3)
 #APP
# 110 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,576
	call	ct_set
	addi	a1,s0,640
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 114 "test.c" 1
	msettilemi 4
# 0 "" 2
# 116 "test.c" 1
	msettileni 4
# 0 "" 2
# 118 "test.c" 1
	msettileki 4
# 0 "" 2
# 120 "test.c" 1
	mfmin.s.mm acc3, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s2,5
	call	ct_dump
	sw	s2,0(s3)
 #APP
# 125 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,7
	addi	a1,s0,704
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 128 "test.c" 1
	msettilemi 4
# 0 "" 2
# 130 "test.c" 1
	msettileni 4
# 0 "" 2
# 132 "test.c" 1
	msettileki 4
# 0 "" 2
# 134 "test.c" 1
	mfmin.s.mm acc3, acc3, acc3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s1,6
	call	ct_dump
	sw	s1,0(s3)
 #APP
# 139 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s2
	call	ct_set
	addi	a1,s0,832
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 143 "test.c" 1
	msettilemi 0
# 0 "" 2
# 145 "test.c" 1
	msettileni 4
# 0 "" 2
# 147 "test.c" 1
	msettileki 4
# 0 "" 2
# 149 "test.c" 1
	mfmin.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	call	ct_dump
	li	a5,7
	sw	a5,0(s3)
 #APP
# 154 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,896
	mv	a0,s2
	call	ct_set
	addi	a1,s0,960
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 158 "test.c" 1
	msettilemi 6
# 0 "" 2
# 160 "test.c" 1
	msettileni 5
# 0 "" 2
# 162 "test.c" 1
	msettileki 4
# 0 "" 2
# 164 "test.c" 1
	mfmin.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s3)
 #APP
# 169 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,1024
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 173 "test.c" 1
	msettilemi 4
# 0 "" 2
# 175 "test.c" 1
	msettileni 4
# 0 "" 2
# 177 "test.c" 1
	msettileki 4
# 0 "" 2
# 179 "test.c" 1
	.word 0x485b1a2b  # mfmin acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s3)
 #APP
# 184 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 186 "test.c" 1
	msettilemi 4
# 0 "" 2
# 188 "test.c" 1
	msettileni 4
# 0 "" 2
# 190 "test.c" 1
	msettileki 4
# 0 "" 2
# 192 "test.c" 1
	.word 0x4bd7162b  # mfmin.h.mm acc0, acc1, acc2  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,10
	sw	a5,0(s3)
	lw	s1,20(sp)
	lw	s2,16(sp)
	lw	s3,12(sp)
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
	.word	1065353216
	.word	1073741824
	.word	1077936128
	.word	1082130432
	.word	-1077936128
	.word	1048576000
	.word	1092616192
	.word	-1027080192
	.word	1148854272
	.word	-1107296256
	.word	1088421888
	.word	1199570944
	.word	1081081856
	.word	-1056964608
	.word	1056964608
	.word	1178657792
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1056964608
	.word	-1073741824
	.word	1069547520
	.word	1082130432
	.word	1075838976
	.word	1061158912
	.word	-1054867456
	.word	1008981770
	.word	1056964608
	.word	1090519040
	.word	-1069547520
	.word	1149239296
	.word	-1066401792
	.word	1073741824
	.word	1056964608
	.word	-1082130432
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1113452056
	.word	-1038984503
	.word	1103128534
	.word	-1037430869
	.word	1032196509
	.word	-1070837627
	.word	-1026219006
	.word	1067418992
	.word	1034462100
	.word	1063398268
	.word	1092779131
	.word	1056973598
	.word	1026449774
	.word	1023383839
	.word	1026757487
	.word	1082058949
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1080232947
	.word	-1091789457
	.word	1080722202
	.word	-1077179496
	.word	-1053192112
	.word	-1070558374
	.word	1059219325
	.word	1035607040
	.word	1077250664
	.word	-1046020947
	.word	1089407470
	.word	-1023531145
	.word	-1078087404
	.word	1052187455
	.word	1093293052
	.word	1056336361
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-1134272019
	.word	1045327918
	.word	1041592845
	.word	-1115932945
	.word	1022570478
	.word	1074014854
	.word	-1138764084
	.word	1055129156
	.word	1071074637
	.word	1071385313
	.word	1044950268
	.word	1075405042
	.word	1052048639
	.word	-1084910737
	.word	-1097555130
	.word	1103953622
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1082010568
	.word	1065959935
	.word	-1056435847
	.word	1088133027
	.word	-1117156625
	.word	-1091422348
	.word	-1085944380
	.word	1089667847
	.word	1029477170
	.word	1080049929
	.word	1068048046
	.word	-1104453558
	.word	-1094387246
	.word	-1024769864
	.word	1048167572
	.word	-1059422572
	.type	d6, @object
	.size	d6, 64
d6:
	.word	894264751
	.word	-740464883
	.word	1516933858
	.word	702323991
	.word	2066500456
	.word	59502356
	.word	1684930569
	.word	277875854
	.word	-1204340166
	.word	386459476
	.word	1007574724
	.word	925965849
	.word	297675873
	.word	-1365555508
	.word	-383257067
	.word	-131800017
	.type	d7, @object
	.size	d7, 64
d7:
	.word	0
	.word	-2147483648
	.word	2139095040
	.word	-8388608
	.word	2143289344
	.word	2139095041
	.word	1065353216
	.word	-1082130432
	.word	2139095039
	.word	-8388609
	.word	1
	.word	8388607
	.word	8388608
	.word	1077936128
	.word	-2147483648
	.word	2139095040
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-2147483648
	.word	-2147483648
	.word	-8388608
	.word	-8388608
	.word	1065353216
	.word	1065353216
	.word	2143289344
	.word	2139095041
	.word	2139095039
	.word	2139095039
	.word	1
	.word	-2147483647
	.word	-2139095040
	.word	0
	.word	0
	.word	0
	.type	d9, @object
	.size	d9, 64
d9:
	.word	1065353216
	.word	1065353216
	.word	2139095039
	.word	8388608
	.word	1
	.word	-2147483647
	.word	1900671690
	.word	1077936128
	.word	-1077936128
	.word	1065353217
	.word	436207616
	.word	1602224128
	.word	-2147483648
	.word	0
	.word	8388609
	.word	1065353216
	.type	d10, @object
	.size	d10, 64
d10:
	.word	864026624
	.word	876609536
	.word	2139095039
	.word	-2147483647
	.word	1
	.word	-2147483647
	.word	1065353216
	.word	1051372203
	.word	1069547520
	.word	1065353217
	.word	436207616
	.word	1602224128
	.word	-2147483648
	.word	-2147483648
	.word	-2139095040
	.word	-1082130432
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-1059590884
	.word	1066953939
	.word	1107156693
	.word	1013414583
	.word	-1122984999
	.word	1037339914
	.word	1086305290
	.word	1017668997
	.word	1053949752
	.word	1075597359
	.word	-1095552357
	.word	1068540406
	.word	1075651382
	.word	-1045886132
	.word	1078386253
	.word	-1052702849
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1106717954
	.word	1054906262
	.word	-1113308259
	.word	1060593143
	.word	-1086796393
	.word	1000612263
	.word	-1061726373
	.word	-1068364374
	.word	1056075430
	.word	1045790843
	.word	1056462826
	.word	1115722369
	.word	1063485657
	.word	1026027698
	.word	-1067583785
	.word	1087983490
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1111906177
	.word	1054362974
	.word	-1080477919
	.word	1089839312
	.word	1078970989
	.word	1024852335
	.word	1098658223
	.word	1023054424
	.word	-1053588036
	.word	1041638927
	.word	-1072831556
	.word	1058252579
	.word	1098434103
	.word	1094846057
	.word	1039266538
	.word	-1081987961
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1040186437
	.word	1089677186
	.word	-1094819534
	.word	-1062580166
	.word	-1096542873
	.word	-1026247352
	.word	1109597232
	.word	-1096683486
	.word	1024011673
	.word	-1059157924
	.word	-1103559635
	.word	-1058319043
	.word	-1044403239
	.word	1072243621
	.word	1071013525
	.word	-1087329683
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1090876959
	.word	-1149029354
	.word	1089127874
	.word	1056508363
	.word	1018452436
	.word	1026003635
	.word	-1086772867
	.word	-1088171319
	.word	1069875111
	.word	1079889281
	.word	-1057582430
	.word	-1031440777
	.word	1081268886
	.word	-1080722449
	.word	1050826246
	.word	-1040027519
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-1057390009
	.word	-1062358712
	.word	1041534290
	.word	-1090200390
	.word	1117727881
	.word	1075893765
	.word	1036639308
	.word	-1116884303
	.word	-1071144882
	.word	1103106583
	.word	1088599146
	.word	-1058769288
	.word	-1100460863
	.word	1050927913
	.word	1107849254
	.word	-1067519826
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-1085503440
	.word	-1103117355
	.word	-1069966488
	.word	-1118802347
	.word	-1084660823
	.word	-1102792112
	.word	-1065443304
	.word	-1107417760
	.word	-1061483152
	.word	1063110020
	.word	1046991248
	.word	-1110079656
	.word	-1121272319
	.word	1023229428
	.word	-1068904451
	.word	1075667000
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
