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
	mfmul.s.mm acc0, acc1, acc2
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
	mfmul.s.mm acc1, acc2, acc3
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
	mfmul.s.mm acc0, acc1, acc2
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
	mfmul.s.mm acc0, acc1, acc2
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
	mfmul.s.mm acc3, acc1, acc2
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
	mfmul.s.mm acc3, acc3, acc3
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
	mfmul.s.mm acc0, acc1, acc2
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
	mfmul.s.mm acc0, acc1, acc2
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
	.word 0x285b1a2b  # mfmul acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi]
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
	.word 0x2bd7162b  # mfmul.h.mm acc0, acc1, acc2  [phai bi tu choi]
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
	.word	1088161338
	.word	-1067554879
	.word	-1072817173
	.word	-1124921379
	.word	-1016741066
	.word	-1088018705
	.word	-1035634032
	.word	1044460794
	.word	1069671916
	.word	1052511909
	.word	-1079324179
	.word	-1130471984
	.word	1123978987
	.word	-1128643004
	.word	-1104118133
	.word	-1060016317
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1105134973
	.word	1029831256
	.word	1063765508
	.word	1064529398
	.word	-1092275464
	.word	-1105738046
	.word	-1078995040
	.word	-1062844525
	.word	-1096611851
	.word	1041141631
	.word	1125329934
	.word	1085321060
	.word	-1127593974
	.word	1069127336
	.word	1036408410
	.word	-1016827823
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1036571959
	.word	-1076093207
	.word	1093550397
	.word	-1092243247
	.word	-1073895349
	.word	-1087738589
	.word	-1100016369
	.word	1114843618
	.word	-1033978369
	.word	-1066277181
	.word	1034288310
	.word	1070934753
	.word	1068408561
	.word	-1090702600
	.word	1046077860
	.word	1098440639
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1084520344
	.word	1115156391
	.word	1075106927
	.word	-1054896477
	.word	1077980688
	.word	-1075161013
	.word	1095558215
	.word	1052649066
	.word	1032097133
	.word	1023171077
	.word	-1026417572
	.word	-1124155871
	.word	1072219635
	.word	1104760153
	.word	-1091936132
	.word	-1054274767
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1232649233
	.word	-90493318
	.word	-1373307698
	.word	1927630939
	.word	1045024573
	.word	467157607
	.word	1729743318
	.word	-473908139
	.word	-184787562
	.word	-121826456
	.word	-599621947
	.word	-1255510640
	.word	-7748279
	.word	482361542
	.word	-923766479
	.word	1260708867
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
	.word	-1061788253
	.word	1075304121
	.word	-1063958980
	.word	1073751117
	.word	1072240946
	.word	-1121085580
	.word	-1122284383
	.word	-1046290068
	.word	-1082394111
	.word	-1086850626
	.word	-1084928982
	.word	1030366643
	.word	-1038384173
	.word	1078136957
	.word	1074037405
	.word	1070934356
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1095292840
	.word	-1072767662
	.word	-1111867237
	.word	-1018852125
	.word	1043215945
	.word	-1096592952
	.word	-1054378632
	.word	1083050246
	.word	1090740944
	.word	1009552575
	.word	-1092943942
	.word	1063045149
	.word	-1082908162
	.word	1051170083
	.word	1059600772
	.word	1010522631
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1056545416
	.word	1060484343
	.word	-1072638177
	.word	-1123097423
	.word	-1074816267
	.word	1076016352
	.word	-1140108254
	.word	1045006407
	.word	1024157666
	.word	1038504896
	.word	1064966676
	.word	-1044220669
	.word	1051121428
	.word	-1049481816
	.word	1050429032
	.word	-1080544019
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1087430201
	.word	-1042652687
	.word	-1141547853
	.word	1041678816
	.word	-1047180910
	.word	-1091375582
	.word	1080949772
	.word	1048757851
	.word	1080031332
	.word	1035245214
	.word	-1078378714
	.word	-1086360349
	.word	1083061701
	.word	-1121185178
	.word	-1079346250
	.word	1065457112
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1082890084
	.word	-1124637840
	.word	-1117227699
	.word	-1119225499
	.word	-1078198564
	.word	-1069978853
	.word	-1040841822
	.word	-1079759760
	.word	1071638896
	.word	1042316405
	.word	1045679070
	.word	-1078321505
	.word	1063598104
	.word	1049002791
	.word	1121809231
	.word	1039468545
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1105636513
	.word	1061404548
	.word	1110933178
	.word	1011898705
	.word	1053917347
	.word	-1121047606
	.word	1035970484
	.word	-1091173174
	.word	-1071098904
	.word	1122907128
	.word	1084405748
	.word	1055288382
	.word	-1141650441
	.word	1049320425
	.word	1086799183
	.word	-1074577407
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1046327340
	.word	-1093973902
	.word	-1075237545
	.word	-1114936205
	.word	-1114370793
	.word	1089466136
	.word	-1079954257
	.word	-1051797803
	.word	1038643902
	.word	-1089097254
	.word	1099519533
	.word	1045006449
	.word	-1055747619
	.word	-1139177341
	.word	1084795342
	.word	1018095149
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
