# Verify/rv32if — test CPU RV32IF (RV32I + RV32F)

Chỗ đặt test từng lệnh của CPU (scenario 1, phần RV32I / RV32F). Test của core ma trận nằm ở
`Verify/matrix/`, test hệ thống CPU + core ma trận nằm ở `Verify/system/`.

Cấu trúc gợi ý (giống `Verify/matrix/` để hai phần đọc như nhau):

```
rv32if/
├── sv/                     # testbench SystemVerilog
│   ├── common/             # package / harness dùng chung
│   ├── tools/              # script sinh testbench, nếu có
│   └── <lệnh>/             # mỗi lệnh 1 thư mục, vd. add, lw, fadd.s, fmadd.s
│       ├── tb_<lệnh>.sv
│       └── <lệnh>.log
└── ctest/                  # chương trình C / asm chạy trên SoC (nếu có)
    ├── tests/<lệnh>/
    └── tools/
```

Có thể dùng lại từ `Verify/matrix/ctest`:
- `runtime/` (`start.S`, `link.ld`: bản đồ bộ nhớ SoC) và `tb/tb_ctest_soc.sv` (SoC + BRAM, đóng vai PS)
  để chạy chương trình C trên SoC.
- `tools/fp32_ref.py`: golden model RV32F chính xác (có fflags), bản sao `kltn/scripts/fp32_ref.py`.

Muốn đưa test RV32I / RV32F vào gói FPGA thì thêm vào `Verify/fpga/tools/build_fpga.py` (hiện scenario 1
chỉ lấy 58 lệnh ma trận từ `Verify/matrix/ctest`).
