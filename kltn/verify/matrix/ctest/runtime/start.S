# Khoi dong bare-metal cho test C (Verify/matrix/ctest) tren SoC rv32if_xif_soc (RV32IF + CV-X-IF + core
# ma tran): dat stack, xoa .bss (tren board DMEM co the con du lieu cua lan chay truoc), goi main,
# ghi 1 vao TOHOST (0x3FF0, tham so TOHOST_ADDR cua SoC -> thanh ghi EXIT_CODE), roi jal x0,0:
# halt_detect cua SoC bao "halted" -> IRQ done.
    .section .text.init
    .globl _start
_start:
    li   sp, 0x10000
    la   t0, __bss_start
    la   t1, __bss_end
2:  bgeu t0, t1, 3f
    sw   zero, 0(t0)
    addi t0, t0, 4
    j    2b
3:  call main
    li   t0, 0x3FF0
    li   t1, 1
    sw   t1, 0(t0)
1:  j    1b
