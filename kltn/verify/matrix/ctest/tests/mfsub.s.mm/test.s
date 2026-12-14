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
	mfsub.s.mm acc0, acc1, acc2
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
	mfsub.s.mm acc1, acc2, acc3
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
	mfsub.s.mm acc0, acc1, acc2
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
	mfsub.s.mm acc0, acc1, acc2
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
	mfsub.s.mm acc3, acc1, acc2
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
	mfsub.s.mm acc3, acc3, acc3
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
	mfsub.s.mm acc0, acc1, acc2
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
	mfsub.s.mm acc0, acc1, acc2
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
	.word 0x185b1a2b  # mfsub acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi]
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
	.word 0x1bd7162b  # mfsub.h.mm acc0, acc1, acc2  [phai bi tu choi]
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
	.word	1060966962
	.word	1048325237
	.word	-1074218755
	.word	1072563743
	.word	-1130260943
	.word	-1080669715
	.word	-1099487647
	.word	1063415133
	.word	-1099904498
	.word	1071671654
	.word	1059625591
	.word	-1064433994
	.word	1070347922
	.word	1086012499
	.word	-1115646135
	.word	-1102061873
	.type	d3, @object
	.size	d3, 64
d3:
	.word	1044854116
	.word	-1039272568
	.word	1098929418
	.word	-1139009858
	.word	-1095439283
	.word	1083435281
	.word	1072022383
	.word	1076476285
	.word	-1023720562
	.word	-1083835500
	.word	-1094928210
	.word	-1061447466
	.word	-1097456615
	.word	1030755821
	.word	1114529315
	.word	1081951915
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-1038261237
	.word	-1051742905
	.word	-1083552338
	.word	1087944768
	.word	1017682390
	.word	-1074305673
	.word	1065865676
	.word	1089387725
	.word	1080569225
	.word	-1038953278
	.word	-1120205550
	.word	1094389953
	.word	1012989170
	.word	-1076087861
	.word	-1075775305
	.word	1047922657
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1028417285
	.word	-1030790501
	.word	-1067496097
	.word	1060972167
	.word	-1071642801
	.word	1109452290
	.word	-1145778222
	.word	-1047318583
	.word	1054256841
	.word	-1092627580
	.word	1072663573
	.word	1068720139
	.word	-1136503154
	.word	-1044579192
	.word	1053635345
	.word	1111545252
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1725173068
	.word	31011546
	.word	-825057961
	.word	2051056324
	.word	2036843459
	.word	-979207225
	.word	-326662663
	.word	337543763
	.word	-1215317100
	.word	-577565599
	.word	-583022420
	.word	-308485364
	.word	633510164
	.word	-228725356
	.word	84041123
	.word	1152677730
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
	.word	1031231801
	.word	-1097180372
	.word	-1095697700
	.word	-1035702495
	.word	-1097927064
	.word	-1064404406
	.word	1098167362
	.word	-1097863610
	.word	1000309478
	.word	-1123389214
	.word	-1097084478
	.word	1054295732
	.word	1089730736
	.word	1058008640
	.word	1026796932
	.word	1060008811
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1053289242
	.word	-1056514727
	.word	1046549649
	.word	1064586369
	.word	-1115200896
	.word	-1077194583
	.word	-1095765670
	.word	-1107810857
	.word	1079603368
	.word	1058817962
	.word	-1036581031
	.word	-1104780051
	.word	1042402775
	.word	1036699206
	.word	-1107887496
	.word	-1023566364
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1132128107
	.word	1080716410
	.word	1057932376
	.word	-1050193468
	.word	1012672202
	.word	1106129993
	.word	1025258266
	.word	1096911828
	.word	1053192611
	.word	1032434262
	.word	1085126174
	.word	1074780589
	.word	-1122662441
	.word	1060600453
	.word	-1072004985
	.word	-1122822372
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1087946889
	.word	-1020864291
	.word	1079699835
	.word	-1105328400
	.word	-1092351958
	.word	-1146889381
	.word	-1046162723
	.word	-1061323071
	.word	1088023983
	.word	-1129555569
	.word	1025418625
	.word	-1061357695
	.word	-1088865706
	.word	1111565151
	.word	1064212458
	.word	1113357608
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1071667041
	.word	1078971155
	.word	1077234638
	.word	-1069351981
	.word	1086468206
	.word	-1123373975
	.word	1092479969
	.word	-1049386219
	.word	1034628267
	.word	-1105915400
	.word	-1121339356
	.word	-1134457047
	.word	-1090916647
	.word	1113700227
	.word	-1072054873
	.word	-1106916635
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1026693438
	.word	-1102663264
	.word	1080290393
	.word	1041312413
	.word	1064130506
	.word	-1067087128
	.word	1090286749
	.word	-1124284113
	.word	1062007597
	.word	1119033132
	.word	1069970530
	.word	1119825857
	.word	-1031899685
	.word	1055823974
	.word	-1073869893
	.word	1081012267
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1104645587
	.word	1118177326
	.word	1052656711
	.word	-1082909817
	.word	-1069077422
	.word	-1073727262
	.word	-1131297187
	.word	-1049153866
	.word	-1118033587
	.word	-1090336609
	.word	1072519127
	.word	-1133589957
	.word	-1134905885
	.word	1109901326
	.word	-1090084369
	.word	-1044801136
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
