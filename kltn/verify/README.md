# Verify — kiểm tra RTL RISC-V Matrix Extension (RV32IF + core ma trận)

Thư mục chia theo **khối được kiểm tra**. Mỗi khối có README riêng.

```
Verify/
├── README.md               # file này
├── run_verify.ps1          # chạy mọi testbench SV (matrix/sv + system/tb_*), ghi summary.log
├── summary.log             # bảng PASS/FAIL của run_verify.ps1
├── docs/                   # test_cases.xlsx (bảng case + kết quả RTL/RVME), rvme_encoding.tsv
│
├── matrix/                 # CORE MA TRẬN: test từng lệnh (scenario 1)
│   ├── sv/                 #   58 testbench SV, DUT = IP matrix_core_v2 (+ common/, tools/, rvme/)
│   └── ctest/              #   58 test C, chạy từng lệnh qua CPU trên SoC RV32IF + CV-X-IF
│
├── rv32if/                 # CPU RV32IF: test từng lệnh RV32I / RV32F (scenario 1) - phần của bạn cùng nhóm
│   ├── sv/
│   └── ctest/
│
├── system/                 # HỆ THỐNG RV32IF + core ma trận (scenario 2, 3)
│   ├── tb_system/          #   chương trình 99 lệnh (cả 58 lệnh ma trận), lockstep với mini ISS
│   ├── tb_top/             #   file top rv32if_matrix_microprocessor, 10 kịch bản T01-T10
│   └── bench/              #   10 bài GEMM: có core ma trận vs chỉ RV32IF
│
├── fpga/                   # GÓI NẠP KR260 cho cả 3 scenario (build trên PC, chạy board/ trên board)
└── archived/               # bản cũ, không dùng
```

## Test nào ở đâu

| Scenario | Nội dung | Mô phỏng (PC) | FPGA |
|---|---|---|---|
| 0 | Phần quanh SoC trên board: thanh ghi AXI4-Lite, BRAM qua AXI BRAM Controller, 2 cổng BRAM, IRQ, watchdog, clock | `fpga/tools/gen_board.py` (Icarus) + mô phỏng block design của board (`fpga/tools/bd_sim.py`) | `fpga/board/s0/` |
| 1 | Từng lệnh ma trận | `matrix/sv/<lệnh>/`, `matrix/ctest/tests/<lệnh>/` | `fpga/board/s1/` |
| 1 | Từng lệnh RV32I / RV32F | `rv32if/` | (chưa gộp vào `fpga/`) |
| 2 | Hệ thống RV32IF + core ma trận | `system/tb_system/`, `system/tb_top/`, `fpga/tools/gen_system.py` (thêm `t11_fpu_matrix`: FPU ↔ core ma trận) | `fpga/board/s2/` |
| 3 | Hiệu năng GEMM có / không có core ma trận | `system/bench/` | `fpga/board/s3/` |
| 4 | Chương trình ngẫu nhiên: lệnh RV32I / RV32F / ma trận ngẫu nhiên + dữ liệu ngẫu nhiên (100 chương trình × 200 lệnh) | `fpga/tools/gen_random.py` (golden ISS) | `fpga/board/s4/` |

Mọi job của `fpga/board/` (scenario 0-4) còn chạy được trên **block design của board** (Vivado xsim, PS = VIP,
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
python Verify\matrix\ctest\tools\run_ctests.py --no-excel                # 58 test C lệnh ma trận trên SoC
python Verify\system\bench\run_bench.py --f-soc 105.4 --f-cpu 154.2      # GEMM có / không core ma trận
python Verify\fpga\tools\build_fpga.py -j 6                              # gói board/ + sim_report.txt (~10 phút)
```

Thư mục `build/` trong mỗi phần là file sinh ra khi chạy; xóa được, chạy lại sẽ sinh lại.

## Quy ước khi thêm test

- Test **một khối** đặt trong khối đó: `<khối>/sv/` cho testbench SystemVerilog, `<khối>/ctest/` cho chương trình C chạy trên SoC.
- Test có **cả CPU lẫn core ma trận** đặt trong `system/`.
- Thứ cần nạp xuống board đặt trong `fpga/` (sinh từ các phần trên bằng `fpga/tools/build_fpga.py`).
- Script tìm nhau bằng đường dẫn tương đối theo cấu trúc trên (vd. `fpga` đọc `matrix/ctest` và `system/bench`). Đổi tên hoặc di chuyển thư mục thì phải sửa các script đó.
