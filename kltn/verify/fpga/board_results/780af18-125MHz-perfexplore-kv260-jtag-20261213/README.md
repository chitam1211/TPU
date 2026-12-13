# Kết quả chạy board: bitstream 780af18-125MHz-perfexplore, KV260, JTAG, pl_clk0 125 MHz (2026-12-13, bộ test 667126d)

Lần chạy đầy đủ 7 scenario của `verify/fpga/board/fpga_run.py` trên phần cứng thật, với bitstream `kltn/fpga/soc_xif/bitstreams/780af18_125MHz_perfexplore/` của nhánh này. Báo cáo này thay báo cáo của lần chạy trước (commit `547a021`, 310 / 313 PASS); bản cũ vẫn xem được trong lịch sử git.

## Cấu hình

| Mục | Giá trị |
|---|---|
| Board | Kria KV260 (K26 SOM, `xck26-sfvc784-2LV-c`) |
| Cách chạy | bare-metal qua JTAG (XSCT 2022.1, `jtag_run.py --clk-mhz 125`), không có Linux: rst, nạp bitstream, `psu_init` từ `.xsa`, nhả reset PL |
| pl_clk0 | 125.00 MHz (IOPLL 1000 MHz / 8, `PL0_REF_CTRL = 0x01010800`); `b05_clock` đo trên board nằm trong 125 MHz ± 2% |
| Bitstream | RTL `780af18`, chu kỳ 8.0 ns không uncertainty, strategy `Performance_Explore`, WNS +0.009 ns, WHS +0.010 ns, timing met (`soc_summary.txt`); không đổi so với lần trước |
| SHA-256 | cả 4 file khớp `SHA256SUMS.txt` |
| Bộ test | commit `667126d` (sửa `build_fpga.py`, `gen_board.py`, `gen_system.py`): `F_BOARD` = 125, chỉ build lại `b03_dualport`, `b05_clock`, `t08_host_mreg` (`build_fpga.py --scenario soc_infra system --only ...`, iverilog 12.0, mô phỏng 3 / 3 PASS, `build_console.log`); 310 test còn lại giữ nguyên gói build 2026-12-12 20:43 cho RTL `780af18`. `f_board` trong manifest = 125 MHz |
| Thời gian chạy | 4.0 phút |

## Tóm tắt

| Scenario | Kết quả |
|---|---|
| soc_infra | 5 / 5 PASS |
| matrix_insn | 58 / 58 PASS |
| rv32if_insn | 64 / 64 PASS |
| xif | 6 / 6 PASS (case `XIF_BUS` chỉ có trong mô phỏng: SKIP) |
| system | 8 / 8 PASS |
| gemm_speedup | 10 / 10 PASS |
| random | 100 / 100 PASS |

- **313 / 313 test PASS, KẾT QUẢ CHUNG: PASS.**
- **CYCLES board = mô phỏng: 255 / 255 test** (không so: soc_infra và `t08_host_mreg`, phụ thuộc thời điểm PS thao tác). Giống lần chạy trước.
- **gemm_speedup:** có core ma trận 12012 chu kỳ, chỉ RV32IF 874347 chu kỳ (giống lần trước và bản 100 MHz). Theo Fmax của manifest (121.0 / 147.6 MHz): 99.27 µs so với 5923.76 µs, x59.7, giảm 98.32%. Nếu tính hệ có core ma trận ở đúng 125 MHz của bitstream này: 12012 / 125 MHz = 96.10 µs.

## Ba test FAIL ở lần trước, nay PASS

| Test | Lần trước (bộ test 100 MHz) | Sửa ở `667126d` | Lần này |
|---|---|---|---|
| `b05_clock` | FAIL: ngưỡng khóa cứng 100 MHz ± 2% | ngưỡng theo `F_BOARD`: 125 MHz ± 2% (122500..127500 kHz) | PASS 1 / 1 |
| `b03_dualport` | FAIL case `CONC` 0 / 3: vòng lặp 20000 lần (1.12 ms) xong trước khi PS đọc qua JTAG | N = 100000, watchdog 4 000 000 chu kỳ | PASS 4 / 4; PS đọc được giá trị giữa chừng mid1 = 0x7708, mid2 = 0x11243; CYCLES 700363 = mô phỏng |
| `t08_host_mreg` | FAIL: dữ liệu 5 / 5 đúng nhưng watchdog 2 000 000 chu kỳ (16 ms) cắt trước khi PS ghi xong MREG qua JTAG | watchdog 20 000 000 chu kỳ (160 ms) | PASS 5 / 5 (422 / 422 điểm), chạy 5 032 484 chu kỳ (40 ms) |

Cả ba lần FAIL trước đều do bộ test (ngưỡng 100 MHz, thời gian chờ ngắn so với độ trễ JTAG khoảng 0.87 ms mỗi lần truy cập AXI), không phải lỗi phần cứng. Các test khác cho cùng kết quả và cùng số chu kỳ như lần trước.

## Lưu ý

- `psu_init` qua JTAG bỏ qua 8 lệnh USB và 1 lệnh chờ hết giờ (`0xFD40E3E4`, PS-GTR), SoC không dùng. SoC ID đọc được `0x4b4c544e` (KLTN).
- Bitstream build với board file `kr260_som`, chạy bình thường trên KV260.
- iverilog 13.0 không dịch được testbench (lỗi "This assignment requires an explicit cast" ở `matrix_xif_adapter.sv:183,186` và `matrix_ew_fp.sv:282`, gán toán tử 3 ngôi vào biến enum); dùng iverilog 12.0, RTL không sửa.

## File

| File | Nội dung |
|---|---|
| `board_report.txt` | báo cáo đầy đủ |
| `board_results.json` | kết quả từng test, cột so khớp chu kỳ |
| `gemm_speedup_perf.csv` | 10 bài GEMM: chu kỳ, thời gian theo Fmax, số lần nhanh hơn |
| `matrix_insn_cycles.csv`, `system_cycles.csv`, `xif_cycles.csv` | chu kỳ từng lệnh / chương trình |
| `<scenario>/*.log` | log từng test (expected / actual) |
| `run_console.log` | output console của `jtag_run.py` |
| `build_console.log` | output của `build_fpga.py` khi build lại 3 test |
| `soc_summary.txt` | bản sao báo cáo timing / tài nguyên của bitstream |
