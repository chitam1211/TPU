# Driver UIO cho `rv32if_xif_soc` (Kria KR260 / KV260)

Driver user space viết bằng C, cho bitstream `rv32if_xif_soc` (repo `kltn/fpga/soc_xif`, SoC RV32IF + CV-X-IF + core ma trận).
Cách tìm thiết bị giống file mẫu cũ: tìm theo tên trong `/sys/class/uio/uioN/name`, rồi `mmap` `/dev/uioN`.
Khác với `soc_host.py` / `fpga_run.py` (đọc ghi qua `/dev/mem`, hỏi vòng `IRQ_STATUS`), driver này nhận **ngắt thật**:
`rvm/irq` → `pl_ps_irq0[0]` → GIC SPI 89 → Linux → `read()` trên `/dev/uioN`.

| File | Nội dung |
|---|---|
| `FPGA_Driver.h` / `.c` | API: `rvsoc_open/close`, `rvsoc_rd/wr`, `rvsoc_load(_image)`, `rvsoc_read_hex`, `rvsoc_run`, `rvsoc_dmem_read/write`, `rvsoc_mreg_read/write` |
| `rvsoc_test.c` | chương trình thử: nạp image, chạy, đợi bằng ngắt UIO, in kết quả; `--runs K` chạy K lần |
| `rv32if_xif_soc_uio.dtsi` | overlay = `kltn/fpga/soc_xif/sw/linux/rv32if_xif_soc.dtsi` + 3 node `generic-uio`: `rvm_regs` (0xA000_0000, 4 KB, ngắt SPI 89), `rvm_imem` (0xA001_0000, 16 KB), `rvm_dmem` (0xA002_0000, 64 KB) |
| `Makefile` | `make` → `rvsoc_test`, `make rv32if_xif_soc_uio.dtbo` |

Không có UIO (overlay không có node, hoặc chưa nạp `uio_pdrv_genirq`) thì driver tự dùng `/dev/mem` và hỏi vòng `IRQ_STATUS`.
`rvsoc_test --devmem` ép dùng cách này.

## Trên board

Chép vào cùng một thư mục: `rv32if_xif_soc.bin` (bản build `full`) và cả thư mục `driver/`.

```bash
# 1. kiểm tra kernel
ls /proc/device-tree/__symbols__/ | grep -E "^(fpga_full|amba|zynqmp_clk|zynqmp_reset|gic)$"   # đủ 5 nhãn
modinfo uio_pdrv_genirq || ls /sys/bus/platform/drivers/uio_pdrv_genirq                        # có driver UIO

# 2. driver UIO nhận node "generic-uio" (làm TRƯỚC khi nạp overlay)
sudo modprobe uio_pdrv_genirq of_id=generic-uio
# nếu uio_pdrv_genirq built-in (không phải module): thêm uio_pdrv_genirq.of_id=generic-uio vào bootargs

# 3. biên dịch overlay + nạp bitstream
make rv32if_xif_soc_uio.dtbo
sudo cp rv32if_xif_soc.bin rv32if_xif_soc_uio.dtbo /lib/firmware/
#   Debian (configfs):
sudo mkdir /sys/kernel/config/device-tree/overlays/rvm
echo -n rv32if_xif_soc_uio.dtbo | sudo tee /sys/kernel/config/device-tree/overlays/rvm/path
cat /sys/kernel/config/device-tree/overlays/rvm/status        # applied
#   Kria Ubuntu (xmutil): chép .bin + .dtbo (đặt tên rv32if_xif_soc.dtbo) + shell.json vào
#   /lib/firmware/xilinx/rv32if_xif_soc/ rồi sudo xmutil loadapp rv32if_xif_soc

# 4. kiểm tra UIO
for u in /sys/class/uio/uio*; do echo "$u: $(cat $u/name)"; done   # rvm_regs, rvm_imem, rvm_dmem
grep -i rvm_regs /proc/interrupts                                  # ngắt đã đăng ký

# 5. biên dịch + chạy
make
sudo ./rvsoc_test                                           # ID / CONFIG, truy cập UIO, đợi bằng ngắt UIO
sudo ./rvsoc_test --image ../board/s0/b01_regs/image.hex    # chương trình ngắn
sudo ./rvsoc_test --image ../board/s1/mmacc.w.b/image.hex --runs 10
sudo ./rvsoc_test --imem ../board/s2/sys58/imem.hex --dmem ../board/s2/sys58/dmem.hex --mreg
```

`rvsoc_test` in mỗi lần chạy: CYCLES, PC, MDONE, EXIT_CODE, STATUS, IRQ_STATUS, thời gian đợi, và **ket thuc nhan bang**:
`ngat UIO` (ngắt về tới Linux), `hoi vong` (không có UIO), hoặc `HET THOI GIAN`.
Với `--runs K`, mọi lần chạy phải có cùng CYCLES (bằng `sim.json` của test), và tổng số ngắt phải tăng đúng 1 mỗi lần.
In `KET QUA: PASS` nếu mọi lần chạy kết thúc đúng (halted, EXIT_CODE = 1, không timeout).

Gỡ overlay: `sudo rmdir /sys/kernel/config/device-tree/overlays/rvm`.

## Luồng ngắt trong `rvsoc_run`

1. RUN = 0, xóa `IRQ_STATUS` (W1C), đặt `MAX_CYCLES`, `IRQ_EN = 3` (done + timeout), bật ngắt UIO (`write(fd, 1)`).
2. RUN = 1, `poll()` trên `/dev/uioN` tới khi có ngắt (hoặc hết `timeout_ms`), `read()` lấy tổng số ngắt.
3. Đọc `IRQ_STATUS`, ghi lại giá trị đó để xóa (chân irq về 0), bật lại ngắt UIO. `uio_pdrv_genirq` tắt ngắt mỗi lần báo, vì ngắt mức cao vẫn giữ tới khi xóa nguồn.
4. Đọc STATUS / CYCLES / PC / MDONE / EXIT_CODE. Core vẫn ở RUN = 1 (đọc được thanh ghi ma trận), gọi `rvsoc_stop()` khi xong.
