# =============================================================================
# Mo phong xsim block design CUA BOARD (Zynq PS = VIP) voi cac job cua Verify/fpga.
#
#   vivado -mode batch -source sim_board_bd.tcl -tclargs <kltn> <build_dir> <jobs> <tb>
#     kltn       thu muc kltn cua repo (co fpga/soc_xif/tcl/build_soc_xif.tcl)
#     build_dir  thu muc project (tao moi moi lan chay)
#     jobs       danh sach job (tools/bd_sim.py viet): moi dong "<ten> <file job>"
#     tb         Verify/fpga/tb/tb_fpga_bd.sv
#
# Block design = build_soc_xif.tcl che do "bd" (KHONG chep lai cau hinh IP): PS zynq_ultra_ps_e (KR260
# preset, HPM0 32 bit, pl_clk0 100 MHz, pl_ps_irq0), SmartConnect, 2 AXI BRAM Controller, 2 Block Memory
# Generator, proc_sys_reset, rv32if_xif_soc. Khi mo phong, Vivado thay PS bang Zynq UltraScale+ VIP;
# testbench goi API cua VIP (write_data / read_data / write_burst_strb) thay cho phan mem tren ARM.
# Ket qua: <build_dir>/bd_sim.log (ban sao simulate.log cua xsim), tools/bd_sim.py doc va kiem.
# =============================================================================
if {[llength $argv] < 4} { error "can 4 tham so: kltn build_dir jobs tb" }
lassign $argv kltn build_dir jobs tb
set kltn      [file normalize $kltn]
set build_dir [file normalize $build_dir]
set jobs      [file normalize $jobs]
set tb        [file normalize $tb]
foreach f [list [file join $kltn fpga soc_xif tcl build_soc_xif.tcl] $jobs $tb] {
    if {![file isfile $f]} { error "khong thay $f" }
}
file delete -force [file join $build_dir proj]
file mkdir $build_dir

# ---- block design cua board: build_soc_xif.tcl <mhz> bd <report_dir> <build_dir> <board> ----
set ::argv [list 100 bd [file join $build_dir reports] $build_dir kr260]
set ::argc [llength $::argv]
source [file join $kltn fpga soc_xif tcl build_soc_xif.tcl]

# ---- testbench + xsim ----
add_files -fileset sim_1 -norecurse $tb
set_property file_type SystemVerilog [get_files $tb]
set sim [get_filesets sim_1]
set_property top tb_fpga_bd $sim
set_property top_lib xil_defaultlib $sim
update_compile_order -fileset sim_1
# Trong dau ngoac kep: simulate.bat chuyen qua cmd, cmd tach tham so khong co ngoac o dau "=".
set_property -name {xsim.simulate.xsim.more_options} -value "-testplusarg \"jobs=$jobs\"" -objects $sim
set_property -name {xsim.simulate.runtime} -value {all} -objects $sim
set_property -name {xsim.simulate.log_all_signals} -value {false} -objects $sim
# Giu xsim.elaborate.debug_level mac dinh (typical): "off" / "wave" lam xelab 2022.2 crash o SmartConnect.

set t0 [clock seconds]
launch_simulation -simset sim_1 -mode behavioral
close_sim -quiet
set logs [glob -nocomplain [file join $build_dir proj soc.sim sim_1 behav xsim simulate.log]]
if {![llength $logs]} { error "khong co simulate.log trong [file join $build_dir proj soc.sim]" }
file copy -force [lindex $logs 0] [file join $build_dir bd_sim.log]
foreach f {compile.log elaborate.log xvlog.log xelab.log} {
    set p [file join [file dirname [lindex $logs 0]] $f]
    if {[file isfile $p]} { file copy -force $p [file join $build_dir $f] }
}
puts "BD_SIM_DONE [expr {([clock seconds] - $t0) / 60}] phut: [file join $build_dir bd_sim.log]"
