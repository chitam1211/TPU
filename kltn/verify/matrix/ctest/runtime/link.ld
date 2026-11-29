/* Test C (Verify/matrix/ctest) cho SoC rv32if_xif_soc: IMEM 16 KB (core lay lenh theo pc[13:0]),
   DMEM 64 KB (dia chi du lieu [15:0]). Cung 1 file anh nap vao IMEM (cac word duoi 16 KB) va DMEM
   (toan bo), nhu Soc.load() cua kltn/fpga/soc_xif/sw/soc_host.py va tb/tb_ctest_soc.sv.
     0x0000-0x3EFF  code (IMEM)
     0x3FF0         TOHOST (tham so TOHOST_ADDR cua SoC)
     0x4000-0xDFFF  .rodata / .data / .bss (DMEM)
     0xE000-0xFFFF  stack (sp = 0x10000) */
OUTPUT_ARCH(riscv)
ENTRY(_start)
SECTIONS
{
    . = 0x0;
    .text : { *(.text.init) *(.text .text.*) }
    ASSERT(. <= 0x3F00, "code vuot 0x3F00 (IMEM 16 KB, TOHOST o 0x3FF0)")
    . = 0x4000;
    .rodata : { *(.rodata .rodata.* .srodata .srodata.*) }
    .data   : { *(.data .data.* .sdata .sdata.*) }
    . = ALIGN(4);
    __bss_start = .;
    .bss    : { *(.bss .bss.* .sbss .sbss.* COMMON) }
    . = ALIGN(4);
    __bss_end = .;
    ASSERT(. <= 0xE000, "du lieu vuot 0xE000 (chong len stack, DMEM 64 KB)")
    /DISCARD/ : { *(.comment) *(.note*) *(.riscv.attributes) }
}
