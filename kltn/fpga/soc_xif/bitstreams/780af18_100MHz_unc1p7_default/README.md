# Bitstream rv32if_xif_soc: RTL 780af18, pl_clk0 100 MHz, ràng buộc 8.3 ns

SoC `rv32if_xif_soc` (RV32IF + CV-X-IF + core ma trận) cho Kria K26 (`xck26-sfvc784-2LV-c`), Vivado 2022.2.

| Mục | Giá trị |
|---|---|
| RTL | nhánh `SoC` @ `780af18` |
| Board file | `kr260_som` (chạy bình thường trên KV260, cùng module K26) |
| pl_clk0 | 99.999 MHz (PS không có mức 121 MHz) |
| Ràng buộc timing | chu kỳ 10 ns, `set_clock_uncertainty -setup 1.7` => hiệu dụng 8.3 ns (~121 MHz) |
| Strategy | `default` |
| Timing (routed) | WNS +0.037 ns, TNS 0, hold +0.011 ns, 0 endpoint lỗi (`soc_summary.txt`) |
| Fmax ước lượng | 121.0 MHz |

Lệnh tạo (từ thư mục `kltn`, Windows PowerShell):

```powershell
.\scripts\run_vivado_soc_xif.ps1 100 full -Uncertainty 1.7 -VivadoBat "<đường dẫn vivado.bat>"
```

Build được kiểm tra lặp lại: máy chạy board tự build lại từ cùng commit và ra cùng SHA-256 của `.bin`.
Mã băm từng file: `SHA256SUMS.txt`. Kết quả chạy trên board KV260 (JTAG, 100 MHz): `kltn/verify/fpga/board_results/kv260_jtag_100MHz_20261213/`.

| File | Dùng cho |
|---|---|
| `rv32if_xif_soc.bit` | nạp PL bằng Vivado Hardware Manager (chỉ nạp PL, xem `verify/fpga/README.md`) |
| `rv32if_xif_soc.bin` | `fpgautil` / `xmutil` trên Kria Linux |
| `rv32if_xif_soc.hwh` | PYNQ (cùng tên với `.bit`) |
| `rv32if_xif_soc.xsa` | Vitis (bare-metal, `psu_init`) |
