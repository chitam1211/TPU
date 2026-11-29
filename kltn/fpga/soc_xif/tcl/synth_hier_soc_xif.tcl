# Out-of-context synthesis of rv32if_xif_soc alone with a chosen -flatten_hierarchy, to see how big each
# RTL module is when synthesis may not optimize across module boundaries (Vivado 2022.2, batch):
#   vivado -mode batch -source synth_hier_soc_xif.tcl -tclargs <none|rebuilt|full> <out_dir>
# Same sources and IMEM/DMEM parameters as build_soc_xif.tcl (16 KB / 64 KB). Writes
# <out_dir>/utilization_hier.rpt, utilization.rpt and synth_<mode>.dcp. Used by
# scripts/soc_xif_hier_report.py (section "where did the logic of the flattened blocks go").
set mode [lindex $argv 0]
set out_dir [file normalize [lindex $argv 1]]
set kltn_root [file normalize [file join [file dirname [info script]] .. .. ..]]
proc rtl {args} { return [file join $::kltn_root rtl {*}$args] }
file mkdir $out_dir

set v_files {}
foreach f [lsort [glob [rtl core_if_xif *.v]]] {
    if {[file tail $f] ne "Microprocessor.v"} { lappend v_files $f }
}
lappend v_files [rtl core_matrix_xif halt_detect.v] [rtl core_matrix_xif rv32if_xif_soc.v]
set sv_files [list [rtl core_if_xif cvxif_pkg.sv]]
foreach f [lsort [glob [rtl matrix_if *.sv]]] {
    set xif [rtl matrix_if_xif [file tail $f]]
    lappend sv_files [expr {[file exists $xif] ? $xif : $f}]
}
lappend sv_files [rtl core_if_xif matrix_xif_adapter.sv] [rtl core_matrix_xif matrix_xif_coproc.sv] \
                 [rtl core_matrix_xif core_matrix_xif.sv]

set_part xck26-sfvc784-2LV-c
read_verilog $v_files
read_verilog -sv $sv_files
set t0 [clock seconds]
synth_design -top rv32if_xif_soc -part xck26-sfvc784-2LV-c -mode out_of_context \
    -flatten_hierarchy $mode -generic IMEM_AW=14 -generic DMEM_AW=16
puts "synthesis ($mode): [expr {([clock seconds] - $t0) / 60}] min"
report_utilization -hierarchical -hierarchical_depth 12 -file [file join $out_dir utilization_hier.rpt]
report_utilization -file [file join $out_dir utilization.rpt]
write_checkpoint -force [file join $out_dir synth_$mode.dcp]
puts "SYNTH_HIER_DONE $mode $out_dir"
