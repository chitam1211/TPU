# Verify — kiểm tra RTL RISC-V Matrix Extension (RV32IF + core ma trận)

Thư mục chia theo **khối được kiểm tra**. Mỗi khối có README riêng.

```
Verify/
├── README.md               # file này
├── run_verify.ps1          # chạy mọi testbench SV (matrix/sv + system/tb_*), ghi summary.log
├── summary.log             # bảng PASS/FAIL của run_verify.ps1
├── docs/                   # test_cases.xlsx (bảng case + kết quả RTL/RVME), rvme_encoding.tsv
│
├── matrix/                 # CORE MA TRẬN: test từng lệnh (scenario matrix_insn)
│   ├── sv/                 #   58 testbench SV, DUT = IP matrix_core_v2 (+ common/, tools/, rvme/)
│   └── ctest/              #   58 test C (dịch sẵn ra asm bằng gcc -S), chạy từng lệnh qua CPU trên SoC RV32IF + CV-X-IF
│
├── rv32if/                 # CPU RV32IF: test từng lệnh RV32I / RV32F (scenario rv32if_insn) - bạn cùng nhóm viết
│   ├── sv/
│   └── ctest/              #   64 test C (dịch sẵn ra asm bằng gcc -S) (37 RV32I, 26 RV32F, fcsr), từ nhánh fpga-architecture b0795eb
│
├── system/                 # HỆ THỐNG RV32IF + core ma trận (scenario system, gemm_speedup)
│   ├── tb_system/          #   chương trình 99 lệnh (cả 58 lệnh ma trận), lockstep với mini ISS
│   ├── tb_top/             #   file top rv32if_matrix_microprocessor, 10 kịch bản T01-T10
│   └── bench/              #   10 bài GEMM: có core ma trận vs chỉ RV32IF
│
├── fpga/                   # GÓI NẠP KR260 cho cả 6 scenario (build trên PC, chạy board/ trên board)
└── archived/               # bản cũ, không dùng
```

## Test nào ở đâu

| Scenario | Nội dung | Mô phỏng (PC) | FPGA |
|---|---|---|---|
| `soc_infra` | Phần quanh SoC trên board: thanh ghi AXI4-Lite, BRAM qua AXI BRAM Controller, 2 cổng BRAM, IRQ, watchdog, clock | `fpga/tools/gen_board.py` (Icarus) + mô phỏng block design của board (`fpga/tools/bd_sim.py`) | `fpga/board/soc_infra/` |
| `matrix_insn` | Từng lệnh ma trận | `matrix/sv/<lệnh>/`, `matrix/ctest/tests/<lệnh>/` | `fpga/board/matrix_insn/` |
| `rv32if_insn` | Từng lệnh RV32I / RV32F (kết quả + `fflags`) | `rv32if/ctest/tests/<lệnh>/` (bạn cùng nhóm viết) | `fpga/board/rv32if_insn/` |
| `system` | Hệ thống RV32IF + core ma trận | `system/tb_system/`, `system/tb_top/`, `fpga/tools/gen_system.py` (thêm `t11_fpu_matrix`: FPU ↔ core ma trận) | `fpga/board/system/` |
| `gemm_speedup` | Hiệu năng GEMM có / không có core ma trận | `system/bench/` | `fpga/board/gemm_speedup/` |
| `random` | Chương trình ngẫu nhiên theo 7 nhóm trọng tâm (`mix`, `int8_mac`, `fp32_mac`, `ew`, `tile_cfg`, `hazard`, `branch`): lệnh RV32I / RV32F / ma trận + dữ liệu ngẫu nhiên (100 chương trình × 200 lệnh) | `fpga/tools/gen_random.py` (golden ISS) | `fpga/board/random/` |

Mọi job của `fpga/board/` (cả 6 scenario) còn chạy được trên **block design của board** (Vivado xsim, PS = VIP,
SmartConnect / AXI BRAM Controller / BMG / proc_sys_reset là IP thật): `python Verify\fpga\tools\bd_sim.py`.

## RTL mà mỗi phần chạy

| Phần | RTL |
|---|---|
| `matrix/sv`, `system/tb_system`, `system/tb_top` | `Source_code/rme_rtl` (CPU nối thẳng core ma trận, không CV-X-IF) |
| `matrix/ctest`, `system/bench`, `fpga` | repo `C:\D\EA+\github\kltn`: SoC `rv32if_xif_soc` (CV-X-IF), đúng RTL của bitstream |

## Chạy

```powershell
cd C:\D\EA+\KLTN
powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1          # testbench SV: matrix/sv + system/tb_* (~30 s)
python Verify\matrix\ctest\tools\run_ctests.py --no-excel                # 58 test lệnh ma trận trên SoC (build từ test.s)
python Verify\system\bench\run_bench.py --f-soc 121.0 --f-cpu 147.6      # GEMM có / không core ma trận
python Verify\fpga\tools\build_fpga.py -j 6                              # gói board/ + sim_report.txt (~10 phút)
```

Thư mục `build/` trong mỗi phần là file sinh ra khi chạy; xóa được, chạy lại sẽ sinh lại.

## Quy ước khi thêm test

- Test **một khối** đặt trong khối đó: `<khối>/sv/` cho testbench SystemVerilog, `<khối>/ctest/` cho chương trình C chạy trên SoC (dịch sẵn ra asm `test.s` bằng `gcc -S`, build chỉ assemble + link).
- Test có **cả CPU lẫn core ma trận** đặt trong `system/`.
- Thứ cần nạp xuống board đặt trong `fpga/` (sinh từ các phần trên bằng `fpga/tools/build_fpga.py`).
- Script tìm nhau bằng đường dẫn tương đối theo cấu trúc trên (vd. `fpga` đọc `matrix/ctest` và `system/bench`). Đổi tên hoặc di chuyển thư mục thì phải sửa các script đó.
