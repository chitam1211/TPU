# Verify/fpga — test nạp xuống FPGA (KR260, SoC RV32IF + CV-X-IF + core ma trận)

Bảy scenario chạy trên board Kria với bitstream `rv32if_xif_soc` (repo `C:\D\EA+\github\kltn`, nhánh
`fpga-architecture`, `fpga/soc_xif`). Tên scenario cũng là tên thư mục trong `board/` và `results/`, key trong
`manifest.json` và giá trị của `--scenario`. Lệnh và dữ liệu giống các testbench SV:

| Scenario | Nội dung | Tương ứng testbench SV | Số test |
|---|---|---|---|
| `soc_infra` | Phần quanh SoC: thanh ghi AXI4-Lite, BRAM qua AXI BRAM Controller, 2 cổng BRAM, IRQ, watchdog, clock | `tools/gen_board.py` (kỳ vọng theo mô tả thanh ghi của `rv32if_xif_soc.v`) | 5 test |
| `matrix_insn` | Từng lệnh ma trận (normal + edge) | `Verify/matrix/sv/<lệnh>/tb_*.sv` (qua test C `Verify/matrix/ctest/tests/<lệnh>/test.c`, build từ `test.s` = `gcc -S`) | 58 lệnh, 582 case |
| `rv32if_insn` | Từng lệnh RV32I / RV32F của CPU (kết quả + `fflags`, 5 chế độ làm tròn tĩnh + `dyn`) | `Verify/rv32if/ctest/tests/<lệnh>/test.c`, build từ `test.s` = `gcc -S` (sinh bởi `gen_rv32if_ctests.py`, golden `fp32_ref.py`) | 64 test (37 RV32I, 26 RV32F, `fcsr`), 388 case, 51 147 điểm |
| `xif` | Giao diện CV-X-IF giữa CPU và core ma trận: issue / nhận – từ chối, register (rs1 / rs2), result (ghi GPR), memory, flush sau nhánh | `tools/gen_xif.py` (golden ISS + quy tắc nhận / từ chối chép từ `matrix_dispatch.sv`; trong mô phỏng thêm `kltn/tb/xif/xif_checker.sv`) | 6 chương trình, 2618 điểm |
| `system` | Hệ thống RV32IF + core ma trận nối qua CV-X-IF | `Verify/system/tb_system/tb_system.sv`, `Verify/system/tb_top/tb_top.sv` T05–T10, `t11_fpu_matrix` (FPU ↔ core ma trận) | 8 chương trình |
| `gemm_speedup` | Nhân ma trận: RV32IF có core ma trận vs không có | `Verify/system/bench` (10 bài `kltn/sw/matrix`) | 10 bài × 2 bản |
| `random` | Chương trình ngẫu nhiên (lệnh + dữ liệu) theo 7 nhóm trọng tâm, RV32IF + core ma trận | `tools/gen_random.py`, golden ISS | 100 chương trình × 200 lệnh |

Test `rv32if_insn` do bạn cùng nhóm viết (`Verify/rv32if`, commit `b0795eb` nhánh `fpga-architecture`); ở đây chỉ
biên dịch lại và đóng gói lên board. `tb_top` T01–T04 (chỉ có lệnh scalar) đã nằm trong các test đó.

Mục tiêu:
- **`soc_infra`**: đường PS → SmartConnect → thanh ghi / AXI BRAM Controller → BRAM, chân irq, watchdog và clock của board hoạt động đúng (điều kiện để tin kết quả các scenario khác).
- **`matrix_insn`, `system`**: kết quả đúng (so từng word với golden) và số chu kỳ của từng lệnh.
- **`xif`**: CPU đưa đúng lệnh sang coprocessor qua CV-X-IF và nhận đúng kết quả: lệnh bị từ chối là NOP, rs1 / rs2 đúng giá trị (mọi đường forward), kết quả `mmovw.x.m` dùng được ngay, tile load / store đi qua cổng bộ nhớ của CPU không lẫn với load / store scalar, lệnh sau nhánh đã nhảy không bị offload.
- **`rv32if_insn`**: kết quả và cờ `fflags` của từng lệnh RV32IF đúng trên phần cứng; `CYCLES` cả chương trình khớp mô phỏng, `MDONE_CNT = 0`.
- **`gemm_speedup`**: thời gian chạy khi có và khi không có core ma trận, nhanh hơn bao nhiêu lần và cải thiện bao nhiêu %.
- **`random`**: tổ hợp lệnh / dữ liệu mà các test viết tay không nghĩ tới, mỗi nhóm dồn vào một loại tương tác.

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
| `tools/gen_xif.py` | (PC) 6 chương trình của `xif` + golden (ISS của `gen_system.py` + quy tắc nhận / từ chối của coprocessor) |
| `tools/gen_system.py` | (PC) chương trình của `system` (chuyển từ `tb_system` / `tb_top`) + golden ISS Python |
| `tools/gen_random.py` | (PC) `random`: sinh chương trình ngẫu nhiên có ràng buộc theo seed và nhóm, loại chương trình mà golden không xác định |
| `tools/gen_board.py` | (PC) `soc_infra`: 5 test phần quanh SoC (thanh ghi, BRAM qua AXI, 2 cổng BRAM, watchdog / IRQ, clock) |
| `tools/bd_sim.py` | (PC) chạy mọi job của `board/` trên **block design của board** (Vivado xsim, PS = VIP), kiểm bằng `fpga_check.py` |
| `bd/sim_board_bd.tcl` | (Vivado) dựng block design bằng `kltn/fpga/soc_xif/tcl/build_soc_xif.tcl` chế độ `bd`, gắn `tb_fpga_bd.sv`, chạy xsim |
| `tb/tb_fpga_bd.sv` | testbench block design: đóng vai phần mềm trên ARM qua API của Zynq UltraScale+ VIP (HPM0, `pl_ps_irq0`) |
| `tools/board_sim.py` | (PC) chạy **chính** `board/fpga_run.py` trên RTL (`SimSoc` của repo) để thử script board |
| `tb/tb_fpga_soc.sv` | testbench: `rv32if_xif_soc` + `bram_tdp_model`, đóng vai PS, chạy cùng các bước như board, trace chu kỳ |
| `board/` | **chép cả thư mục này lên board**: `fpga_run.py`, `fpga_check.py`, `soc_host.py` (bản chép từ repo), `manifest.json` và 6 thư mục scenario dưới đây |
| `board/soc_infra/<test>/` | `image.hex` (hoặc `imem.hex` + `dmem.hex`), `<test>.s` + `<test>.lst` (asm đọc được của chương trình, xem dưới), `expect.json`, `sim.json` |
| `board/matrix_insn/<lệnh>/` | `image.hex`, `test.c` + `test.s` (nguồn C và asm `gcc -S` của nó), `prog.dis` (disassembly của đúng `image.hex`, lệnh ma trận có chú thích tên lệnh), `expect.json` (golden), `sim.json` (CYCLES + chu kỳ từng lệnh khi mô phỏng) |
| `board/xif/<tên>/` | `imem.hex`, `dmem.hex`, `<tên>.s` + `<tên>.lst` + `prog.lst` (asm / listing), `dmem.lst`, `expect.json`, `sim.json` (CYCLES, chu kỳ từng lệnh 0x2B, số đếm trên bus) |
| `board/rv32if_insn/<lệnh>/` | `image.hex`, `test.c` + `test.s`, `prog.dis`, `expect.json` (golden + kiểm `MDONE_CNT = 0`), `sim.json` (CYCLES) |
| `board/system/<tên>/` | `imem.hex`, `dmem.hex`, `<tên>.s` + `<tên>.lst` + `prog.lst`, `dmem.lst`, `expect.json`, `sim.json` |
| `board/gemm_speedup/<bài>/` | `bench.json`, `matrix/` và `rv32if/` (mỗi thư mục: `image.hex`, `case.c` (main + dữ liệu), `matmul_gemm.c`, asm GEMM của bản đó (`matmul_gemm_matrix.s` + `matrix_mn.h`, hoặc `matmul_gemm_scalar.s` + `mulsi3.S`), `prog.dis`, `expect.json`, `sim.json`) |
| `board/random/<nhóm>_<k>/` | `imem.hex`, `dmem.hex`, `<nhóm>_<k>.s` + `<nhóm>_<k>.lst` + `prog.lst`, `dmem.lst`, `expect.json` (seed, nhóm), `sim.json` |

**Đọc được `image.hex` thế nào.** `image.hex` là mã máy nạp vào IMEM / DMEM, người không đọc trực tiếp được; mỗi thư mục test có kèm bản đọc được của đúng chương trình đó:

- `matrix_insn`, `rv32if_insn`, `gemm_speedup` có **nguồn C**: `test.c` (hoặc `case.c` + asm GEMM) → `gcc -S` → `test.s` → assemble + link → `image.hex`. `prog.dis` là disassembly của chính `image.hex` (địa chỉ, mã máy, tên lệnh); lệnh ma trận (custom-1) gcc/objdump không biết nên in `.word`, `build_fpga.py` chèn thêm `# <mnemonic>` từ bảng `MNEMONICS` của `ctgen.py`.
- `soc_infra`, `xif`, `system`, `random` **không có nguồn C**: chương trình là chuỗi lệnh chính xác do generator Python (`tools/gen_board.py`, `gen_xif.py`, `gen_system.py`, `gen_random.py`) quyết định, đi kèm golden ISS. Viết thành C thì gcc tự chèn / sắp xếp lại lệnh, làm mất kiểm soát hazard, branch flush, lệnh bị coprocessor từ chối, truy cập bus. Nguồn thật là generator; `<tên>.s` là asm đọc được xuất ra từ đó (có nhãn `L_xxxx` cho nhảy, lệnh ma trận bằng mnemonic của `kltn/sw/matrix/asm/matrix_insn.inc`), `<tên>.lst` là địa chỉ + mã máy hex + asm từng dòng, `dmem.lst` là DMEM ban đầu (word khác 0).
- Mỗi `<tên>.s` được **hợp dịch lại bằng `riscv64-unknown-elf-gcc` và so từng word** với `imem.hex` / `image.hex` khi build (`tools/pkg_readable.py`); dòng nào không có dạng asm hợp dịch ra đúng word (ví dụ encoding reserved mà coprocessor phải từ chối, không có mnemonic) giữ dạng `.word 0x...  # mô tả`, số dòng này được in ra khi build.
| `sim_report.txt` | kết quả mô phỏng, cùng định dạng với báo cáo của board: **những giá trị board phải ra** |
| `build/` | file trung gian: ELF / dis, `sim/` (job + log từng mô phỏng), `sim_logs/` (log PASS/FAIL), `board_sim/` |

## 1. Trên PC: build + mô phỏng

Yêu cầu: giống `Verify/matrix/ctest`. Cần repo `C:\D\EA+\github` (nhánh `fpga-architecture`), RISC-V GCC
trong WSL và Icarus Verilog 12 (`C:\msys64\ucrt64\bin`).

```powershell
cd C:\D\EA+\KLTN
python Verify\fpga\tools\build_fpga.py -j 6       # ~10 phút, -> board/, sim_report.txt, KET QUA MO PHONG: PASS
python Verify\fpga\tools\board_sim.py             # thử fpga_run.py trên RTL (bỏ qua t08 / t09)
python Verify\fpga\tools\bd_sim.py                # mọi job trên block design của board (Vivado xsim, chạy riêng)
```

### Mô phỏng block design của board (`bd_sim.py`)

`tb_fpga_soc.sv` (Icarus) mô phỏng SoC với mô hình BRAM, PS đọc / ghi bộ nhớ bằng backdoor. `bd_sim.py` chạy
**cùng job, cùng `expect.json`, cùng code kiểm** trên đúng block design dùng để build bitstream
(`build_soc_xif.tcl` chế độ `bd`): PS là Zynq UltraScale+ VIP, còn SmartConnect, AXI BRAM Controller,
Block Memory Generator, proc_sys_reset là IP thật. Mọi thao tác của PS đi qua HPM0 32 bit như trên board:
nạp chương trình bằng burst rồi đọc lại, đọc kết quả DMEM, ghi byte / halfword (WSTRB), thanh ghi qua
SmartConnect; kết thúc chờ bằng chân `pl_ps_irq0` của PS. `CYCLES` được so với Icarus (`sim.json`).
Kết quả: `build/bd_sim/report.txt` (cùng định dạng `board_report.txt`). Chạy Vivado một mình (16 GB RAM).

`build_fpga.py --only <tên ...>` chỉ build lại vài test, `--scenario <tên ...>` chỉ build vài scenario. Danh sách test
trong `manifest.json` chỉ được cập nhật khi chạy không có `--only`.

## 2. Trên board

Bitstream phải được build từ **cùng RTL** với lần mô phỏng (dòng `RTL` trong `board/manifest.json`).
Bitstream mới nhất nằm ở `build\vivado\runs\<thời gian>_soc_xif_full_*\out\` trong repo `kltn` (chọn thư mục `full` có
thời gian lớn nhất; bản hiện tại là `20261211_102508_soc_xif_full_120MHz_eff`, build từ RTL đã commit, timing đạt: WNS +0.037 ns).
Test chạy qua địa chỉ thanh ghi, không đọc đường dẫn build, nên đổi bản bitstream không phải sửa gì trong `Verify/fpga`.

**Build bitstream** (Windows PowerShell, đứng ở thư mục `kltn`; chi tiết tham số: `fpga/soc_xif/README.md` mục 2):

```powershell
Remove-Item Env:NoDefaultCurrentDirectoryInExePath -ErrorAction SilentlyContinue
.\scripts\run_vivado_soc_xif.ps1 100 full -Uncertainty 1.7 -VivadoBat "E:\Xilinx\Vivado\2022.2\bin\vivado.bat"
```

Mất khoảng 40 phút. `-Uncertainty 1.7` siết ràng buộc xuống 8.3 ns (~121 MHz) trên clock 100 MHz, đúng cấu hình đã đạt
timing và được dùng làm Fmax của scenario `gemm_speedup`. Board vẫn chạy 100 MHz (PS không có mức 121 MHz). Bỏ `-Uncertainty`
nếu chỉ cần bitstream 100 MHz bình thường. Kết quả: `.bit`, `.bin`, `.hwh`, `.xsa` trong `out\`, báo cáo timing trong
`reports\vivado\runs\<cùng tên>\soc_summary.txt`. Bitstream cần được build từ cùng RTL với bước 1 (kiểm tra `git status` sạch ở `rtl/`).
Không đưa `build\` và `reports\` lên git; chép file sang máy có board bằng USB hoặc `scp`.

**Nạp bằng Vivado Hardware Manager** (JTAG, `program_hw_devices`): xem `fpga/soc_xif/README.md`, cách V. Cách này chỉ nạp PL và không bật
`pl_clk0` hay nhả reset, nên với `fpga_run.py` trên Linux hãy dùng `xmutil` hoặc overlay bên dưới.

**Kria Ubuntu (`xmutil`)**: nạp bitstream như `kltn/fpga/soc_xif/README.md` mục 3A, rồi:

```bash
scp -r Verify/fpga/board ubuntu@<ip-board>:~/fpga_test        # từ PC (hoặc chép bằng USB)
cd ~/fpga_test
sudo python3 fpga_run.py                                  # cả 7 scenario (~3-4 phút)
sudo python3 fpga_run.py --scenario gemm_speedup          # chỉ 1 scenario (hoặc vài tên cách nhau dấu cách)
sudo python3 fpga_run.py --only mfmacc.s fadd.s hazard_03 # vài test
```

**Debian trên Kria (fpga_manager, không có `xmutil`)**: nạp bằng overlay, nó vừa nạp bitstream vừa đặt `pl_clk0` =
100 MHz và nhả reset PL. Phải nạp lại sau mỗi lần khởi động board. Nếu PL chưa nạp mà chạy script thì lần đọc
thanh ghi đầu tiên treo bus AXI, board đứng hẳn:

```bash
sudo mkdir -p /sys/kernel/config/device-tree/overlays/rv32
sudo sh -c 'cat /lib/firmware/rv32if_xif_soc_uio.dtbo > /sys/kernel/config/device-tree/overlays/rv32/dtbo'
cat /sys/class/fpga_manager/fpga0/state            # phải là "operating"
```

**Kria-PYNQ**: chép `rv32if_xif_soc.bit` và `.hwh` vào cùng thư mục, rồi chạy
`sudo -E python3 fpga_run.py --bit rv32if_xif_soc.bit`.

Kết quả nằm trong `results/`:

| File | Nội dung |
|---|---|
| `board_report.txt` | bảng tổng kết 7 scenario + chi tiết chu kỳ từng case / từng lệnh |
| `board_results.json` | từng test: PASS/FAIL, số case / điểm đúng, CYCLES board, CYCLES mô phỏng, khớp hay không |
| `matrix_insn_cycles.csv` | `matrix_insn`: lệnh, case, EX, core (lệnh được kiểm tra của từng case) |
| `xif_cycles.csv` | `xif`: mọi lệnh 0x2B đã chạy (PC, lệnh, chu kỳ vào EX, EX, core, nhận / từ chối) |
| `system_cycles.csv` | `system`: mọi lệnh ma trận đã chạy (PC, lệnh, chu kỳ vào EX, EX, core) |
| `gemm_speedup_perf.csv` | `gemm_speedup`: chu kỳ, Fmax, thời gian có và không có core ma trận, x, % |
| `<scenario>/*.log` | PASS/FAIL từng case, từng word sai (expected / actual) |

Một test PASS khi mọi điểm kiểm tra đúng, SoC báo halted, không timeout và `EXIT_CODE = 1`.
Kết luận chung đọc ở cuối `board_report.txt`: `KET QUA CHUNG` và `CYCLES board = mo phong: n / n test`.

### Nếu CYCLES khác mô phỏng

- Kết quả vẫn PASS nhưng CYCLES khác: bitstream không cùng RTL với lần mô phỏng (xem `RTL` trong
  manifest), hoặc BRAM khác chế độ. Khi đó bảng chu kỳ từng lệnh không áp dụng được cho board.
  Build lại bitstream từ đúng commit, hoặc chạy `build_fpga.py --bram no_change` nếu BRAM để NO_CHANGE.
- `t09_reset`: CYCLES của lần chạy lại phải khớp. Thời điểm PS dừng core thì phụ thuộc tốc độ Python
  trên A53 (ghi trong log, dòng `Thong tin: stop_status / stop_mdone`), nên không tính PASS/FAIL theo nó.

## Các scenario

### `soc_infra` — phần quanh SoC trên board

Kiểm phần mà các scenario khác đi qua nhưng không kiểm riêng. Giá trị mong đợi viết theo mô tả thanh ghi ở đầu
`kltn/rtl/core_matrix_xif/rv32if_xif_soc.v`, không lấy từ mô phỏng. Chương trình của `b03` có golden ISS.

| Test | Kiểm tra gì |
|---|---|
| `b01_regs` | ID, CONFIG, giá trị khi core trong reset; thanh ghi RW đọc lại đúng (bit không dùng = 0); thanh ghi RO bỏ qua lệnh ghi; offset ≥ 0x40 đọc 0; RUN; IRQ_STATUS done và W1C từng bit; bit exit giữ sau RUN = 0; chạy lại không nạp lại → cùng CYCLES; chân irq theo IRQ_EN |
| `b02_mem` | PS ghi / đọc **toàn bộ** IMEM 16 KB và DMEM 64 KB với 5 mẫu (địa chỉ, đảo, bàn cờ ×2, LCG), IMEM ghi trước DMEM để phát hiện hai vùng đè nhau; ghi byte / halfword / word (WSTRB) và word lân cận không đổi |
| `b03_dualport` | BRAM 2 cổng: PS ghi (cổng A, cả byte / halfword) → core đọc (cổng B) bằng `lw/lb/lbu/lh/lhu`; core ghi `sb/sh/sw` (cả cuối DMEM 0xFFFx) → PS đọc; PS đọc DMEM 2 lần trong lúc core đang ghi chính ô đó |
| `b04_watchdog_irq` | chương trình không kết thúc: MAX_CYCLES → timeout (core vẫn chạy), IRQ_STATUS / STATUS, W1C, IRQ_EN che / mở chân irq, MAX_CYCLES = 0 tắt watchdog |
| `b05_clock` | (chỉ board) tần số `pl_clk0` = MAX_CYCLES / thời gian thực, phải 100 MHz ± 2 % |

Case `IRQ_PIN` và `CLK` là tùy chọn: nơi chạy không đo được thì ghi SKIP, không tính FAIL. Trên board, chân irq
được đọc qua cờ pending của GIC (ID 121, `GICD_ISPENDR3` bit 25) nếu Linux cho map `/dev/mem` vùng GIC.
Trên board, `wmem` là lệnh ghi 8 / 16 bit thật của A53; trên block design là 1 beat 32 bit với WSTRB từng phần.

### `matrix_insn` — từng lệnh ma trận

Dùng lại 58 chương trình C của `Verify/matrix/ctest` (dịch sẵn ra `test.s`; gói board chỉ assemble + link) (dữ liệu, thứ tự case, lệnh, golden `ctgen.MxState`
giống testbench SV). Mỗi case: nạp thanh ghi bằng `mlae32` / `mlce32`, đặt tile, chạy đúng lệnh cần
kiểm tra (mnemonic, vd. `madd.w.mm acc0, acc1, acc2`, macro trong `kltn/sw/matrix/asm/matrix_insn.inc`), rồi ghi 8 thanh ghi / GPR / vùng nhớ ra `ct_out[]`. PS đọc `ct_out` trong DMEM.

Chu kỳ trong báo cáo là của **lệnh được kiểm tra** trong từng case. Script ánh xạ PC của trace về
dòng lệnh ma trận (mnemonic, hoặc `.word` cho encoding không có tên lệnh; nhãn lệnh là chú thích sau dấu `#` nếu có) trong `test.s`. Các lệnh phụ (`msettile*i` của `c.tile()`, `ct_set` / `ct_dump`) bị loại.
Các ghi chú khác với testbench SV (rd của `mmovw.x.m`, vùng nhớ 2 KB / case, ...) ghi trong `Verify/matrix/ctest/README.md`.

### `rv32if_insn` — từng lệnh RV32I / RV32F

Dùng 64 chương trình C của `Verify/rv32if/ctest/tests` (dịch sẵn ra `test.s`) (bạn cùng nhóm viết, xem `Verify/rv32if/README.md`), biên dịch
với cùng `start.S` / `link.ld` của `Verify/matrix/ctest/runtime`. Mỗi case chạy lệnh cần kiểm tra trên nhiều bộ giá trị
(giá trị biên, ngẫu nhiên, rd = rs1, rd = x0, phụ thuộc liên tiếp; lệnh FP: 5 rm tĩnh + `dyn`, ghi cả `fflags`), ghi kết
quả ra `ct_out[]`; PS đọc `ct_out` trong DMEM và so từng word. Thêm case `MDONE`: `MDONE_CNT` phải bằng 0 (chương trình
không có lệnh ma trận nào). Không có chu kỳ từng lệnh (trace chỉ bắt lệnh qua CV-X-IF), chỉ so `CYCLES` cả chương trình.

| Nhóm | Lệnh |
|---|---|
| RV32I (37) | `lui auipc jal jalr`, 6 nhánh, 5 load, 3 store, 9 lệnh I-type, 10 lệnh R-type |
| RV32F (26) | `flw fsw`, 4 FMA, `fadd fsub fmul fdiv fsqrt`, 3 `fsgnj`, `fmin fmax`, 4 `fcvt`, 2 `fmv`, `feq flt fle`, `fclass` |
| `fcsr` | 6 dạng lệnh CSR trên `fflags` / `frm` / `fcsr`, `fflags` cộng dồn, `frm` quyết định rm = `dyn` |

### `xif` — giao diện CV-X-IF

Các scenario khác kiểm **kết quả** lệnh ma trận. Scenario này kiểm chính **đường truyền** giữa CPU (`core_if_xif/Core.v`)
và coprocessor (`matrix_xif_adapter.sv`). Mỗi chương trình tập trung vào một giao diện của CV-X-IF. Chương trình sinh bằng
`tools/gen_xif.py`, cùng khung với `system`: IMEM / DMEM nạp riêng, đoạn kết thúc lưu GPR / FPR ra DMEM. Golden là ISS
của `gen_system.py` cộng hàm `supported()` (chép quy tắc `matrix_supported` của `kltn/rtl/matrix_if/matrix_dispatch.sv`).
Lệnh 0x2B bị từ chối là NOP và không được tính vào `MDONE_CNT`.

| Tên | Giao diện | Kiểm tra gì |
|---|---|---|
| `x01_issue_reject` | issue (nhận / từ chối) | 32 mã 0x2B reserved, đủ các nhóm: cấu hình có `rd ≠ 0` hoặc trường thừa ≠ 0, load / store `d_size` 01 / 11, int4, `mfmacc` sai size, misc có trường ≠ 0, slide khác bank, element-wise `uop` 00 / 11, FP `.mv`, `func3` 2 / 4 / 7. Lệnh bị từ chối không được ghi GPR (trường `rd` trỏ vào GPR canh gác), thanh ghi ma trận, bộ nhớ (store trỏ vào vùng 0xA5) hay CSR (`msettilemi 7` bị từ chối thì M vẫn = 4). Thêm các trường hợp: từ chối ngay sau `mmovw.x.m` (không được ghi `rd` bằng kết quả cũ), 12 lệnh bị từ chối liên tiếp (id 3 bit quay vòng), từ chối xen `sw` / `lw`, từ chối giữa 2 lệnh ma trận phụ thuộc |
| `x02_register_fwd` | register (rs1 / rs2) | base / stride / chỉ số / giá trị lấy từ lệnh ngay trước (EX), cách 2 (MEM), cách 3 (WB), load-use (cả rs1 lẫn rs2), link của `jal`, `auipc`, `lui`, `fcvt.w.s` / `fmv.x.w`, kết quả `mmovw.x.m` của lệnh XIF ngay trước (làm base + stride của `msce32`), `x0`. Đủ 32 bit: `msettilek` 0x00010004 → `mmacc` illegal (nếu cắt còn 16 bit thì K = 4 và `acc3` sẽ đổi); MTILEN / MTILEM cuối = 0xFFFFFFFC / 0x80000003 |
| `x03_result_wb` | result (ghi GPR) | kết quả `mmovw.x.m` được dùng cách 1 / 2 / 3 lệnh, làm điều kiện nhánh, địa chỉ `lw`, dữ liệu `sw` / `sh` / `sb`, đích `jalr`, `fmv.w.x`; WAW, `rd = x0`, `rd = rs1`, chuỗi XIF → XIF → XIF. Các lệnh ma trận không ghi GPR có trường [11:7] trùng GPR canh gác (`mlae32` → x16, `msce32 acc0` → x20, `mzero acc1` → x5, `madd acc1` → x21, `mmov tr3` → x3, `mmacc acc2` → x22): các GPR đó phải giữ nguyên |
| `x04_mem_if` | memory request / result | `sw` ngay trước `mlae32` cùng hàng; `sb` / `sh` rồi `mlae8`; `msce32` rồi `lw` / `lb` / `lbu` / `lh` / `lhu` ngay sau; `msae8` / `msbe8` với K = 6 / 7 (ghi từng byte, byte bên cạnh giữ 0xA5); thứ tự ghi `sw` ↔ `msce32` cùng word; load / store ma trận liên tiếp, store → load cùng vùng; `fsw` → `mlbe32`, `msce32` → `flw`; cuối DMEM 0xFFC0–0xFFFF; địa chỉ có bit cao (0x1234FF80 → DMEM 0xFF80); tile illegal không gửi request |
| `x05_back_to_back` | issue / result liên tiếp | 61 lệnh 0x2B liên tiếp không xen lệnh scalar (int8, FP32, misc, slide, 3 lệnh bị từ chối, 4 `mmovw.x.m` liền nhau), id quay vòng nhiều lần; 3 vòng lặp: lệnh ma trận ngay trước `bne`, đích nhánh là lệnh ma trận, điều kiện nhánh là kết quả `mmovw.x.m` |
| `x06_branch_flush` | flush | sau mỗi `beq` / `bne` / `blt` / `bge` / `bltu` / `bgeu` / `jal` / `jalr` đã nhảy có 3 lệnh ma trận "độc" (`msce32` vào vùng 0xA5, `mmovw.x.m x5`, `msettilemi 2` / `mzero tr0`), chúng phải bị hủy, không được offload; nhánh không nhảy thì lệnh ma trận sau nó vẫn chạy; nhánh dùng ngay kết quả `mmovw.x.m`; vòng lặp có lệnh ma trận ở đích nhánh và ngay sau `bne` |

Điểm kiểm tra trên board giống `system`: GPR, FPR, DMEM 0x000–0x3FF (`x04` có thêm 0xFF00–0xFFFF), 8 thanh ghi ma trận, CSR tile,
`MDONE_CNT` = số lệnh được nhận. Riêng case `XIF_BUS` chỉ có trong mô phỏng (board không thấy bus, nên ghi SKIP):
`tb_fpga_soc.sv` đếm số lần bắt tay trên bus. Số issue / accept / result / result ghi GPR phải bằng golden,
`mem_req` phải bằng `mem_result`, và `kltn/tb/xif/xif_checker.sv` (luôn gắn khi `build_fpga.py` mô phỏng) không được báo vi phạm.
`build_fpga.py` còn cảnh báo nếu một lệnh trong trace được nhận / từ chối khác `supported()`.

Đã thử độ nhạy bằng cách sửa tạm RTL của repo (đã khôi phục bằng `git checkout`):

| Lỗi cài vào | Bị phát hiện bởi |
|---|---|
| `Core.v`: không xóa `xif_we_q` khi lệnh rời EX (lỗi cũ: lệnh bị từ chối ghi `rd` bằng kết quả trước) | `x01` (GPR) |
| `Core.v`: lệnh 0x2B không chờ load-use cho rs2 | `x02`, `x03`, `x05`, `x06` |
| adapter: store ma trận luôn `be = 1111` | `x04` (DMEM) |
| `Core.v`: bỏ `execute_valid` khỏi `xif_execute` | không: lệnh bị flush đã bị xóa về 0 ở thanh ghi pipe, nên lỗi này không đổi hành vi |
| `Core.v`: `xif_mem_ready` bỏ điều kiện `!memory_op` | không: trên SoC này request đầu tiên của coprocessor đến sau lệnh scalar trước nó ít nhất 2 chu kỳ (BRAM 1 chu kỳ), nên hai truy cập không bao giờ trùng nhau |

### `system` — hệ thống qua CV-X-IF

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
| `t11_fpu_matrix` | mới (`gen_system.py`) | FPU ↔ core ma trận: `fmul.s`/`fadd.s` + `fsw` rồi `mlae32`/`mlbe32` ngay sau; `fdiv.s`/`fsqrt.s`/`fmadd.s` ngay trước / sau lệnh ma trận, giá trị `f` giữ qua lệnh ma trận; `msce32` rồi `flw` ngay sau, `fmadd.s`/`fcvt.w.s`/`fcvt.s.w` trên kết quả |

Golden là ISS Python (RV32I + RV32F qua `fp32_ref.py` + 58 lệnh ma trận qua `ctgen.MxState`).
Với `sys58`, trạng thái 8 thanh ghi ma trận sau từng lệnh trong 68 lệnh khớp hoàn toàn
`Verify/system/tb_system/dut_trace.txt` (lần chạy lockstep PASS của `tb_system`). Điểm kiểm tra gồm
GPR, FPR đã ghi, DMEM 0x000–0x3FF, 8 thanh ghi ma trận (đọc qua MREG), CSR tile, `MDONE_CNT`.

### `random` — chương trình ngẫu nhiên theo nhóm

`tools/gen_random.py` sinh mỗi chương trình từ một seed và một **nhóm trọng tâm** (cả hai ghi trong `expect.json`,
tái tạo được). Tên test = `<nhóm>_<số thứ tự>`. Các nhóm dùng chung bộ sinh dưới đây, chỉ nhân trọng số của vài
loại lệnh (và vài tham số), nên chương trình nào cũng vẫn trộn đủ các loại lệnh:

| Nhóm | Số CT | Trọng tâm | Thay đổi so với `mix` |
|---|---|---|---|
| `mix` | 20 | trộn đều mọi loại lệnh | trọng số gốc; `mix_00`–`mix_19` trùng `r000`–`r019` của bản trước |
| `int8_mac` | 14 | `mmacc*` int8 + load / store tile 8 bit, K tới 16 | `mmacc*` ×5, load tile ×2, store tile ×1.5, `msettile` ×1.5; ưu tiên `mlae8` / `mlbe8` / `msae8` / `msbe8` |
| `fp32_mac` | 14 | `mfmacc.s` + tile 32 bit + lệnh FPU scalar (FPU ↔ core ma trận) | `mfmacc.s` ×5, load tile ×2, FP EW / `fadd`… ×1.5, `fmadd`… ×2, `flw` / `fsw` ×1.5; ưu tiên tile 32 bit, K ≤ 4 |
| `ew` | 14 | element-wise int / FP (`.mm`, `.mv.i`), `mmov`, slide, `mdupw`, `mzero`, `mmovw.m.x` | EW int / FP ×3, slide ×3, các lệnh misc ×2 |
| `tile_cfg` | 12 | `msettile` vượt giới hạn / = 0 / giá trị thanh ghi lạ, `mrelease`: lệnh illegal không được ghi | `msettile*i` ×3, `msettile` thanh ghi ×4, `mrelease` ×4; M / N ngoài giới hạn 45 %, K 50 % |
| `hazard` | 14 | store ma trận → `lw` / `flw` cùng vùng, store scalar → load ma trận cùng vùng, `mmovw.x.m` → dùng ngay `rd` | xác suất chèn cặp lệnh 0.9 (gốc 0.4 / 0.4 / 0.5), store ×2, `mmovw.x.m` ×3 |
| `branch` | 12 | nhánh / `jal` nhảy qua lệnh ma trận và lệnh FPU | nhánh ×4, `jal` ×4 |

Bộ sinh chung:
- **Mở đầu:** `x25` = stride tile (16 / 32 / 64), `x26`/`x27`/`x28` = 3 vùng tile (DMEM 0x000 / 0x100 / 0x200), `x30` = vùng scalar
  (0x300), mọi GPR khác = giá trị ngẫu nhiên, `f0..f31` = `flw` từ 0x300.., 8 thanh ghi ma trận nạp đầy (tile 4×4×4).
- **Thân (200 lệnh):** RV32I (ALU, `lui`/`auipc`, load / store byte / half / word, nhánh / `jal` nhảy tới), RV32F đủ loại với rm
  ngẫu nhiên, đủ 58 lệnh ma trận: tile ngẫu nhiên (cả vượt giới hạn), load / store 8 / 32 bit, `mmacc*` / `mfmacc.s`, 27 lệnh EW,
  misc / slide / `mrelease`. Thêm cặp lệnh kề nhau: store ma trận → `lw`/`flw` cùng vùng, store scalar → load ma trận cùng
  vùng, `mmovw.x.m` → lệnh dùng ngay kết quả.
- **Dữ liệu:** DMEM 1 KB ngẫu nhiên: số 32 bit, số nhỏ, byte int8, FP32 thường và đặc biệt (±0, ±inf, NaN, subnormal).
- **Ràng buộc:** địa chỉ luôn trong 0x000–0x3FF (thanh ghi cơ sở không bị ghi đè), nhánh chỉ nhảy tới, lớp thanh ghi ma trận
  đúng như test từng lệnh. Chương trình có nhánh / lệnh ma trận phụ thuộc phần tử agnostic bị loại, sinh lại với seed khác.
- **Nhãn `.mv.i`:** hàng `imm3` rút trong 0..7; `imm3 = 7` chính là mã của dạng `.mm` (`ctrl = 7`), nên listing ghi lệnh đó là `.mm`.

Trung bình mỗi chương trình theo nhóm (lệnh trong thân chương trình, đếm tĩnh từ `prog.lst`; "MT chạy" = lệnh ma trận
đã chạy, cả phần mở đầu, từ trace mô phỏng):

| Nhóm | Lệnh thân | MT chạy | `mmacc*` | `mfmacc.s` | ld/st tile 8 bit | EW + misc | `msettile` / `mrelease` | nhánh / `jal` | cặp hazard |
|---|---|---|---|---|---|---|---|---|---|
| `mix` | 216 | 97.6 | 7.3 | 5.2 | 8.9 | 42.4 | 12.2 | 8.6 | 5.0 |
| `int8_mac` | 217 | 119.6 | **28.0** | 4.3 | **19.6** | 33.2 | 14.9 | 7.0 | 5.2 |
| `fp32_mac` | 214 | 108.5 | 5.4 | **20.4** | 4.6 | 37.1 | 11.2 | 8.9 | 3.7 |
| `ew` | 212 | 123.6 | 5.7 | 3.0 | 6.4 | **79.4** | 9.8 | 7.1 | 3.6 |
| `tile_cfg` | 233 | 112.7 | 5.7 | 5.5 | 8.5 | 32.9 | **42.2** | 8.4 | 4.8 |
| `hazard` | 246 | 113.4 | 6.7 | 4.4 | 15.7 | 41.1 | 14.4 | 7.9 | **19.1** |
| `branch` | 214 | 78.5 | 5.7 | 5.0 | 8.9 | 34.3 | 11.7 | **32.0** | 5.3 |

100 chương trình chạy đủ 58 / 58 loại lệnh ma trận (10756 lệnh ma trận đã chạy), ~4250 lệnh RV32F, ~1090 nhánh / `jal`,
~670 cặp hazard. Điểm kiểm tra như `system` (GPR, FPR, DMEM 0x000–0x3FF, 8 thanh ghi ma trận, CSR tile,
`MDONE_CNT`). Đổi số lượng: `build_fpga.py --random-count N --random-len L --random-seed S` (N chương trình chia
theo tỉ lệ các nhóm ở bảng trên).

### `gemm_speedup` — có / không có core ma trận

10 bài GEMM của `bench/run_bench.py` (int8 và fp32, 4×4×4 → 10×10×10, 8×8×33), mỗi bài 2 chương trình:
Hai bản dịch từ **cùng một file C** `kltn/sw/matrix/matmul_gemm.c` (macro `GEMM_MATRIX` chọn bản), bằng `riscv64-unknown-elf-gcc -S`:
- **có core ma trận** (`-DGEMM_MATRIX`): `kltn/sw/matrix/asm/matmul_gemm_matrix.s`; lệnh ma trận viết bằng mnemonic (`matrix_mn.h` → `asm/matrix_insn.inc`), chạy qua CV-X-IF. Bản này **không viết tay**: gcc quyết định khung vòng lặp và thanh ghi.
- **không có**: `kltn/sw/matrix/asm/matmul_gemm_scalar.s`, chỉ lệnh RV32IF. Cả hai file `.s` được commit làm nguồn build (lệnh sinh và phiên bản gcc nằm ở đầu file); sinh lại bằng `python kltn/sw/matrix/asm/gen_gemm_asm.py`. Int8 nhân bằng `__mulsi3` (bản sao libgcc trong `asm/mulsi3.S`) vì core không có extension M; fp32 dùng một `fmadd.s` cho mỗi tích. Bản này kiểm thêm `MDONE_CNT = 0`.

Cả hai bản build từ file `.s` đã commit (không dịch lại C lúc build), nên số chu kỳ không đổi theo phiên bản gcc trên máy build; nhưng số chu kỳ là do gcc lúc sinh asm quyết định, nên đổi gcc rồi sinh lại asm thì có thể khác. `main` và mảng dữ liệu (`case.c`) là C riêng, dùng chung cho hai bản.

Kết quả C của cả hai bản được so từng bit. RV32IF một mình (không có core ma trận) đạt Fmax cao hơn, nên so
**thời gian thực thi, mỗi hệ ở Fmax của mình**, không so số chu kỳ ở cùng clock:

| | có core ma trận | không có core ma trận |
|---|---|---|
| Fmax (Vivado) | 121.0 MHz (SoC, run `20261210_163200`, WNS +0.037 ns @ 8.3 ns hiệu dụng) | 147.6 MHz (SoC chỉ RV32IF, run `20261210_161639`, WNS +0.123 ns @ 6.9 ns hiệu dụng) |
| thời gian | `t_có = CYCLES / 121.0 MHz` | `t_không = CYCLES / 147.6 MHz` |

`x = t_không / t_có`, `cải thiện % = (1 − t_có / t_không) × 100`. CYCLES đo trên board (cả 2 bản chạy cùng
bitstream ở `pl_clk0` 100 MHz; số chu kỳ không phụ thuộc clock), Fmax lấy từ báo cáo timing. Đổi Fmax bằng
`fpga_run.py --f-soc ... --f-cpu ...` (hoặc `build_fpga.py`, `run_bench.py`). Cả hai Fmax đo cùng phương pháp: cùng
SoC (wrapper, AXI, BRAM), cùng chiến lược Vivado mặc định, chỉ khác có / không core ma trận
(`rtl_variants/core_matrix_xif_cpu_only.sv`). Mức tần số trung gian lấy bằng `set_clock_uncertainty` trên clock 100 MHz
(PS chỉ cấp clock theo lưới), Fmax = 1 / (chu kỳ − uncertainty − WNS). Dao động giữa các lần chạy khoảng 0.1 ns;
cận trên (lần chạy không đạt) là 122.6 MHz (có core ma trận) và 152.8 MHz (RV32IF), nên nếu lấy cận trên thì x57.4.

Kết quả (mô phỏng = board): tổng 10 bài 99.74 µs so với 5928.45 µs, nhanh hơn 59.4 lần, giảm 98.32 % thời gian;
core ma trận nhanh hơn ở mọi bài, ít lợi nhất `f32_5x7x9` (nhanh hơn 3.7 lần, giảm 72.7 %).
