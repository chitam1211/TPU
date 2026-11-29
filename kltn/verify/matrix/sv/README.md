# Verify/matrix/sv — testbench SystemVerilog cho 58 lệnh ma trận

Mỗi lệnh ma trận mà RTL hỗ trợ có một thư mục, tên thư mục là tên lệnh. DUT là IP `matrix_core_v2`.
Golden model là reference model SystemVerilog trong `common/`, đối chiếu thêm với RVME (gem5) ở `rvme/`.
Testbench hệ thống (CPU + core ma trận) nằm ở `Verify/system/`.

## Cấu trúc

```
matrix/sv/
├── common/
│   ├── tb_matrix_pkg.sv    # encoder lệnh + reference model (int, FP32 FMA chính xác, min/max)
│   └── ip_harness.svh      # môi trường chung cho TB từng lệnh (DUT, bộ nhớ, task, log)
├── tools/                  # gen_*.py: sinh lại 58 testbench (python tools/gen_all.py)
│                           # refresh_excel_results.py: ghi kết quả vào Verify/docs/test_cases.xlsx
│                           # refresh_rvme.py (chạy trong WSL) + rvme_model_exceptions.json
├── rvme/                   # kết quả so với RVME: <lệnh>/rvme_compare.log, results.json, rvme_README.md
└── <lệnh>/                 # 58 thư mục (vd. madd.w.mm, mlae8, mfmacc.s)
    ├── tb_<lệnh>.sv        # testbench của lệnh, có chú thích từng bước/giá trị thanh ghi
    ├── <lệnh>.log          # kết quả: PASS/FAIL từng lệnh, dữ liệu sai, tổng kết
    ├── dut_trace.txt       # trạng thái DUT sau mỗi lệnh (để đối chiếu với RVME)
    └── build/              # file biên dịch, compile*.log, sim*.log
```

## Cách chạy

Yêu cầu Icarus Verilog 12 (`iverilog`, `vvp`) trong PATH.

```powershell
powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1              # tất cả
powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1 -Only mfmacc*  # lọc theo tên
powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1 -NoSystem    # bỏ test hệ thống
powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1 -SystemOnly  # chỉ test hệ thống
```

`run_verify.ps1` nằm ở `Verify/`, chạy cả 58 testbench này và testbench hệ thống trong `Verify/system/`. Chạy toàn bộ mất khoảng 30 giây. Mỗi thư mục có `build/` chứa file biên dịch và `compile*.log`, `sim*.log`.

## Testbench từng lệnh

- **DUT**: `matrix_core_v2` (IP ma trận). Testbench đóng vai CPU: đặt lệnh lên `matrix_valid/insn/rs1/rs2` và giữ cho tới khi có `matrix_done`, đúng như CPU stall.
- **Mỗi case chạy đúng 1 lệnh cần kiểm tra**, nên mỗi case là 1 lệnh PASS hoặc FAIL. Lệnh phụ dùng để cấu hình (`msettile*`) được ghi là `[setup]` và không tính vào số lệnh.
- **Case normal và edge**: tile đầy đủ/chưa đầy, dữ liệu ngẫu nhiên (seed cố định) và giá trị dễ đọc, giá trị biên (INT32_MIN/MAX, ±0, ±inf, NaN, subnormal, tràn số), trùng thanh ghi nguồn/đích, tile rỗng, cấu hình vượt giới hạn (clamp), encoding không hỗ trợ phải bị từ chối.
- **Sau mỗi lệnh, so sánh toàn bộ 8 thanh ghi × 16 word** (vừa kiểm tra đích, vừa phát hiện ghi nhầm), cộng thêm CSR tile, ghi ngược GPR, fflags FP và **toàn bộ 4 KB bộ nhớ** với lệnh load/store.
- **Phần tử ngoài tile `mtilem × mtilen`** được bỏ qua khi so sánh (đặc tả ghi là *agnostic*). Byte lẻ trong word cuối của lệnh load cũng được bỏ qua.
- **FP32**: reference là FMA chính xác tuyệt đối (cộng trên lưới 640 bit, làm tròn RNE, cờ NV/OF/UF/NX, tininess xét sau làm tròn). Reference này đã được đối chiếu chéo với datapath `fp32_fma_pkg` của RTL trên 300.000 vector ngẫu nhiên (gồm subnormal, inf, NaN, triệt tiêu): 0 sai khác.
- **mfmacc.s**: đặc tả cho phép cộng không theo thứ tự (*unordered sum*). Reference cộng theo đúng thứ tự của mảng DiP trong RTL (k = j, j+1, j+2, j+3 mod 4), nên khi so với RVME có thể lệch bit cuối mà vẫn đúng đặc tả (xem case 06).

Ví dụ log khi FAIL (`mrslideup.log`):

```
[CASE 07] edge: imm = 5 -> dac ta chi dung 2 bit thap -> dich 1 hang
    lenh: mrslideup tr0, tr1, 5              insn=0x6e80802b rs1=0x00000000 rs2=0x00000000
    DUT : supported=1 done=1 cycles=36 wb_we=0
    [FAIL] tr0[1][0]: expected=0xf699be26 actual=0x00000000 | src=tr1[0][0]=0xf699be26
    [FAIL] tr0[1][1]: expected=0x95b6bf4d actual=0x00000000 | src=tr1[0][1]=0x95b6bf4d
  => CASE 07 : FAIL (12 loi)
...
   So lenh da chay (instruction under test) : 8
   So lenh PASS                             : 7
   So lenh FAIL                             : 1
   So phep so sanh du lieu (pass/tong)      : 1020/1032
   Cac case FAIL                            : 07
   KET QUA                                  : FAIL
```

## Kết quả hiện tại

| Nhóm | Testbench | Lệnh PASS / FAIL |
|---|---|---|
| Config (7) | 7/7 PASS | 49 / 0 |
| Load/Store (10) | 10/10 PASS | 120 / 0 |
| Matmul int + FP (5) | 5/5 PASS | 55 / 0 |
| Element-wise int (22) | 22/22 PASS | 242 / 0 |
| Element-wise FP (5) | 5/5 PASS | 50 / 0 |
| MISC (9) | 9/9 PASS | 66 / 0 |
| Hệ thống `system/tb_system` (mặc định) | PASS | 99 / 0 |
| Hệ thống `system/tb_system` (FETCH_WORKAROUND) | PASS | 99 / 0 |
| File top (`system/tb_top`, điểm kiểm tra) | PASS | 326 / 0 |

Cập nhật 2026-11-09, sau khi bỏ CV-X-IF (CPU nối thẳng với core ma trận qua `core_matrix.v`): 61/61 testbench PASS.
Các dòng mô tả lỗi bên dưới là lịch sử, đã được sửa trong RTL.

Ở chế độ workaround, **mọi lệnh ma trận đều PASS trong hệ thống**, trừ lệnh bị treo ở lỗi 2.

### Các vấn đề phát hiện (RTL, testbench không sửa RTL)

1. **CPU mất/lặp lệnh khi lệnh ma trận stall pipeline** (lỗi hệ thống, nghiêm trọng).
   - Khi stall, PC đứng yên nhưng `Fetch.v` vẫn để `request = 1`. Bộ nhớ lệnh có output qua thanh ghi nên đọc tiếp `mem[PC]`, ghi đè lệnh đang nằm ở tầng IF.
   - Hậu quả: lệnh thứ 2 sau lệnh ma trận đầu tiên của mỗi chuỗi bị **bỏ qua** (trong log: `msettileki 16`, `mlae32`). Khi lệnh ở EX ngay sau lúc nhả stall không stall, lệnh vào ID bị **thực thi 2 lần**.
   - Cùng nguyên nhân: sau reset, lệnh đầu tiên bị fetch 2 lần.
   - Hướng sửa đề xuất (chưa kiểm chứng): giữ `request = 0` cho bộ nhớ lệnh khi `stall`, giống cách `Fetch.v` đã làm với `load && !valid`.
2. **Hai lệnh ma trận giống hệt nhau đứng liền nhau làm CPU treo vĩnh viễn**.
   - Ví dụ: `madd.w.mm acc1, acc1, acc0` hai lần liên tiếp.
   - Nguyên nhân: `matrix_dispatch.accept_block` chỉ được xoá khi `matrix_valid = 0` hoặc mã lệnh thay đổi.
3. **`lw` ghi sai dữ liệu**.
   - Dữ liệu được chốt trước khi bộ nhớ dữ liệu (output qua thanh ghi) trả giá trị mới, nên lệnh nhận dữ liệu của lần đọc trước.
   - Lệnh nằm ở WB nhiều chu kỳ và lần ghi cuối là 0.
   - Sai cả với `lw` đứng riêng.
4. **`xori/ori/andi/...` có `imm[10] = 1` (immediate âm) bị giải mã thành ADD**.
   - Nguyên nhân: `rme_rtl/control_decoder.v` kiểm tra `fun7 = instruction[30]` cho cả lệnh I-type.
   - Ví dụ: `xori x24, x17, -1` cho kết quả `x17 - 1`.
   - Bản `core_if/control_decoder.v` đã sửa lỗi này nhưng `core_matrix` không dùng bản đó.
5. **Chỉ số vượt phạm vi** (theo đặc tả chỉ dùng các bit thấp; RTL lại bỏ qua hoặc ghi 0):
   - `mmovw.x.m` / `mmovw.m.x` với `rs1 ≥ 16`: đặc tả lấy 4 bit thấp. RTL đọc ra 0 hoặc không ghi.
   - `mrslidedown/up`, `mcslidedown.w/up.w` với `imm3 ≥ 4`: đặc tả chỉ dùng log2(4) = 2 bit thấp. RTL ghi 0 toàn bộ.
   - Đây là case 07 của 6 thư mục MISC. Nếu nhóm quyết định giữ hành vi của RTL thì cần sửa kỳ vọng trong testbench (`tools/gen_misc.py`).

Ghi chú khác:
- `fflags`/illegal của FP chỉ được giữ trong core (`dut.fp_ew_fflags`, `dut.fp_mac_*`) và chưa nối ra CSR `xmfflags`.
- `xmsaten` và `xmfrm` chưa có đường ghi từ lệnh, nên mọi test chạy với chế độ wrap-around và RNE.

## Nối với RVME

Mỗi testbench ghi `dut_trace.txt` gồm, cho mỗi case: mã lệnh, `rs1`/`rs2`, trạng thái 8 thanh ghi ma trận, CSR tile, bộ nhớ vùng store, và ghi ngược GPR. Khi RVME sẵn sàng, chạy cùng chuỗi lệnh/dữ liệu trên RVME, xuất cùng định dạng, rồi diff hai file để có bảng so sánh RVME ↔ RTL. Các điểm dự kiến lệch nhưng vẫn hợp lệ theo đặc tả:
- Phần tử ngoài tile (agnostic).
- Thứ tự cộng của `mfmacc.s`.
- Giá trị clamp của `msettile*` khi vượt kích thước phần cứng.

## Sinh lại testbench

58 file `tb_*.sv` được sinh từ `tools/` (`python tools/gen_all.py`) và có thể sửa trực tiếp. Lưu ý: chạy lại generator sẽ **ghi đè** các file này. `common/` được viết tay (testbench hệ thống ở `Verify/system/` cũng viết tay).
