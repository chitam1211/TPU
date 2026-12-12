# Kết quả chạy board: bitstream 780af18-125MHz-perfexplore, KV260, JTAG, pl_clk0 125 MHz (2026-12-13)

Lần chạy đầy đủ 7 scenario của `verify/fpga/board/fpga_run.py` trên phần cứng thật, với bitstream `kltn/fpga/soc_xif/bitstreams/780af18_125MHz_perfexplore/` của nhánh này.

## Cấu hình

| Mục | Giá trị |
|---|---|
| Board | Kria KV260 (K26 SOM, `xck26-sfvc784-2LV-c`) |
| Cách chạy | bare-metal qua JTAG (XSCT 2022.1, `jtag_run.py --clk-mhz 125`), không có Linux: rst, nạp bitstream, `psu_init` từ `.xsa`, nhả reset PL |
| pl_clk0 | 125.00 MHz (IOPLL 1000 MHz / 8, `PL0_REF_CTRL = 0x01010800`); `b05_clock` đo trên board được 124.29 MHz |
| Bitstream | RTL `780af18`, chu kỳ 8.0 ns không uncertainty, strategy `Performance_Explore`, WNS +0.009 ns, WHS +0.010 ns, timing met (`soc_summary.txt`) |
| SHA-256 | cả 4 file khớp `SHA256SUMS.txt` của nhánh `bitstream/780af18-125MHz-perfexplore` |
| Bộ test | gói build 2026-12-12 20:43 cho RTL `780af18` (dùng lại, RTL không đổi), `f_board` trong manifest = 100 MHz |
| Thời gian chạy | 4.3 phút |

## Tóm tắt

| Scenario | Kết quả |
|---|---|
| soc_infra | 3 / 5 PASS (`b03_dualport`, `b05_clock` FAIL, xem dưới) |
| matrix_insn | 58 / 58 PASS |
| rv32if_insn | 64 / 64 PASS |
| xif | 6 / 6 PASS (case `XIF_BUS` chỉ có trong mô phỏng: SKIP) |
| system | 7 / 8 PASS (`t08_host_mreg` FAIL, xem dưới) |
| gemm_speedup | 10 / 10 PASS |
| random | 100 / 100 PASS |

- **310 / 313 test PASS.** Mọi test tính toán (lệnh ma trận, RV32I/F, CV-X-IF, chương trình hệ thống, GEMM, 100 chương trình ngẫu nhiên) đều đúng từng bit ở 125 MHz.
- **CYCLES board = mô phỏng: 255 / 255 test.**
- **So với bản 100 MHz** (`board-test/780af18-kv260-jtag-100MHz-20261213`): 258 / 261 test có cùng KQ và cùng số chu kỳ. Ba test khác là `b04_watchdog_irq`, `b05_clock`, `t08_host_mreg`; cả ba có CYCLES phụ thuộc thời điểm PS thao tác, không so với mô phỏng.
- **gemm_speedup:** số chu kỳ giống hệt bản 100 MHz (có core ma trận 12012, chỉ RV32IF 874347). Thời gian trong báo cáo vẫn tính theo Fmax của manifest (121.0 / 147.6 MHz), nên vẫn là 99.27 µs so với 5923.76 µs, x59.7. Nếu tính hệ có core ma trận ở đúng 125 MHz của bitstream này: 12012 / 125 MHz = 96.10 µs.
- Biên timing của bitstream rất mỏng (+0.009 ns) nhưng board chạy đúng toàn bộ test tính toán ở 125 MHz, không treo.

## Ba test FAIL: giới hạn của cách chạy và của bộ test, không phải lỗi phần cứng

- **`b05_clock`**: board đo được pl_clk0 = 0x1e584 kHz = **124.29 MHz** (lệch −0.57% so với 125 MHz, sai số do đo thời gian trên PC qua JTAG). Tức là clock chạy đúng 125 MHz. Test vẫn báo FAIL vì bộ test được build cho `f_board` = 100 MHz và khóa cứng ngưỡng **100 MHz ± 2%** (0x17ed0..0x18e70 kHz). Cần bộ test build với `F_BOARD = 125` thì test này mới đúng ngưỡng.
- **`b03_dualport`**: 3 / 4 case PASS (GPR, DMEM, TOP). Case `CONC` 0 / 3: PS phải đọc DMEM[0x300] 2 lần trong lúc vòng lặp của core đang chạy (140363 chu kỳ = 1.12 ms ở 125 MHz), nhưng mỗi lệnh JTAG mất khoảng 0.87 ms nên cả hai lần đọc đều đến sau khi vòng lặp xong (đọc được 20000 = giá trị cuối). Ở 100 MHz còn kịp 1 lần đọc (2 / 3), ở 125 MHz vòng lặp ngắn hơn nên không kịp lần nào.
- **`t08_host_mreg`**: 5 / 5 case dữ liệu PASS (422 / 422 điểm), nhưng STATUS báo timeout: PS ghi tr0 / tr1 qua MREG rồi bật cờ chậm hơn watchdog 2 000 000 chu kỳ (16 ms ở 125 MHz).

Hai test b03 / t08 cũng FAIL ở 100 MHz vì cùng lý do (độ trễ JTAG); trên Linux (`/dev/mem`, vài trăm ns mỗi lần truy cập) không gặp. Theo quyết định của người dùng, lần chạy này không chạy lại ở xung thấp.

## Lưu ý

- `psu_init` qua JTAG bỏ qua 8 lệnh USB và 1 lệnh chờ hết giờ (`0xFD40E3E4`, PS-GTR), SoC không dùng. SoC ID đọc được `0x4b4c544e` (KLTN).
- Bitstream build với board file `kr260_som`, chạy bình thường trên KV260.

## File

| File | Nội dung |
|---|---|
| `board_report.txt` | báo cáo đầy đủ |
| `board_results.json` | kết quả từng test, cột so khớp chu kỳ |
| `gemm_speedup_perf.csv` | 10 bài GEMM: chu kỳ, thời gian theo Fmax, số lần nhanh hơn |
| `matrix_insn_cycles.csv`, `system_cycles.csv`, `xif_cycles.csv` | chu kỳ từng lệnh / chương trình |
| `<scenario>/*.log` | log từng test (expected / actual) |
| `run_console.log` | output console của `jtag_run.py` |
| `soc_summary.txt` | bản sao báo cáo timing / tài nguyên của bitstream |
