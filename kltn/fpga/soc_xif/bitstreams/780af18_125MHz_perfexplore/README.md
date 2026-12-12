# Bitstream rv32if_xif_soc: RTL 780af18, pl_clk0 125 MHz, strategy Performance_Explore

SoC `rv32if_xif_soc` (RV32IF + CV-X-IF + core ma trận) cho Kria K26 (`xck26-sfvc784-2LV-c`), Vivado 2022.2.
Khác bản `780af18_100MHz_unc1p7_default` ở chỗ: PS cấp **125 MHz thật** cho PL và chu kỳ ràng buộc 8.0 ns (không dùng uncertainty), strategy `Performance_Explore`.

| Mục | Giá trị |
|---|---|
| RTL | nhánh `SoC` @ `780af18` (không đổi so với bản 100 MHz, nên bộ test cũ vẫn khớp số chu kỳ mô phỏng) |
| Board file | `kr260_som` (chạy bình thường trên KV260, cùng module K26) |
| pl_clk0 | 124.998749 MHz (cấu hình PS trong `.xsa` / `.hwh` đã đặt 125 MHz) |
| Ràng buộc timing | chu kỳ 8.0 ns, không có uncertainty |
| Strategy | `Performance_Explore` |
| Timing (routed) | WNS **+0.009 ns**, TNS 0, hold +0.010 ns, 0 endpoint lỗi (`soc_summary.txt`) |
| Fmax ước lượng | 125.1 MHz |

**Biên timing rất mỏng (+0.009 ns).** STA ở góc xấu nhất báo đạt, nhưng gần như không còn dư. Nếu chạy trên board thấy sai hoặc treo ở 125 MHz thì thử hạ `pl_clk0` xuống 100 MHz (dùng bản `780af18_100MHz_unc1p7_default`) để loại trừ nguyên nhân timing.
Để chạy ở 125 MHz, `pl_clk0` phải được PS đặt đúng 125 MHz (khi nạp bằng JTAG thì `psu_init` từ `.xsa`; trên Linux thì `assigned-clock-rates` trong `.dtsi`).

Lệnh tạo (từ thư mục `kltn`, Windows PowerShell):

```powershell
.\scripts\run_vivado_soc_xif.ps1 125 full -Strategy Performance_Explore -VivadoBat "<đường dẫn vivado.bat>"
```

Mã băm từng file: `SHA256SUMS.txt`. Cách dùng từng file: xem README của bản 100 MHz (`.bit` nạp PL qua Hardware Manager; `.bin` cho `xmutil`/`fpgautil`; `.hwh` cho PYNQ; `.xsa` cho Vitis / `psu_init`).
