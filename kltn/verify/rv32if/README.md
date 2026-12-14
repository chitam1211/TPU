# verify/rv32if — kiểm tra CPU RV32IF

Thư mục này chứa phần kiểm tra CPU RV32IF (RV32I + RV32F) của SoC `rv32if_xif_soc`.
Lệnh ma trận được kiểm tra ở `verify/matrix/`. Phần kết hợp CPU + core ma trận nằm ở `verify/system/`
và `verify/fpga/` (scenario `system`, `random`).

## 1. Tóm tắt trạng thái

- Cập nhật: 2026-11-30. RTL kiểm tra: commit `3ae4b2c` (có tile load/store liên tục và FP MAC theo hàng).
  Thư mục này được thêm ở commit `b0795eb`; ở thời điểm đó hai nhánh `SoC` và `fpga-architecture` trỏ cùng commit.
- Mọi lớp kiểm tra bằng mô phỏng đều PASS trên RTL `3ae4b2c`.
- 2026-12-06: `ctest/` đã vào gói board, scenario `rv32if_insn` của `verify/fpga` (mô phỏng gói PASS 64/64).
- Còn mở (chi tiết ở mục 7): ACT4 trên netlist cho `3ae4b2c`, chạy trên board,
  bật checker CV-X-IF trong các flow ma trận.

| # | Lớp | Nội dung | Kết quả trên `3ae4b2c` |
|---|---|---|---|
| 1 | Unit | Từng khối: ALU, register file GPR/FPR, decode, CSR fp, 6 khối FPU (add/sub, mul, fma, div/sqrt, compare/minmax, convert), chương trình nhỏ end-to-end (hazard, CSR, stall) | PASS 220/220 |
| 2 | Compliance | ACT4 (riscv-arch-test, so với Sail): 39 ELF RV32I + 80 ELF RV32F, trên RTL | PASS 119/119 |
| 2b | Compliance netlist | ACT4 trên netlist sau tổng hợp của `core_if_xif`, so cả số chu kỳ với RTL | chưa chạy trên `3ae4b2c` (lần gần nhất: 65 ELF PASS, RTL trước merge, 2026-11-01) |
| 3 | Ngẫu nhiên vi sai | 200 chương trình ngẫu nhiên, so trạng thái với core tham chiếu, 2 cấu hình độ trễ bộ nhớ | PASS 200/200 |
| 4 | Giao tiếp CV-X-IF phía CPU | `tb/xif/xif_checker.sv` (7 luật giao thức) với CPU giả có ready/accept/kill/độ trễ ngẫu nhiên | PASS 5 seed, 0 vi phạm |
| 5 | Từng lệnh trên SoC (`ctest/`) | 64 test (37 lệnh RV32I, 26 lệnh RV32F, CSR `fcsr`), so kết quả và `fflags`, chương trình chạy được trên board | PASS 64/64 test, 388/388 case, 51 147/51 147 điểm, cả 2 chế độ BRAM |
| 6 | Gói board `rv32if_insn` | đưa test lớp 5 vào `verify/fpga/tools/build_fpga.py` (`build_rv32if_insn`, thêm case `MDONE_CNT = 0`) | xong 2026-12-06: mô phỏng gói (`tb_fpga_soc.sv`) PASS 64/64, 388 case, 51 147 điểm |
| 7 | Board | `sudo python3 fpga_run.py --scenario rv32if_insn` trên KR260 | chưa làm |

## 2. DUT

- CPU: `rtl/core_if_xif/` (RV32I + RV32F, CSR `fflags` 0x001, `frm` 0x002, `fcsr` 0x003; cổng CV-X-IF ra core ma trận).
  Không có CSR nào khác, không có trap (ecall/ebreak/illegal instruction), không có lệnh M/C.
- SoC: `rtl/core_matrix_xif/rv32if_xif_soc.v`. Thanh ghi AXI4-Lite, IMEM 16 KB, DMEM 64 KB, TOHOST 0x3FF0 → `EXIT_CODE`.
  Lớp 5 dùng cùng bộ file RTL với bitstream (danh sách file như `tb/soc_xif/run.sh`).
- `rtl/core_if/` (bản không XIF) chỉ khác `rtl/core_if_xif/` ở `Core.v`. Các khối ALU/FPU/CSR/decode giống hệt,
  nên unit test của lớp 1 (chạy trên `rtl/core_if`) có giá trị cho cả `core_if_xif`.

## 3. Cấu trúc và phụ thuộc

```
verify/rv32if/
├── README.md
├── run_rv32if.sh                    # chạy các lớp 1–5, in bảng PASS/FAIL
└── ctest/                           # lớp 5
    ├── tests/test_list.txt          # 64 tên test
    ├── tests/<lệnh>/test.c          # FILE SINH: chương trình C (inline asm), danh sách case ở đầu file
    ├── tests/<lệnh>/test.s          # FILE SINH: `gcc -S` của test.c (verify/matrix/ctest/tools/gen_asm.py), nguồn build
    ├── tests/<lệnh>/expect.json     # FILE SINH: giá trị mong đợi (định dạng giống verify/matrix/ctest)
    └── tools/
        ├── gen_rv32if_ctests.py     # sinh tests/ (seed cố định, chạy lại ra cùng file)
        └── run_rv32if_ctests.py     # biên dịch + mô phỏng SoC (iverilog) + so sánh
```

Các file bên ngoài thư mục này được dùng lại (không chép):

| File | Dùng cho |
|---|---|
| `scripts/run_core_if_tests.py`, `tb/core_if/*.v` | lớp 1 |
| `scripts/run_act4_rtl.py` | lớp 2 (cần riscv-arch-test cài ở `~/tools/riscv-arch-test`, không nằm trong repo) |
| `scripts/run_core_diff.py` | lớp 3 |
| `scripts/run_xif_adapter.py`, `tb/xif/tb_xif_adapter.sv`, `tb/xif/xif_checker.sv` | lớp 4; checker cũng được bật trong lớp 5 |
| `verify/matrix/ctest/runtime/start.S`, `runtime/link.ld` | lớp 5: khởi động bare-metal, bản đồ bộ nhớ (code 0x0, TOHOST 0x3FF0, dữ liệu 0x4000–0xDFFF, stack 0x10000) |
| `verify/matrix/ctest/tb/tb_ctest_soc.sv` | lớp 5: SoC + BRAM model, trình tự AXI như `fpga/soc_xif/sw/soc_host.py` |
| `verify/matrix/ctest/tools/run_ctests.py` | lớp 5: các hàm `Tools`, `soc_sources`, `simulate`, `compare` |
| `scripts/fp32_ref.py` | lớp 5: golden RV32F (`verify/matrix/ctest/tools/fp32_ref.py` là bản sao) |

## 4. Cách chạy

Công cụ: Python 3, `riscv64-unknown-elf-gcc` (đã dùng 13.2), Icarus Verilog 12.

WSL / Linux, từ thư mục `kltn/`:

```bash
bash verify/rv32if/run_rv32if.sh                    # cả 5 lớp, khoảng 40 phút (ACT4 lâu nhất)
bash verify/rv32if/run_rv32if.sh unit diff xif ctest   # bỏ ACT4 nếu chưa cài riscv-arch-test
```

Kết quả: `verify/rv32if/build/summary.txt`, mỗi lớp một dòng `PASS`/`FAIL`, dòng cuối `RV32IF_VERIFY_PASS`.
Log từng lớp: `verify/rv32if/build/<lớp>.log`.

| Lớp | Lệnh do `run_rv32if.sh` gọi | Dấu hiệu PASS trong log |
|---|---|---|
| unit | `python3 scripts/run_core_if_tests.py --report-dir verify/rv32if/build/unit_report` | `CORE_IF_F26_TESTS_PASS (220/220)` |
| act4 | `python3 scripts/run_act4_rtl.py --all --core_if_xif` | `ACT4_RTL_TESTS_PASS (119/119)` |
| diff | `python3 scripts/run_core_diff.py --core_if_xif` | `CORE_DIFF_PASS` |
| xif | `python3 scripts/run_xif_adapter.py` | `XIF_ADAPTER_ALL_PASS` |
| ctest | `python3 verify/rv32if/ctest/tools/run_rv32if_ctests.py` | `RV32IF_CTEST_PASS` |

Lớp 5 cũng chạy được trên Windows (gcc gọi qua WSL, iverilog trong PATH, giống `verify/matrix/ctest`):

```
python verify\rv32if\ctest\tools\run_rv32if_ctests.py               # 64 test, khoảng 4 phút
python verify\rv32if\ctest\tools\run_rv32if_ctests.py fadd.s lw      # chỉ một số test
python verify\rv32if\ctest\tools\run_rv32if_ctests.py --bram no_change
python verify\rv32if\ctest\tools\run_rv32if_ctests.py --no-xif-checker
```

Kết quả lớp 5: `verify/rv32if/ctest/build/summary.log` (mỗi test: kết quả, case, điểm kiểm tra, chu kỳ),
`verify/rv32if/ctest/build/<lệnh>/<lệnh>.log` (từng case, từng điểm sai), `build/results.json`.
Thư mục `build/` không được commit (`verify/.gitignore`).

Sinh lại test sau khi sửa bộ sinh: `python3 verify/rv32if/ctest/tools/gen_rv32if_ctests.py [tên test ...]`.
`test.c`, `test.s` và `expect.json` là file sinh: muốn sửa thì sửa bộ sinh, không sửa trực tiếp. Sau khi sinh test.c phải chạy
`python3 verify/matrix/ctest/tools/gen_asm.py --rv32if` (gcc -S ra test.s); build chỉ assemble + link test.s, không dịch C.

## 5. Lớp 5 (`ctest/`): cách hoạt động

**Chương trình.** Mỗi case là một vòng lặp đọc bảng toán hạng trong DMEM và chạy đúng một lệnh cần test
bằng inline asm. Thanh ghi, rm, imm, offset nằm cố định trong mã lệnh. Kết quả ghi vào mảng `ct_out[]`.
Với lệnh F: xóa `fflags` trước lệnh, đọc `fflags` sau lệnh; mỗi vector cho 2 điểm kiểm tra (giá trị, cờ).
`ct_out[0]` = số case đã chạy xong. Lệnh `start.S` ghi 1 vào TOHOST khi `main` trả về.

**So sánh.** `expect.json` có `cases[].checks[] = [chỉ số word trong ct_out, giá trị, mask, nhãn]`.
Một test PASS khi đủ 4 điều kiện:
1. mọi điểm kiểm tra đúng;
2. SoC báo halted;
3. `EXIT_CODE` = 1 và không timeout;
4. checker CV-X-IF in `XIF_CHECK summary ... errors 0` (trừ khi chạy với `--no-xif-checker`).

**Golden.**
- RV32I: mô hình Python trong `gen_rv32if_ctests.py` (`R_OPS`, `I_OPS`, `BR`, và các hàm cho load/store).
- RV32F: `scripts/fp32_ref.py`. Tính chính xác bằng phân số, làm tròn một lần, trả cả `fflags`
  (tininess sau làm tròn, NaN chuẩn 0x7FC00000). Đã đối chiếu với Sail qua các testcase ACT4.

**Nội dung case** (danh sách đầy đủ ở đầu mỗi `test.c`):

| Nhóm | Lệnh | Case |
|---|---|---|
| R-type | add sub sll slt sltu xor srl sra or and | 16×16 giá trị biên (0, ±1, INT_MIN/MAX, mẫu bit, 31/32 cho dịch), 64 cặp ngẫu nhiên, rd=rs1=rs2, rd=x0, 3 lệnh phụ thuộc liên tiếp (forwarding) |
| I-type | addi slti sltiu xori ori andi slli srli srai | 8 giá trị imm (0, ±1, 2047, −2048, 0x555, −0x556, 0x7F) hoặc 7 shamt (0..31), mỗi giá trị × 32 giá trị rs1; rd=rs1; rd=x0 |
| U-type | lui auipc | imm biên, cặp lui+addi âm, auipc so với pc của lệnh kế tiếp |
| Branch | beq bne blt bge bltu bgeu | 64 cặp biên (có dấu và không dấu cho kết quả khác nhau), nhảy tới và nhảy lùi; 32 cặp ngẫu nhiên; offset ~2.8 KB; rs1=rs2 |
| Jump | jal jalr | link = pc+4, lệnh bị nhảy qua không chạy, nhảy lùi, offset 4 KB; jalr với imm 0/12/−16/2047/−2048, đích lẻ (bit 0 bị xóa), rd=rs1, rs1 vừa được forwarding, rd=x0 |
| Load | lb lh lw lbu lhu | mọi vị trí byte/half/word trong 32 byte mẫu, mở rộng dấu/không dấu, imm đến 2047/−2048, rd=x0, load-use, rd=rs1 |
| Store | sb sh sw | mọi vị trí trong 16 byte (nền 0xA5), kiểm tra cả 16 byte; store rồi lw ngay; 2 store chồng nhau; ghi x0 |
| F tính toán | fadd.s fsub.s fmul.s fdiv.s | 19×19 giá trị đặc biệt (±0, subnormal, ±max, ±inf, qNaN, sNaN, NaN có payload) × 5 rm tĩnh; 96 cặp có chủ đích (triệt tiêu, gần tràn, kết quả subnormal) × 5 rm; rm=dyn với frm lần lượt 5 chế độ |
| FMA | fmadd.s fmsub.s fnmsub.s fnmadd.s | 10×10×10 bộ đặc biệt (rne); 80 bộ ngẫu nhiên (1/3 có fs3 ≈ −fs1·fs2) × 5 rm; rm=dyn × 5 |
| Căn | fsqrt.s | giá trị đặc biệt, số chính phương, subnormal, số âm (NV) × 5 rm; rm=dyn × 5 |
| Chuyển đổi | fcvt.w.s fcvt.wu.s fcvt.s.w fcvt.s.wu | biên ±2³¹, 2³², tie 0.5/1.5/2.5, 2²⁴+1, INT_MIN × 5 rm; rm=dyn × 5 |
| Không làm tròn | fsgnj.s fsgnjn.s fsgnjx.s fmin.s fmax.s feq.s flt.s fle.s fclass.s | 19×19 giá trị đặc biệt + 64 cặp ngẫu nhiên (fclass: 19 + 64 giá trị) |
| Di chuyển | flw fsw fmv.x.w fmv.w.x | giữ nguyên NaN payload, imm biên, fsw không ghi lan sang word khác, dùng ngay sau flw, fflags = 0 |
| CSR | fcsr | 14 lệnh đủ 6 dạng (csrrw/csrrs/csrrc/csrrwi/csrrsi/csrrci) trên fflags/frm/fcsr, bit ngoài mask, rs1=x0/uimm=0 không ghi; fflags cộng dồn (DZ, NX, NV, OF, UF); frm quyết định rm=dyn, rm tĩnh không bị frm ảnh hưởng |

**Kết quả** (2026-11-30, RTL `3ae4b2c`, iverilog 12, checker CV-X-IF bật: 0 vi phạm ở mọi test; cổng BRAM
WRITE_FIRST và NO_CHANGE cho cùng kết quả):

| Nhóm | Test PASS | Case PASS | Điểm kiểm tra đúng | Chu kỳ (tổng) |
|---|---|---|---|---|
| R-type | 10/10 | 50/50 | 3760/3760 | 83,900 |
| I-type | 9/9 | 87/87 | 2424/2424 | 49,383 |
| U-type | 2/2 | 5/5 | 20/20 | 332 |
| Branch | 6/6 | 30/30 | 1056/1056 | 44,658 |
| Jump | 2/2 | 10/10 | 15/15 | 370 |
| Load | 5/5 | 20/20 | 124/124 | 1,969 |
| Store | 3/3 | 6/6 | 121/121 | 2,939 |
| F tính toán | 4/4 | 60/60 | 19240/19240 | 469,531 |
| FMA | 4/4 | 44/44 | 12000/12000 | 288,104 |
| Căn | 1/1 | 10/10 | 1080/1080 | 35,425 |
| Chuyển đổi | 4/4 | 40/40 | 3780/3780 | 78,028 |
| Không làm tròn | 9/9 | 17/17 | 7222/7222 | 142,831 |
| Di chuyển | 4/4 | 6/6 | 238/238 | 4,274 |
| CSR | 1/1 | 3/3 | 67/67 | 1,132 |
| **Tổng** | **64/64** | **388/388** | **51147/51147** | 1,202,876 |

**Kiểm tra độ nhạy của bộ test.** Sửa một giá trị mong đợi (fflags của `fadd.s`, rne, +0 + +0)
→ runner báo FAIL đúng điểm đó. Sinh lại → file giống hệt bản cũ (cùng md5).

**Ngoài phạm vi:**
- `fence`, `ecall`, `ebreak` (core không có trap);
- truy cập lệch địa chỉ (misaligned);
- rm dự trữ 5/6 và frm không hợp lệ (spec yêu cầu illegal instruction, core không có trap);
- giá trị `fcsr` lúc reset (điểm này có mask 0 trong test `fcsr`).

## 6. Quan hệ với các phần khác của `verify/`

`verify/system/tb_top` có T01–T04, là 4 kịch bản chỉ gồm lệnh scalar. Chúng chạy trên `core_matrix`
(không XIF, bộ nhớ 1 KB) và không có trong `verify/fpga`. Lớp 5 bao phủ cùng nội dung trên SoC hiện tại:

| tb_top | Nội dung | Test tương ứng ở lớp 5 |
|---|---|---|
| T01 RV32I ALU | R/I/U-type, chuỗi phụ thuộc | 10 test R-type (case "3 lệnh phụ thuộc liên tiếp"), 9 test I-type, `lui`, `auipc` |
| T02 Load/store | byte/half/word, có/không dấu, offset âm | `lb lh lw lbu lhu sb sh sw` |
| T03 Branch/jump | 6 loại nhảy/không nhảy, vòng lặp, jal/jalr | 6 test branch, `jal`, `jalr` |
| T04 RV32F | flw/fsw, add/sub/mul/div/sqrt, FMA, min/max, sgnj, so sánh, cvt nhiều rm, fmv, fclass, fcsr/fflags | 26 test RV32F + `fcsr` |

Vì vậy không cần chuyển T01–T04 sang SoC.

## 7. Việc còn mở

1. **ACT4 trên netlist cho `3ae4b2c`.**
   - Cần Vivado:
     `./scripts/run_vivado_kv260.sh 10 netlist --core_if_xif`, rồi `python3 scripts/run_act4_netlist.py all --core_if_xif`.
   - Kết quả ghi vào `reports/act4_netlist/results_default_core_if_xif.csv`.

2. **Đưa lớp 5 vào gói board** — ĐÃ LÀM 2026-12-06: scenario `rv32if_insn` (`build_rv32if_insn` trong
   `verify/fpga/tools/build_fpga.py`, báo cáo `report_rv32if_insn` trong `fpga_check.py`). Ghi chú cũ:
   `build_s1` (nay là `build_matrix_insn`) chỉ đọc
   `verify/matrix/ctest/tests/test_list.txt` và lọc `kind == "matrix"`. Thay đổi cần làm:
   - đọc thêm `verify/rv32if/ctest/tests/test_list.txt`, với `kind` = `rv32i` / `rv32f`;
   - biên dịch `runtime/start.S` + `verify/rv32if/ctest/tests/<t>/test.s` (gcc -S của test.c) với `runtime/link.ld`.
     `runtime/ctest.s` không cần nhưng thêm vào cũng không lỗi;
   - `label_s1` tách lệnh ma trận theo `.word` trong `test.s`. Test RV32IF không có `.word` nên sẽ có cảnh báo
     "khong khop duoc .word". Phần tính chu kỳ từng lệnh của `tb_fpga_soc.sv` cũng chỉ áp dụng cho lệnh qua CV-X-IF.
     Với test RV32IF chỉ cần kết quả đúng và `CYCLES` toàn chương trình khớp mô phỏng;
   - mọi chương trình lớp 5 đều vừa IMEM 16 KB / DMEM 64 KB (đã kiểm tra lúc build: link.ld có ASSERT).

   Chưa sửa vì `build_fpga.py` thuộc phần `verify/fpga`; cần thống nhất trước khi sửa.

3. **Chạy trên board.** Cần bitstream build từ đúng RTL đã mô phỏng (`3ae4b2c`, ví dụ
   `./scripts/run_vivado_soc_xif.sh 115 full` → pl_clk0 111.11 MHz). So `CYCLES` của board với `sim.json`.

4. **Bật checker CV-X-IF trong các flow ma trận** (`verify/matrix/ctest`, `system` / `random` trong `verify/fpga`). Cách làm:
   - thêm `tb/xif/xif_checker.sv` ngay sau `cvxif_pkg.sv` trong danh sách file;
   - biên dịch với `-DXIF_CHECKER`;
   - đọc dòng `XIF_CHECK summary: ... errors N` ở cuối log, PASS khi N = 0 và không có dòng `XIF_CHECK_ERRORS`.

   Xem `build_tb` trong `ctest/tools/run_rv32if_ctests.py` để có ví dụ.

## 8. Lịch sử

- 2026-11-30 (`b0795eb`):
  - thêm `ctest/`, `run_rv32if.sh` và README này;
  - sửa `tb/core_if/tb_fp_mem_decode.v`: bỏ hai cổng `valid` / `load_control` mà commit `55f7481`
    đã xóa khỏi `controlunit`. Trước bản sửa, lớp 1 không biên dịch được.
