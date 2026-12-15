# Verify/matrix/ctest — test C (dịch sẵn ra asm) cho từng lệnh ma trận trên SoC RV32IF – CV-X-IF – Matrix

Mỗi lệnh có 1 chương trình C (`test.c`, lệnh ma trận viết bằng tên lệnh, vd. `madd.w.mm acc0, acc1, acc2`, trong inline asm) được dịch sẵn ra asm `test.s` bằng
`riscv64-unknown-elf-gcc -S`; test.s được commit và là nguồn build (chỉ assemble + link, không dịch C lúc build). Chạy trên SoC `rv32if_xif_soc` của nhánh `SoC` trong repo
(`C:\D\EA+\github\kltn\rtl\core_matrix_xif\`): CPU RV32IF (`core_if_xif`, XIF = 1) → CV-X-IF →
core ma trận (`matrix_xif_coproc` = `matrix_xif_adapter` + `matrix_core_v2` của `matrix_if_xif`),
thanh ghi AXI4-Lite, IMEM 16 KB + DMEM 64 KB. Các case normal / edge giống testbench SV của lệnh đó
trong `Verify/matrix/sv/<lệnh>/`. Khác testbench SV (đóng vai CPU, cấp lệnh thẳng vào `matrix_core_v2`), ở đây
lệnh đi qua toàn hệ: fetch, giải mã, issue / commit / result CV-X-IF, yêu cầu bộ nhớ qua giao diện
memory của XIF và cổng dữ liệu của CPU, BRAM, khối thanh ghi và halt của SoC.

| | |
|---|---|
| Lệnh ma trận | 58 (7 config, 10 load/store, 5 matmul, 22 element-wise int, 5 element-wise FP, 9 MISC) |
| Tổng | 58 chương trình, 582 case |

Test RV32I / RV32F (CPU) không nằm ở đây: thuộc `Verify/rv32if/`.

## Thư mục

| Đường dẫn | Nội dung |
|---|---|
| `tools/gen_ctests.py` | định nghĩa case của 58 lệnh, sinh `tests/<lệnh>/test.c` + `expect.json` và `runtime/ctest.{h,c}` |
| `tools/gen_asm.py` | dịch `test.c` / `ctest.c` ra `test.s` / `ctest.s` bằng `gcc -S` (dòng đầu file ghi lệnh đã dùng); chạy lại sau mỗi lần sinh test.c |
| `tools/ctgen.py` | encoder lệnh, **golden model ma trận** (cùng ngữ nghĩa `Verify/matrix/sv/common/tb_matrix_pkg.sv`, `Verify/system/tb_system/matrix_iss.svh`), sinh code C |
| `tools/fp32_ref.py` | golden FP32 chính xác cho lệnh ma trận FP (bản sao `kltn/scripts/fp32_ref.py` của repo); `Verify/fpga` cũng dùng |
| `tools/run_ctests.py` | biên dịch (RISC-V GCC) + mô phỏng SoC (Icarus) + so sánh + log + `results.json` + ghi Excel |
| `tools/update_excel.py` | ghi `results.json` vào `Documents/instruction_lists.xlsx` |
| `runtime/` | `start.S`, `link.ld` (bản đồ bộ nhớ SoC), `ctest.h`, `ctest.c` (sinh tự động), `ctest.s` (`gcc -S` của ctest.c, nguồn build) |
| `tb/tb_ctest_soc.sv` | testbench: `rv32if_xif_soc` + 2 `bram_tdp_model` (thay BRAM IP), đóng vai PS qua AXI4-Lite |
| `tests/<lệnh>/` | `test.c` (nguồn), `test.s` (`gcc -S`, nguồn build), `expect.json` (sinh tự động); sau khi chạy: `<lệnh>.log` |
| `build/<lệnh>/` | `prog.elf`, `image.hex`, `prog.dis` (+ `sim.log` sau khi chạy) |

RTL không copy về đây: `run_ctests.py` lấy trực tiếp từ repo (phải checkout nhánh `SoC`), cùng danh
sách file với `kltn/tb/soc_xif/run.sh` (kể cả `kltn/tb/soc_xif/bram_tdp_model.v`).

## Bản đồ bộ nhớ (giống `kltn/sw/matrix` và `soc_host.py`)

| Địa chỉ | Nội dung |
|---|---|
| `0x0000-0x3EFF` | code (IMEM 16 KB, core lấy lệnh theo `pc[13:0]`) |
| `0x3FF0` | TOHOST (`TOHOST_ADDR` của SoC → thanh ghi `EXIT_CODE`) |
| `0x4000-0xDFFF` | `.rodata` / `.data` / `.bss` (DMEM 64 KB, địa chỉ `[15:0]`), `ct_out` ở đây |
| `0xE000-0xFFFF` | stack (`sp = 0x10000`) |

Cùng 1 file `image.hex` (1 word / dòng từ địa chỉ 0) nạp vào IMEM (các word dưới 16 KB) và DMEM
(toàn bộ), như `Soc.load()` của `kltn/fpga/soc_xif/sw/soc_host.py`, nên chạy được cả trên board:
`sudo python3 soc_host.py --image image.hex --dump 0x<ct_out>:0x<ct_out + 4*out_words>`.

## Cách một test chạy

1. `start.S`: đặt stack, xóa `.bss`, gọi `main`, ghi 1 vào TOHOST, rồi `jal x0,0` → `halt_detect` của
   SoC báo halted → IRQ done.
2. Mỗi case: nạp thanh ghi ma trận bằng `mlae32` / `mlce32` (tile 4x4x4) từ mảng hằng, cấu hình tile
   (`msettile*i`), chạy **đúng lệnh cần kiểm tra** (mnemonic, rs1 = t0, rs2 = t1), rồi ghi ra `ct_out[]`:
   8 thanh ghi ma trận (`msae32` / `msce32`), GPR kết quả (`mmovw.x.m`), vùng nhớ đích (store, probe).
   `ct_out[0]` = số case đã chạy xong.
3. Testbench làm như PS: `CTRL = 0`, `IRQ_EN = 3`, `MAX_CYCLES`, `CTRL = 1`, chờ `irq`, đọc `STATUS`,
   `CYCLES`, `EXIT_CODE`, `MDONE_CNT`, `PC`, rồi đọc `ct_out` trong DMEM.
4. Golden model Python mô phỏng **đúng chuỗi lệnh đó** (kể cả lệnh nạp / ghi phụ trợ) và ghi giá trị
   mong đợi + mặt nạ "care" vào `expect.json` (bit care = 0: phần tử ngoài tile, agnostic theo đặc tả).

Test PASS khi mọi case đúng **và** SoC báo halted, không timeout, `EXIT_CODE` = 1.

Khác testbench SV (do chạy trên CPU):
- `mlae32`, `mlce32`, `msae32`, `msce32`, `msettile*i` là điều kiện để mọi test chạy đúng; nếu chúng
  lỗi thì nhiều test cùng FAIL — xem test của chính các lệnh đó trước.
- CSR tile không đọc được từ CPU: test `msettile*` / `mrelease` kiểm tra gián tiếp bằng lệnh store
  "probe" (`msce32 acc0`, `msae8 tr0`) — số hàng / cột được ghi phải đúng CSR mới; giá trị vượt giới
  hạn (kể cả 65538, 0xFFFFFFFF) → store illegal, không ghi gì.
- fflags của core ma trận (xmfflags) không đọc được từ CPU → test ma trận FP chỉ so giá trị.
- "DUT từ chối" = coprocessor trả `accept = 0` trên CV-X-IF, CPU cho lệnh đi qua như NOP (không có
  ngoại lệ illegal instruction), trạng thái không đổi.
- `mmovw.x.m`: rd x5 / x8 của testbench SV đổi thành x7 / x29 (x5, x6 = t0, t1 chứa rs1 / rs2).
- Load / store: mỗi case dùng vùng nhớ **2 KB** (testbench SV: 4 KB), lấp đầy 0xA5 trước lệnh store
  và kiểm tra cả 2 KB; case 07 đặt base ở cuối vùng (`+0x7C0..+0x7FF`). 12 vùng 4 KB không vừa DMEM 64 KB.

## Chạy

Yêu cầu: repo `C:\D\EA+\github` ở nhánh `SoC`; RISC-V GCC trong WSL (`gcc-riscv64-unknown-elf`, đã
cài; dùng để `gcc -S` ở bước gen_asm.py, còn lúc build chỉ làm assembler + linker); Icarus Verilog 12 (`C:\msys64\ucrt64\bin`); Python có `openpyxl` (Python Windows đã có) để ghi Excel.

```powershell
cd C:\D\EA+\KLTN
python Verify\matrix\ctest\tools\run_ctests.py                     # 58 test trên SoC, BRAM WRITE_FIRST
python Verify\matrix\ctest\tools\run_ctests.py madd.w.mm mfmacc.s  # vài test
python Verify\matrix\ctest\tools\run_ctests.py --bram no_change    # cổng BRAM NO_CHANGE (như run.sh chạy lần 2)
python Verify\matrix\ctest\tools\run_ctests.py --repo D:\khac\kltn # repo ở chỗ khác
python Verify\matrix\ctest\tools\run_ctests.py --no-excel          # không ghi Excel
python Verify\matrix\ctest\tools\run_ctests.py --build-only        # chỉ biên dịch C
python Verify\matrix\ctest\tools\update_excel.py                   # ghi lại Excel từ results.json
```

Kết quả: `tests/<lệnh>/<lệnh>.log` (PASS/FAIL từng case, từng word sai: expected / actual),
`summary.log`, `results.json`.

## Ghi vào `Documents/instruction_lists.xlsx`

Mỗi lần chạy (trừ `--no-excel`), thêm / cập nhật các cột, không đụng nội dung có sẵn:

| Sheet | Dòng | Cột |
|---|---|---|
| `Lệnh matrix` | theo tên lệnh ở cột C | F `C test` (PASS xanh / FAIL đỏ), G `Case PASS / tổng`, H `Điểm kiểm tra đúng / tổng`, I `Chu kỳ`, J `Ngày chạy (RTL)` |

Cột "Ngày chạy (RTL)" ghi `soc_xif` (hoặc `soc_xif, BRAM no_change`). Nếu file đang mở trong Excel,
script báo lỗi và dừng (không tạo file khác); đóng file rồi chạy `update_excel.py`.

## Benchmark GEMM

Đã chuyển sang `Verify/system/bench/` (xem `Verify/system/README.md`): bench chạy RV32IF + core ma trận, không phải test từng lệnh.

## Sinh lại test

```powershell
python Verify\matrix\ctest\tools\gen_ctests.py              # GHI ĐÈ tests/*/test.c, expect.json, runtime/ctest.{h,c}
python Verify\matrix\ctest\tools\gen_asm.py                # gcc -S: test.c -> test.s (+ ctest.s, và 64 test của rv32if); chạy sau gen_ctests.py
python Verify\matrix\ctest\tools\gen_ctests.py mmacc.w.b    # 1 lệnh
```
Dữ liệu ngẫu nhiên có seed cố định theo tên lệnh nên sinh lại cho cùng kết quả.

## Lệnh ma trận viết bằng tên lệnh (`matrix_insn.inc`)

gcc không biết lệnh ma trận, nên trong `test.c` / `ctest.c` (và `kltn/sw/matrix/matmul_gemm.c` / `matrix_mn.h` của GEMM) lệnh viết bằng
**macro GNU as** trong `kltn/sw/matrix/asm/matrix_insn.inc`, mỗi macro sinh đúng 1 `.word`:

```
__asm__(".include \"matrix_insn.inc\"");     /* đầu test.c, ctest.c; trong file .S / .s: .include "matrix_insn.inc" */
madd.w.mm acc0, acc1, acc2    mlae32 tr0, (t0), t1    msettilemi 4    mmovw.x.m a0, acc1, t0    mmacc.w.b acc0, tr1, tr0
```

Mã hóa chỉ có **một nguồn**: các hàm `enc_*` và bảng `MNEMONICS` (58 lệnh) trong `tools/ctgen.py`. `matrix_insn.inc` do
`tools/gen_matrix_inc.py` sinh ra từ bảng đó (không chứa bit nào viết tay). Encoding bị DUT từ chối (không có tên lệnh: d_size sai,
mzero2r, mdupb, int4, ...) vẫn là `.word 0x... # nhãn`. Khi build gcc cần `-I kltn/sw/matrix/asm` (run_ctests.py, build_fpga.py, run_bench.py đã có).

| Lệnh | Việc |
|---|---|
| `python tools/gen_matrix_inc.py` | sinh lại `matrix_insn.inc` (sau khi sửa `ctgen.py`); `--check` chỉ kiểm tra file khớp bảng |
| `python tools/test_matrix_inc.py` | hợp dịch **từng macro** với mọi tổ hợp thanh ghi ma trận / GPR (4 cách viết) / imm (~74 000 tổ hợp), so với hàm mã hóa Python: phải khớp 100%; kiểm toán hạng sai bị assembler từ chối |
| `python tools/test_matrix_h.py` | các macro C trong `sw/matrix/matrix.h`, `matrix_ops.h` (`.insn`, chưa đổi sang mnemonic) phải ra cùng word với mnemonic tương ứng |

Sau khi đổi `ctgen.py`: `gen_matrix_inc.py` → `gen_ctests.py` → `gen_asm.py` (test.s) → build. Image của 58 test + 10 bài GEMM
(matrix) khi đổi từ `.word` / `.insn` sang mnemonic **giống hệt từng byte** (đã so `image.hex`).
