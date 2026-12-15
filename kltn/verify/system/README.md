# Verify/system — hệ thống RV32IF + core ma trận

Testbench và benchmark cho cả hệ thống: CPU RV32IF và core ma trận chạy chung một chương trình.
Test từng khối riêng nằm ở `Verify/matrix/` (core ma trận) và `Verify/rv32if/` (CPU).
Gói nạp FPGA cho scenario `system` và `gemm_speedup` dùng lại chương trình của thư mục này (`Verify/fpga/`).

## Cấu trúc

```
system/
├── tb_system/              # testbench hệ thống, lockstep với mini ISS
│   ├── tb_system.sv
│   ├── matrix_iss.svh      # mini ISS (scalar + 58 lệnh ma trận) làm golden
│   ├── system_test.log             # chế độ mặc định
│   ├── system_test_workaround.log  # chế độ FETCH_WORKAROUND
│   └── dut_trace.txt
├── tb_top/                 # testbench file top rv32if_matrix_microprocessor (10 kịch bản)
│   ├── tb_top.sv
│   ├── rv32if_asm.svh      # hàm mã hóa lệnh RV32I/F + ma trận dùng chung
│   └── top_test.log
└── bench/                  # GEMM: có core ma trận vs chỉ RV32IF (scenario gemm_speedup)
    ├── run_bench.py
    ├── results.csv, bench.log
    └── build/              # sinh khi chạy
```

`tb_system` và `tb_top` được chạy bởi `Verify/run_verify.ps1` (cùng với 58 testbench lệnh):

```powershell
powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1 -SystemOnly
```

## Testbench hệ thống (`tb_system/`)

- **DUT**: `rv32i_matrix_microprocessor` (CPU pipeline 5 tầng + core ma trận + bộ nhớ lệnh/dữ liệu 1 KB).
- **Chương trình**: 99 lệnh, gồm **cả 58 lệnh ma trận** (68 lần dùng) và 31 lệnh scalar (addi, lui, add, xori, sw, lw). Luồng chương trình: cấu hình → load → nhân int8 → store → 22 lệnh element-wise → misc/trao đổi GPR → FP32 (mfmacc + 5 lệnh EW) → tile chưa đầy, cấu hình bằng thanh ghi → CPU đọc lại kết quả bằng lw → 2 lệnh ma trận giống hệt nhau liên tiếp.
- **Kiểm tra lockstep theo lệnh commit**:
  - Lệnh ma trận commit khi có `matrix_done`; lệnh scalar commit khi tới tầng WB.
  - Mỗi lần commit được đối chiếu với chương trình: lệnh bị bỏ qua hoặc bị thực thi lặp đều được đánh dấu FAIL.
  - Mini ISS chạy theo đúng luồng lệnh DUT thực thi rồi so sánh thanh ghi ma trận, CSR, toàn bộ bộ nhớ và GPR. Sau mỗi lỗi, ISS được đồng bộ lại để một lỗi không làm sai dây chuyền các lệnh sau.
  - Cuối chương trình, trạng thái của DUT được so với một lần chạy ISS **lý tưởng** theo đúng thứ tự chương trình.
- **Hai chế độ chạy**:
  - Mặc định: chương trình viết tự nhiên, phản ánh đúng hành vi hệ thống hiện tại.
  - `+define+FETCH_WORKAROUND`: chèn NOP quanh các chuỗi lệnh ma trận để lệnh bị mất hoặc bị lặp do lỗi fetch (lỗi 1 bên dưới) chỉ là NOP. Chế độ này dùng để kiểm tra phần còn lại của hệ thống.

## Testbench file top (`tb_top/`)

- **DUT**: `rv32if_matrix_microprocessor` (file top: `core_matrix` = CPU RV32IF nối thẳng với `matrix_core_v2`, + IMEM/DMEM 1 KB).
- **Cách chạy mỗi kịch bản**: giữ `rst = 0`, nạp chương trình + dữ liệu vào IMEM/DMEM (hierarchical), thả reset, chạy tới khi `jal x0, 0` tới WB và `matrix_busy = 0`, rồi so GPR/FPR/DMEM, thanh ghi ma trận (đọc qua **cổng host của top**), CSR tile (cổng debug), số xung `matrix_done` với giá trị tính trong testbench.
- **10 kịch bản**: T01 RV32I ALU, T02 load/store byte/half/word, T03 branch/jal/jalr/vòng lặp, T04 RV32F (FMA, div/sqrt, cvt nhiều chế độ làm tròn, fclass, fcsr/fflags), T05 GEMM int8 4x4x16 bằng chương trình + `lw` ngay sau `msce32` + `mmovw.x.m` → lệnh scalar phụ thuộc, T06 GEMM FP32 + `mfadd.s.mm` + lệnh F dùng kết quả, T07 GEMM K=64 trong vòng lặp + `madd/mdupw/mmovw.m.x`, T08 cổng host ghi tr0/tr1 khi CPU đang chờ cờ, T09 reset giữa lúc core ma trận đang chạy, T10 tile vượt giới hạn (no-op, CPU không treo) + 2 `mmacc` giống hệt liên tiếp.
- Hàm mã hóa lệnh dùng chung nằm ở `tb_top/rv32if_asm.svh` (cũng dùng cho testbench FPGA `Source_code/fpga/kr260/tb/tb_kr260_programs.sv`).
- Log: `tb_top/top_test.log`. Đơn vị đếm là **điểm kiểm tra** (326), không phải số lệnh.

## Benchmark GEMM: có core ma trận so với chỉ RV32IF (`bench/`)

`bench/run_bench.py`: 10 bài `sw/matrix` của repo (cùng kích thước, cùng dữ liệu `random.Random(1)`
như `kltn/scripts/run_matrix_sw.py`). Mỗi bài build 2 chương trình từ **cùng một file C** `sw/matrix/matmul_gemm.c` (macro `GEMM_MATRIX` chọn bản), dịch bằng `gcc -S` ra `asm/matmul_gemm_matrix.s` (lệnh ma trận
bằng mnemonic qua CV-X-IF, không viết tay) và `asm/matmul_gemm_scalar.s` (chỉ RV32IF: int8 nhân bằng
`__mulsi3` trong `asm/mulsi3.S` vì core không có M, fp32 một `fmadd.s` / tích); build chỉ hợp dịch hai file `.s` đã commit (sinh lại: `sw/matrix/asm/gen_gemm_asm.py`). Cả hai chạy trên SoC (`Verify/matrix/ctest/tb/tb_ctest_soc.sv`, dùng chung bộ chạy của `matrix/ctest`), so C từng bit, đo `CYCLES`.
Thời gian = chu kỳ / tần số, với `--f-soc` (Fmax SoC có core ma trận) và `--f-cpu` (Fmax RV32IF một mình).

```powershell
python Verify\system\bench\run_bench.py --f-soc 121.0 --f-cpu 147.6
```
Kết quả: `bench/bench.log`, `bench/results.csv`, chương trình trong `bench/build/<bài>/{matrix,scalar}/`.
