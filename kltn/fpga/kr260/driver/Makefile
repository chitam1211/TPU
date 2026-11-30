# Bien dich tren board (Kria, aarch64):  make        -> rvsoc_test
CC      ?= gcc
CFLAGS  ?= -O2 -Wall -Wextra

rvsoc_test: rvsoc_test.c FPGA_Driver.c FPGA_Driver.h
	$(CC) $(CFLAGS) -o $@ rvsoc_test.c FPGA_Driver.c

rv32if_xif_soc_uio.dtbo: rv32if_xif_soc_uio.dtsi
	dtc -@ -O dtb -o $@ $<

clean:
	rm -f rvsoc_test rv32if_xif_soc_uio.dtbo

.PHONY: clean
