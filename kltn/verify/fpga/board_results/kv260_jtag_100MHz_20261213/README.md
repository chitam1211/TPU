# Kết quả chạy board: KV260, JTAG, pl_clk0 100 MHz (2026-12-13)

Lần chạy đầy đủ 7 scenario của `verify/fpga/board/fpga_run.py` trên phần cứng thật.

## Cấu hình

| Mục | Giá trị |
|---|---|
| Board | Kria KV260 (K26 SOM, `xck26-sfvc784-2LV-c`) |
| Cách chạy | bare-metal qua JTAG (XSCT 2022.1, `jtag_run.py`), không có Linux: rst, nạp bitstream, `psu_init` từ `.xsa`, nhả reset PL |
| pl_clk0 | 100.00 MHz (IOPLL 1000 MHz / 10) |
| Bitstream | `20261212_210654_soc_xif_full_120MHz_eff`, board file `kr260_som`, ràng buộc 8.3 ns (`-Uncertainty 1.7`), WNS +0.037 ns, WHS +0.011 ns (xem `BUILD_INFO.txt`) |
| SHA-256 `.bin` | `b63e977dc5d1d288...` (khớp bản bàn giao) |
| RTL | nhánh `SoC` @ `780af18` |
| Gói test | build 2026-12-12 20:43 |
| Thời gian chạy | 4.4 phút |

## Tóm tắt

| Scenario | Kết quả |
|---|---|
| soc_infra | 4 / 5 PASS (`b03_dualport` FAIL, xem dưới) |
| matrix_insn | 58 / 58 PASS |
| rv32if_insn | 64 / 64 PASS (37 RV32I + 27 RV32F) |
| xif | 6 / 6 PASS (case `XIF_BUS` chỉ có trong mô phỏng: SKIP) |
| system | 7 / 8 PASS (`t08_host_mreg` FAIL, xem dưới) |
| gemm_speedup | 10 / 10 PASS |
| random | 100 / 100 PASS |

- **311 / 313 test PASS.**
- **CYCLES board = mô phỏng: 255 / 255 test.** soc_infra và t08 không so vì số chu kỳ phụ thuộc thời điểm PS thao tác.
- **gemm_speedup:** tổng 10 bài, có core ma trận 12012 chu kỳ = 99.27 µs @ 121.0 MHz, chỉ RV32IF 874347 chu kỳ = 5923.76 µs @ 147.6 MHz, **nhanh hơn x59.7, giảm 98.32%**. Bài lợi ít nhất `f32_5x7x9`: x3.6 (giảm 72.5%). Chi tiết: `gemm_speedup_perf.csv`.
- Case `IRQ_PIN` (dây `pl_ps_irq0` tới GIC) của `b01_regs` / `b04_watchdog_irq`: SKIP, vì không có Linux để đọc chân ngắt. Thanh ghi IRQ_STATUS trong PL vẫn được kiểm tra và PASS.

## Hai test FAIL: do độ trễ JTAG, không phải lỗi phần cứng

Hai test này kiểm tra PS thao tác **trong lúc core đang chạy**. Khi chạy qua JTAG, "PS" là máy tính: mỗi lần đọc/ghi AXI đi qua USB-JTAG mất khoảng 0.87 ms (trên Linux `/dev/mem` chỉ vài trăm ns). Trong một lượt JTAG như vậy, core chạy được khoảng 87 000 chu kỳ.

- **`b03_dualport`**: 3 / 4 case PASS (GPR, DMEM, TOP). Case `CONC` sai 2/3 điểm: PS phải đọc DMEM[0x300] 2 lần trong vòng lặp 1.4 ms của core, nhưng lần đọc thứ hai đến sau khi vòng lặp đã kết thúc. Số chu kỳ 140363 = mô phỏng.
- **`t08_host_mreg`**: 5 / 5 case dữ liệu PASS (422 / 422 điểm), nhưng STATUS báo timeout: PS cần khoảng 47 ms để ghi tr0 / tr1 qua MREG rồi bật cờ, vượt watchdog 2 000 000 chu kỳ = 20 ms.

Lần đo trước bằng `probe_jtag` (cùng board, cùng bitstream) cho thấy cả hai PASS khi hạ pl_clk0: b03 PASS từ 50 MHz trở xuống, t08 PASS từ 20 MHz trở xuống. Lần chạy này chỉ chạy ở 100 MHz, không chạy lại ở xung thấp.

## Lưu ý

- Số chu kỳ gemm_speedup trong bàn giao (matrix 12068, scalar 875039, x59.4, 99.74 µs / 5928.45 µs) khác kết quả board ở đây (12012 / 874347, x59.7). Board khớp từng chu kỳ với mô phỏng đi kèm gói test; manifest của gói ghi RTL `780af18` "có thay đổi chưa commit trong rtl/". Cần đối chiếu lại số liệu mô phỏng nào là bản chính thức.
- `psu_init` qua JTAG bỏ qua 8 lệnh USB và 1 lệnh chờ hết giờ (`0xFD40E3E4`, khối SERDES/PS-GTR), SoC không dùng. SoC ID đọc được `0x4b4c544e` (KLTN).
- Bitstream build với board file `kr260_som` nhưng chạy bình thường trên KV260 (cùng K26 SOM).

## File

| File | Nội dung |
|---|---|
| `board_report.txt` | báo cáo đầy đủ |
| `board_results.json` | kết quả từng test, cột so khớp chu kỳ |
| `gemm_speedup_perf.csv` | 10 bài GEMM: chu kỳ, thời gian theo Fmax, số lần nhanh hơn |
| `matrix_insn_cycles.csv`, `system_cycles.csv`, `xif_cycles.csv` | chu kỳ từng lệnh / chương trình |
| `<scenario>/*.log` | log từng test (expected / actual) |
| `run_full_100MHz.log` | output console của `jtag_run.py` |
| `BUILD_INFO.txt` | thông tin build bitstream |
