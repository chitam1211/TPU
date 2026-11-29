# Verify/fpga — test nạp xuống FPGA (KR260, SoC RV32IF + CV-X-IF + core ma trận)

Ba scenario chạy trên board Kria với bitstream `rv32if_xif_soc` (repo `C:\D\EA+\github\kltn`, nhánh
`soc-tile-ls-fast`, `fpga/soc_xif`). Lệnh và dữ liệu giống các testbench SV:

| Scenario | Nội dung | Tương ứng testbench SV | Số test |
|---|---|---|---|
| 1 | Từng lệnh ma trận (normal + edge) | `Verify/matrix/sv/<lệnh>/tb_*.sv` (qua test C `Verify/matrix/ctest/tests/<lệnh>/test.c`) | 58 lệnh, 582 case |
| 2 | Hệ thống RV32IF + core ma trận nối qua CV-X-IF | `Verify/system/tb_system/tb_system.sv`, `Verify/system/tb_top/tb_top.sv` T05–T10 | 7 chương trình |
| 3 | Nhân ma trận: RV32IF có core ma trận vs không có | `Verify/system/bench` (10 bài `kltn/sw/matrix`) | 10 bài × 2 bản |

Phần RV32I / RV32F từng lệnh (và `tb_top` T01–T04, chỉ có lệnh scalar) không nằm trong thư mục này.

Mục tiêu:
- **Scenario 1, 2**: kết quả đúng (so từng word với golden) và số chu kỳ của từng lệnh.
- **Scenario 3**: thời gian chạy khi có và khi không có core ma trận, nhanh hơn bao nhiêu lần và cải thiện bao nhiêu %.

## Số chu kỳ từng lệnh lấy từ đâu

CPU (`core_if_xif`) không có CSR `cycle`, nên chương trình không tự đo được thời gian từng lệnh.
SoC chỉ có thanh ghi `CYCLES` đếm cả chương trình (tính từ lúc thả reset đến lệnh `jal x0,0`). Vì vậy:

1. `tools/build_fpga.py` mô phỏng **chính image sẽ nạp lên board** trên RTL SoC của repo. Đây là
   đúng bộ file dùng để build bitstream (`kltn/tb/soc_xif/run.sh`). Testbench `tb/tb_fpga_soc.sv`
   bắt tín hiệu CV-X-IF và ghi lại hai con số cho mỗi lệnh ma trận:
   - **EX**: số chu kỳ lệnh giữ tầng EX của CPU. CPU đứng chờ kết quả của coprocessor, nên đây là chi phí của lệnh đối với chương trình.
   - **core**: số chu kỳ từ `matrix_valid` đến `matrix_done` trong core ma trận, cùng định nghĩa với `cycles=` của testbench SV `Verify/matrix/sv/<lệnh>/`.
2. Trên board, `fpga_run.py` đọc `CYCLES` của từng test và so với `CYCLES` khi mô phỏng (lưu trong
   `sim.json`). Thiết kế đồng bộ hoàn toàn và BRAM có cùng độ trễ với model, nên nếu hai số **khớp**
   thì phần cứng chạy đúng từng chu kỳ như mô phỏng, và bảng chu kỳ từng lệnh cũng đúng cho board.

Không lấy số chu kỳ từ `Verify/matrix/sv/<lệnh>/` được: các testbench đó chạy RTL cũ `Source_code/rme_rtl`
(không có CV-X-IF, không có tile load/store liên tục, không có FP MAC theo hàng). Ví dụ `mfmacc.s`
là 87 chu kỳ ở đó, còn trên RTL của bitstream là 41.

## Thư mục

| Đường dẫn | Nội dung |
|---|---|
| `tools/build_fpga.py` | (PC) build C / sinh chương trình, mô phỏng SoC, kiểm tra, đóng gói vào `board/`, ghi `sim_report.txt` |
| `tools/gen_system.py` | (PC) chương trình scenario 2 (chuyển từ `tb_system` / `tb_top`) + golden ISS Python |
| `tools/board_sim.py` | (PC) chạy **chính** `board/fpga_run.py` trên RTL (`SimSoc` của repo) để thử script board |
| `tb/tb_fpga_soc.sv` | testbench: `rv32if_xif_soc` + `bram_tdp_model`, đóng vai PS, chạy cùng các bước như board, trace chu kỳ |
| `board/` | **chép cả thư mục này lên board**: `fpga_run.py`, `fpga_check.py`, `soc_host.py` (bản chép từ repo), `manifest.json`, `s1/`, `s2/`, `s3/` |
| `board/s1/<lệnh>/` | `image.hex`, `expect.json` (golden), `sim.json` (CYCLES + chu kỳ từng lệnh khi mô phỏng) |
| `board/s2/<tên>/` | `imem.hex`, `dmem.hex`, `prog.lst` (listing), `expect.json`, `sim.json` |
| `board/s3/<bài>/` | `bench.json`, `matrix/` và `rv32if/` (mỗi thư mục: `image.hex`, `expect.json`, `sim.json`) |
| `sim_report.txt` | kết quả mô phỏng, cùng định dạng với báo cáo của board: **những giá trị board phải ra** |
| `build/` | file trung gian: ELF / dis, `sim/` (job + log từng mô phỏng), `sim_logs/` (log PASS/FAIL), `board_sim/` |

## 1. Trên PC: build + mô phỏng

Yêu cầu: giống `Verify/matrix/ctest`. Cần repo `C:\D\EA+\github` (nhánh `soc-tile-ls-fast`), RISC-V GCC
trong WSL và Icarus Verilog 12 (`C:\msys64\ucrt64\bin`).

```powershell
cd C:\D\EA+\KLTN
python Verify\fpga\tools\build_fpga.py -j 6       # ~10 phút, -> board/, sim_report.txt, KET QUA MO PHONG: PASS
python Verify\fpga\tools\board_sim.py             # thử fpga_run.py trên RTL (bỏ qua t08 / t09)
```

`build_fpga.py --only <tên ...>` chỉ build lại vài test. Danh sách test trong `manifest.json` chỉ
được cập nhật khi chạy không có `--only`.

## 2. Trên board

Bitstream phải được build từ **cùng RTL** với lần mô phỏng (dòng `RTL` trong `board/manifest.json`).
Bản build hiện có là `C:\D\EA+\github\kltn\build\vivado\runs\20261125_194009_soc_xif_full_100MHz\out\`.
Bản này build từ `857249c` cộng 4 file FP MAC chưa commit; 4 file đó được commit thành `9193864` ngay sau khi build xong.

**Kria Ubuntu (`xmutil`)**: nạp bitstream như `kltn/fpga/soc_xif/README.md` mục 3A, rồi:

```bash
scp -r Verify/fpga/board ubuntu@<ip-board>:~/fpga_test        # từ PC (hoặc chép bằng USB)
cd ~/fpga_test
sudo python3 fpga_run.py                         # cả 3 scenario (~1-2 phút)
sudo python3 fpga_run.py --scenario 3            # chỉ scenario 3
sudo python3 fpga_run.py --only mfmacc.s sys58   # vài test
```

**Kria-PYNQ**: chép `rv32if_xif_soc.bit` và `.hwh` vào cùng thư mục, rồi chạy
`sudo -E python3 fpga_run.py --bit rv32if_xif_soc.bit`.

Kết quả nằm trong `results/`:

| File | Nội dung |
|---|---|
| `board_report.txt` | bảng tổng kết 3 scenario + chi tiết chu kỳ từng case / từng lệnh |
| `board_results.json` | từng test: PASS/FAIL, số case / điểm đúng, CYCLES board, CYCLES mô phỏng, khớp hay không |
| `s1_cycles.csv` | scenario 1: lệnh, case, EX, core (lệnh được kiểm tra của từng case) |
| `s2_cycles.csv` | scenario 2: mọi lệnh ma trận đã chạy (PC, lệnh, chu kỳ vào EX, EX, core) |
| `s3_perf.csv` | scenario 3: chu kỳ / thời gian có và không có core ma trận, x, % |
| `s1/*.log`, `s2/*.log`, `s3/*.log` | PASS/FAIL từng case, từng word sai (expected / actual) |

Một test PASS khi mọi điểm kiểm tra đúng, SoC báo halted, không timeout và `EXIT_CODE = 1`.
Kết luận chung đọc ở cuối `board_report.txt`: `KET QUA CHUNG` và `CYCLES board = mo phong: n / n test`.

### Nếu CYCLES khác mô phỏng

- Kết quả vẫn PASS nhưng CYCLES khác: bitstream không cùng RTL với lần mô phỏng (xem `RTL` trong
  manifest), hoặc BRAM khác chế độ. Khi đó bảng chu kỳ từng lệnh không áp dụng được cho board.
  Build lại bitstream từ đúng commit, hoặc chạy `build_fpga.py --bram no_change` nếu BRAM để NO_CHANGE.
- `t09_reset`: CYCLES của lần chạy lại phải khớp. Thời điểm PS dừng core thì phụ thuộc tốc độ Python
  trên A53 (ghi trong log, dòng `Thong tin: stop_status / stop_mdone`), nên không tính PASS/FAIL theo nó.

## Các scenario

### Scenario 1 — từng lệnh

Dùng lại 58 chương trình C của `Verify/matrix/ctest` (dữ liệu, thứ tự case, lệnh, golden `ctgen.MxState`
giống testbench SV). Mỗi case: nạp thanh ghi bằng `mlae32` / `mlce32`, đặt tile, chạy đúng lệnh cần
kiểm tra (`.word`), rồi ghi 8 thanh ghi / GPR / vùng nhớ ra `ct_out[]`. PS đọc `ct_out` trong DMEM.

Chu kỳ trong báo cáo là của **lệnh được kiểm tra** trong từng case. Script ánh xạ PC của trace về
dòng `.word` trong `test.c`. Các lệnh phụ (`msettile*i` của `c.tile()`, `ct_set` / `ct_dump`) bị loại.
Các ghi chú khác với testbench SV (rd của `mmovw.x.m`, vùng nhớ 2 KB / case, ...) ghi trong `Verify/matrix/ctest/README.md`.

### Scenario 2 — hệ thống qua CV-X-IF

Chương trình được sinh bằng `tools/gen_system.py`: **đúng chuỗi lệnh, đúng dữ liệu (cùng LCG / seed),
đúng địa chỉ** như testbench SV. IMEM và DMEM được nạp riêng, nên dữ liệu nằm ở 0x000.. như trong
testbench. PS không đọc được GPR / FPR, nên chỉ có một chỗ thay đổi: lệnh `jal x0,0` cuối được thay
bằng đoạn kết thúc. Đoạn này ghi x1..x31 ra 0x604.., f0..f31 ra 0x680.., ghi 1 vào TOHOST rồi `jal x0,0`.

| Tên | Nguồn | Kiểm tra gì |
|---|---|---|
| `sys58` | `tb_system` | 99 lệnh (68 lệnh ma trận, đủ 58 loại) trộn lệnh scalar, chuỗi phụ thuộc qua acc, tile chưa đầy, K vượt giới hạn |
| `t05_gemm_int8` | `tb_top` T05 | GEMM int8 4×4×16, `lw` ngay sau `msce32`, `mmovw.x.m` → lệnh scalar phụ thuộc |
| `t06_gemm_fp32` | T06 | `mfmacc.s` + `mfadd.s.mm`, kết quả dùng tiếp bằng `flw` / `fadd.s` / `fcvt.w.s` |
| `t07_tiled_k64` | T07 | K = 64 tách 4 khối trong vòng lặp (nhánh quanh lệnh ma trận) + `madd` / `mdupw` / `mmovw.m.x` |
| `t08_host_mreg` | T08 | PS ghi tr0 / tr1 qua `MREG_SEL` / `MREG_DATA` khi chương trình đang chờ cờ, đọc lại, truy cập ngoài phạm vi |
| `t09_reset` | T09 | PS hạ RUN khi `mmacc` đang chạy, kiểm tra trạng thái reset, chạy lại → kết quả đúng |
| `t10_illegal` | T10 | tile M = 5: `mmacc` / `msce32` illegal không ghi; 2 `mmacc` giống hệt liên tiếp |

Golden là ISS Python (RV32I + `flw` / `fsw` / `fadd.s` / `fcvt.w.s` + 58 lệnh ma trận qua `ctgen.MxState`).
Với `sys58`, trạng thái 8 thanh ghi ma trận sau từng lệnh trong 68 lệnh khớp hoàn toàn
`Verify/system/tb_system/dut_trace.txt` (lần chạy lockstep PASS của `tb_system`). Điểm kiểm tra gồm
GPR, FPR đã ghi, DMEM 0x000–0x3FF, 8 thanh ghi ma trận (đọc qua MREG), CSR tile, `MDONE_CNT`.

### Scenario 3 — có / không có core ma trận

10 bài GEMM của `bench/run_bench.py` (int8 và fp32, 4×4×4 → 10×10×10, 8×8×33), mỗi bài 2 chương trình:
- **có core ma trận**: `kltn/sw/matrix/matmul.c`, chạy lệnh ma trận qua CV-X-IF.
- **không có**: `matmul_scalar.c`, chỉ lệnh RV32IF. Int8 nhân bằng `__mulsi3` vì core không có extension M; fp32 dùng một `fmadd.s` cho mỗi tích. Bản này kiểm thêm `MDONE_CNT = 0`.

Kết quả C của cả hai bản được so từng bit. Báo cáo có hai cách tính thời gian:

| | có core ma trận | không có core ma trận |
|---|---|---|
| **[a]** đo trên board, cùng clock | CYCLES / 100 MHz | CYCLES / 100 MHz |
| **[b]** mỗi hệ ở Fmax của mình | CYCLES / 105.4 MHz (Fmax SoC, run `20261125_194009`, WNS 0.514 ns @ 100 MHz) | CYCLES / 154.2 MHz (Fmax RV32IF một mình, OOC, run `20261125_142834`) |

`x = t_không / t_có`, `cải thiện % = (1 − t_có / t_không) × 100`. Có thể đổi Fmax bằng
`fpga_run.py --f-soc ... --f-cpu ...` (hoặc `build_fpga.py`). Lưu ý: 154.2 MHz là kết quả OOC của
riêng core, chưa có bộ nhớ và AXI của SoC.
