# verify/rv32if — kiểm tra CPU RV32IF (RV32I + RV32F)

DUT: CPU `rtl/core_if_xif` (RV32I + RV32F + CSR `fflags`/`frm`/`fcsr`, có cổng CV-X-IF), trong SoC
`rtl/core_matrix_xif/rv32if_xif_soc.v`. Đây là cùng bộ file RTL dùng để build bitstream (`tb/soc_xif/run.sh`).
Phần core ma trận nằm ở `verify/matrix/`, phần CPU + core ma trận nằm ở `verify/system/` và `verify/fpga/` (S2, S4).

## Tiến độ (để partner theo dõi)

RTL: commit **3ae4b2c** (nhánh `SoC` = `fpga-architecture`, đã có tile load/store liên tục và FP MAC theo hàng).

| # | Lớp | Nội dung | Trạng thái | Ngày |
|---|---|---|---|---|
| 1 | Unit | Từng khối: ALU, register file GPR/FPR, decode, CSR, 6 khối FPU (add/sub, mul, fma, div/sqrt, compare/minmax, convert); các chương trình nhỏ e2e (hazard, CSR, stall) | **PASS** 220/220 | 2026-11-30 |
| 2 | Compliance | ACT4 (riscv-arch-test, so với Sail): 39 ELF RV32I + 80 ELF RV32F | **PASS** 119/119 (RTL) | 2026-11-30 |
| 2b | Compliance netlist | ACT4 trên netlist sau tổng hợp của `core_if_xif`, so cả số chu kỳ với RTL | đang chạy (đêm 2026-11-30) | |
| 3 | Ngẫu nhiên vi sai | 200 chương trình ngẫu nhiên, so với core tham chiếu, 2 cấu hình độ trễ bộ nhớ | **PASS** 200/200 | 2026-11-30 |
| 4 | Giao tiếp CV-X-IF phía CPU | `tb/xif/xif_checker.sv` (7 luật giao thức) + CPU giả với ready/accept/kill/độ trễ ngẫu nhiên | **PASS** 5 seed, 0 lỗi | 2026-11-30 |
| 5 | Từng lệnh trên SoC (`ctest/`) | 64 test: 37 lệnh RV32I, 26 lệnh RV32F, CSR `fcsr`; so kết quả và fflags; chạy được trên board | **PASS** 64/64 test, 51 147/51 147 điểm (2 chế độ BRAM) | 2026-11-30 |
| 6 | Đóng gói board (S1) | đưa `ctest/` vào `verify/fpga/tools/build_fpga.py` | **chưa làm** — cần thống nhất với partner (file của partner) | |
| 7 | Board | chạy gói S1 RV32IF trên KR260 | **chưa làm** — chờ bitstream 3ae4b2c (đang build) | |

Chạy lại tất cả (WSL, từ `kltn/`):

```bash
bash verify/rv32if/run_rv32if.sh                 # 5 lớp, ~40 phút (ACT4 lâu nhất)
bash verify/rv32if/run_rv32if.sh unit ctest      # chỉ một số lớp: unit act4 diff xif ctest
```

Chỉ lớp 5 trên Windows (giống `verify/matrix/ctest`: gcc qua WSL, iverilog trong PATH), đã thử chạy được:

```
python verify\rv32if\ctest\tools\run_rv32if_ctests.py            # 64 test, ~4 phút
python verify\rv32if\ctest\tools\run_rv32if_ctests.py fadd.s lw   # một số lệnh
```

Log ở `verify/rv32if/build/` (không commit), tổng hợp ở `verify/rv32if/build/summary.txt`.
Các lớp 1–4 gọi script và testbench có sẵn trong repo (`scripts/`, `tb/`), không chép sang đây.
Lưu ý lớp 1: unit TB chạy trên `rtl/core_if`; `core_if` và `core_if_xif` chỉ khác `Core.v` (cổng XIF),
mọi khối ALU / FPU / CSR / decode là cùng file nội dung.

## Lớp 5 — test từng lệnh trên SoC (`ctest/`)

```
ctest/
├── tests/<lệnh>/test.c        # chương trình C (FILE SINH), danh sách case ở đầu file
├── tests/<lệnh>/expect.json   # giá trị mong đợi từng điểm kiểm tra (cùng định dạng verify/matrix/ctest)
├── tests/test_list.txt
└── tools/
    ├── gen_rv32if_ctests.py   # sinh tests/ (seed cố định: chạy lại ra đúng file cũ)
    └── run_rv32if_ctests.py   # biên dịch + mô phỏng SoC (iverilog) + so sánh
```

Dùng lại hạ tầng của `verify/matrix/ctest` (không chép): `runtime/start.S`, `runtime/link.ld`
(code 0x0, TOHOST 0x3FF0, dữ liệu 0x4000–0xDFFF), `tb/tb_ctest_soc.sv` (SoC + BRAM model, trình tự AXI
như `soc_host.py`), và các hàm `soc_sources` / `simulate` / `compare` của `tools/run_ctests.py`.

**Cách test.** Mỗi case là một vòng lặp đọc bảng toán hạng trong DMEM, chạy **đúng một lệnh** cần test
(inline asm; thanh ghi, rm, imm, offset cố định trong mã lệnh), ghi kết quả vào `ct_out[]`. Lệnh F: xóa
`fflags` trước lệnh, đọc `fflags` sau lệnh, nên mỗi điểm kiểm tra gồm cả giá trị và cờ.
`ct_out[0]` = số case đã chạy xong. Test PASS khi mọi điểm đúng, chương trình kết thúc
(halted, EXIT_CODE = 1, không timeout) và checker CV-X-IF báo 0 lỗi.

**Golden.**
- RV32I: mô hình Python vài dòng mỗi lệnh trong `gen_rv32if_ctests.py`.
- RV32F: `kltn/scripts/fp32_ref.py` (tính chính xác bằng phân số, làm tròn một lần, có fflags; đã đối
  chiếu với Sail qua ACT4). `verify/matrix/ctest/tools/fp32_ref.py` là bản sao của file này.

**Nội dung case** (chi tiết trong đầu mỗi `test.c`):

| Nhóm | Lệnh | Case |
|---|---|---|
| R-type | add sub sll slt sltu xor srl sra or and | 16×16 giá trị biên (0, ±1, INT_MIN/MAX, mẫu bit, 31/32 cho dịch), 64 ngẫu nhiên, rd=rs1=rs2, rd=x0, 3 lệnh phụ thuộc liên tiếp (forwarding) |
| I-type | addi slti sltiu xori ori andi slli srli srai | 8 imm (0, ±1, 2047, −2048, …) hoặc 7 shamt (0..31) × 32 giá trị rs1, rd=rs1, rd=x0 |
| U-type | lui auipc | imm biên, cặp lui+addi âm, auipc so với pc |
| Branch | beq bne blt bge bltu bgeu | 64 cặp biên (có/không dấu khác nhau) nhảy tới và nhảy lùi, 32 ngẫu nhiên, offset ~2.8 KB, rs1=rs2 |
| Jump | jal jalr | link = pc+4, lệnh bị nhảy qua không chạy, nhảy lùi, offset 4 KB, jalr imm ±/2047/−2048, đích lẻ (bit 0 bị xóa), rd=rs1, rs1 vừa forwarding, rd=x0 |
| Load | lb lh lw lbu lhu | mọi vị trí byte/half/word trong 32 byte mẫu, mở rộng dấu, imm đến 2047/−2048, rd=x0, load-use, rd=rs1 |
| Store | sb sh sw | mọi vị trí, kiểm tra cả 16 byte quanh đích (không lan sang byte khác), store→lw ngay, 2 store chồng nhau, ghi x0 |
| F tính toán | fadd fsub fmul fdiv | 19×19 giá trị đặc biệt (±0, subnormal, ±max, ±inf, qNaN, sNaN, payload) × 5 rm tĩnh; 96 cặp có chủ đích (triệt tiêu, gần tràn, kết quả subnormal) × 5 rm; rm=dyn với frm = 5 chế độ |
| FMA | fmadd fmsub fnmsub fnmadd | 10³ bộ đặc biệt (rne), 80 bộ ngẫu nhiên (1/3 triệt tiêu) × 5 rm, dyn × 5 |
| fsqrt | fsqrt.s | đặc biệt, số chính phương, subnormal, số âm (NV) × 5 rm, dyn × 5 |
| Chuyển đổi | fcvt.w.s fcvt.wu.s fcvt.s.w fcvt.s.wu | biên ±2³¹, 2³², tie 0.5/1.5/2.5, 2²⁴+1, INT_MIN × 5 rm, dyn × 5 |
| Không làm tròn | fsgnj* fmin fmax feq flt fle fclass | 19×19 đặc biệt (NaN payload, ±0, sNaN → NV) + 64 ngẫu nhiên |
| Di chuyển | flw fsw fmv.x.w fmv.w.x | giữ nguyên NaN payload, imm biên, fsw không lan sang word khác, dùng ngay sau flw, fflags = 0 |
| CSR | fcsr | 14 lệnh đủ 6 dạng (csrrw/s/c, csrrwi/si/ci) trên fflags/frm/fcsr, bit ngoài mask, rs1=x0/uimm=0 không ghi; fflags cộng dồn (DZ, NX, NV, OF, UF); frm quyết định rm=dyn, rm tĩnh không bị frm ảnh hưởng |

Ngoài phạm vi (ghi vào giới hạn của báo cáo): `fence`, `ecall`, `ebreak` (core không có trap),
truy cập lệch địa chỉ (misaligned), rm dự trữ 5/6 và frm không hợp lệ (spec: illegal instruction),
lệnh không hợp lệ nói chung (core không có trap illegal instruction).

### Kết quả

2026-11-30, RTL 3ae4b2c, iverilog 12, có `xif_checker` (0 lỗi ở mọi test). Hai chế độ cổng BRAM như
`tb/soc_xif/run.sh`: WRITE_FIRST (mặc định của Block Memory Generator) và NO_CHANGE: **cả hai 64/64 PASS**.
Thời gian chạy ~4 phút cho 64 test.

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
| fsqrt | 1/1 | 10/10 | 1080/1080 | 35,425 |
| Chuyển đổi | 4/4 | 40/40 | 3780/3780 | 78,028 |
| Không làm tròn | 9/9 | 17/17 | 7222/7222 | 142,831 |
| Di chuyển | 4/4 | 6/6 | 238/238 | 4,274 |
| CSR | 1/1 | 3/3 | 67/67 | 1,132 |
| **Tổng** | **64/64** | **388/388** | **51147/51147** | 1,202,876 |

Kiểm tra bộ test không "PASS rỗng": sửa 1 giá trị mong đợi (fflags của `fadd.s rne +0,+0`) → runner báo
FAIL đúng điểm đó; sinh lại → file giống hệt bản cũ (cùng md5, seed cố định).

Từng lệnh (số chu kỳ, case): `verify/rv32if/ctest/build/summary.log`; chi tiết từng điểm sai (nếu có):
`verify/rv32if/ctest/build/<lệnh>/<lệnh>.log`.

## Đối chiếu với `verify/system/tb_top` T01–T04

T01–T04 là 4 kịch bản scalar (viết tay, chạy trên `core_matrix` không có XIF, bộ nhớ 1 KB) và không nằm
trong `verify/fpga`. Lớp 5 thay vai trò đó trên SoC hiện tại và trên board:

| tb_top | Nội dung | Ở lớp 5 |
|---|---|---|
| T01 RV32I ALU | R/I/U-type, chuỗi phụ thuộc | test R-type, I-type, `lui`, `auipc` (case "3 lệnh phụ thuộc liên tiếp") |
| T02 Load/store | byte/half/word, có/không dấu, offset âm | `lb lh lw lbu lhu sb sh sw` (mọi vị trí, imm âm đến −2048) |
| T03 Branch/jump | 6 loại nhảy/không nhảy, vòng lặp, jal/jalr | 6 test branch (tới, lùi, offset lớn), `jal`, `jalr` |
| T04 RV32F | flw/fsw, add/sub/mul/div/sqrt, FMA, min/max, sgnj, so sánh, cvt nhiều rm, fmv, fclass, fcsr/fflags | 26 test RV32F + `fcsr`, mỗi lệnh đủ 5 rm và fflags |

→ Đề nghị partner **không cần** chuyển T01–T04 sang SoC.

## Việc cần phối hợp với partner

1. **S1 trên board**: `verify/fpga/tools/build_fpga.py` hiện chỉ lấy `verify/matrix/ctest` (`kind == "matrix"`).
   `rv32if/ctest` dùng cùng định dạng (`test.c` + `expect.json`, `kind` = `rv32i` / `rv32f`, cùng runtime),
   nên chỉ cần `build_s1` đọc thêm `verify/rv32if/ctest/tests/test_list.txt` và biên dịch không có
   `runtime/ctest.c`. Mình sẽ gửi đề xuất sửa; partner đồng ý thì mới sửa file đó.
2. **Checker CV-X-IF** (`tb/xif/xif_checker.sv`, `+define+XIF_CHECKER`): `run_rv32if_ctests.py` đã bật mặc định.
   Đề nghị bật thêm trong `matrix/ctest` và S2/S4 (thêm file vào `soc_sources()` + `-DXIF_CHECKER`, đọc dòng
   `XIF_CHECK summary ... errors 0` trong log) — khi đó luật giao thức được kiểm tra trên toàn bộ test ma trận.
