# =============================================================================
# Vivado 2022.2 simulation of the SoC block design with the real Xilinx IP (xsim).
#
# Block design system_sim = the board design of build_soc_xif.tcl with the Zynq PS taken out:
#   S_AXI (external AXI4 slave port, = ps/M_AXI_HPM0_FPD) --> SmartConnect --+--> rvm/s_axi
#                                                                           +--> imem_ctrl --> imem_bram
#                                                                           +--> dmem_ctrl --> dmem_bram
#   clk (= pl_clk0, 100 MHz), resetn (= pl_resetn0) --> proc_sys_reset, irq (= pl_ps_irq0) out.
# The IP cells and their settings are copied from build_soc_xif.tcl (keep both in step), the address
# map is the same. Testbench: tb/soc_xif/tb_soc_xif_bd.sv (plays the PS), cases from
# tb/soc_xif/bd_cases.py prepare.
#
#   vivado -mode batch -source sim_soc_xif.tcl -tclargs <stage> <report_dir> <build_dir> <cases>
#     stage    behav:   behavioral simulation (RTL + IP simulation models)
#              mass:    the same simulation with +sparse load / read-back (only up to the last
#                       non-zero word) and a 2e9-cycle cap, for long lists (cases_mass.txt, ~1000)
#              netlist: synthesis + implementation of system_sim (out of context, 100 MHz), then
#                       post-implementation functional simulation of the routed netlist
#     cases    case list (absolute path), e.g. tb/soc_xif/build/bd_cases/cases_behav.txt
# Started by scripts/run_soc_xif_verify.ps1. Results in <report_dir>: bd_sim_<stage>.txt (CASE and
# CHECK lines, BD_TB_DONE), xsim_<stage>.log, address_map.txt; netlist also timing / utilization.
# =============================================================================
set stage      behav
set report_dir ""
set build_dir  ""
set cases      ""
foreach {i var} {0 stage 1 report_dir 2 build_dir 3 cases} {
    if {[llength $argv] > $i && [lindex $argv $i] ne ""} { set $var [lindex $argv $i] }
}
if {$stage ni {behav mass netlist bd}} { error "stage must be behav, mass, netlist or bd, got '$stage'" }

set clk_mhz 100
set imem_kb 16
set dmem_kb 64
set base_regs 0xA0000000
set base_imem 0xA0010000
set base_dmem 0xA0020000

set soc_dir   [file normalize [file join [file dirname [info script]] ..]]
set kltn_root [file normalize [file join $soc_dir .. ..]]
if {$build_dir eq ""}  { set build_dir  [file join $soc_dir build sim_$stage] }
if {$report_dir eq ""} { set report_dir [file join $build_dir reports] }
if {$cases eq ""} {
    set cases [file join $kltn_root tb soc_xif build bd_cases [expr {$stage in {netlist mass} ? "cases_$stage.txt" : "cases_behav.txt"}]]
}
set build_dir  [file normalize $build_dir]
set report_dir [file normalize $report_dir]
set cases      [file normalize $cases]
if {$stage ne "bd" && ![file isfile $cases]} { error "case list $cases not found: run python3 tb/soc_xif/bd_cases.py prepare" }
set proj_dir   [file join $build_dir proj]
set proj_name  soc_sim
set bd_name    system_sim
file mkdir $report_dir

proc rtl {args} { return [file join $::kltn_root rtl {*}$args] }
proc log2 {n} { set k 0; while {(1 << $k) < $n} { incr k }; if {(1 << $k) != $n} { error "$n is not a power of 2" }; return $k }
set imem_aw [log2 [expr {$imem_kb * 1024}]]
set dmem_aw [log2 [expr {$dmem_kb * 1024}]]

# ------------------------------------------------------------------ RTL sources (as build_soc_xif.tcl)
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
set tb_file [file join $kltn_root tb soc_xif tb_soc_xif_bd.sv]
foreach f [concat $v_files $sv_files [list $tb_file]] {
    if {![file isfile $f]} { error "Missing source: $f" }
}

create_project $proj_name $proj_dir -part xck26-sfvc784-2LV-c -force
set_property target_language Verilog [current_project]
set_property simulator_language Mixed [current_project]
add_files -norecurse $sv_files
set_property file_type SystemVerilog [get_files $sv_files]
add_files -norecurse $v_files
add_files -fileset sim_1 -norecurse $tb_file
set_property file_type SystemVerilog [get_files $tb_file]
update_compile_order -fileset sources_1

# ------------------------------------------------------------------ block design system_sim
proc ipdef {name} {
    set d [lindex [lsort -dictionary [get_ipdefs -all "xilinx.com:ip:${name}:*"]] end]
    if {$d eq ""} { error "IP xilinx.com:ip:$name not found in the catalog" }
    return $d
}
create_bd_design $bd_name

# The PS side: clock, reset, interrupt and the HPM0 master as ports
set p_clk [create_bd_port -dir I -type clk -freq_hz [expr {$clk_mhz * 1000000}] clk]
set p_rst [create_bd_port -dir I -type rst resetn]
set_property CONFIG.POLARITY ACTIVE_LOW $p_rst
create_bd_port -dir O -type intr irq
set s_axi [create_bd_intf_port -mode Slave -vlnv xilinx.com:interface:aximm_rtl:1.0 S_AXI]
set_property -dict [list CONFIG.PROTOCOL {AXI4} CONFIG.ADDR_WIDTH {32} CONFIG.DATA_WIDTH {32} \
    CONFIG.ID_WIDTH {0} CONFIG.HAS_BURST {1} CONFIG.HAS_LOCK {1} CONFIG.HAS_CACHE {1} CONFIG.HAS_PROT {1} \
    CONFIG.HAS_QOS {1} CONFIG.HAS_REGION {0} CONFIG.ARUSER_WIDTH {0} CONFIG.AWUSER_WIDTH {0} \
    CONFIG.READ_WRITE_MODE {READ_WRITE} CONFIG.FREQ_HZ [expr {$clk_mhz * 1000000}]] $s_axi
set_property -dict [list CONFIG.ASSOCIATED_BUSIF {S_AXI} CONFIG.ASSOCIATED_RESET {resetn}] $p_clk

# From here the cells are those of build_soc_xif.tcl
set rst [create_bd_cell -type ip -vlnv [ipdef proc_sys_reset] rst_pl]
set sc  [create_bd_cell -type ip -vlnv [ipdef smartconnect] axi_sc]
set_property -dict [list CONFIG.NUM_SI {1} CONFIG.NUM_MI {3}] $sc

set rvm [create_bd_cell -type module -reference rv32if_xif_soc rvm]
set_property -dict [list CONFIG.IMEM_AW $imem_aw CONFIG.DMEM_AW $dmem_aw] $rvm

foreach mem {imem dmem} {
    set ctrl [create_bd_cell -type ip -vlnv [ipdef axi_bram_ctrl] ${mem}_ctrl]
    set_property -dict [list CONFIG.PROTOCOL {AXI4} CONFIG.DATA_WIDTH {32} CONFIG.SINGLE_PORT_BRAM {1} \
                             CONFIG.ECC_TYPE {0}] $ctrl
    set bram [create_bd_cell -type ip -vlnv [ipdef blk_mem_gen] ${mem}_bram]
    if {[catch { set_property CONFIG.use_bram_block {BRAM_Controller} $bram } msg]} {
        puts "INFO: use_bram_block not set on ${mem}_bram ($msg)"
    }
    set_property -dict [list CONFIG.Memory_Type {True_Dual_Port_RAM} \
                             CONFIG.Enable_B {Use_ENB_Pin} CONFIG.Use_RSTB_Pin {true} \
                             CONFIG.Port_B_Clock $clk_mhz CONFIG.Port_B_Write_Rate {50} \
                             CONFIG.Port_B_Enable_Rate {100}] $bram
    catch { set_property CONFIG.EN_SAFETY_CKT {false} $bram }
    connect_bd_intf_net [get_bd_intf_pins ${mem}_ctrl/BRAM_PORTA] [get_bd_intf_pins ${mem}_bram/BRAM_PORTA]
    connect_bd_intf_net [get_bd_intf_pins rvm/[string toupper $mem]] [get_bd_intf_pins ${mem}_bram/BRAM_PORTB]
    set bytes [expr {[set ${mem}_kb] * 1024}]
    catch { set_property CONFIG.MEM_SIZE $bytes [get_bd_intf_pins rvm/[string toupper $mem]] }
}

connect_bd_intf_net $s_axi                            [get_bd_intf_pins axi_sc/S00_AXI]
connect_bd_intf_net [get_bd_intf_pins axi_sc/M00_AXI] [get_bd_intf_pins rvm/s_axi]
connect_bd_intf_net [get_bd_intf_pins axi_sc/M01_AXI] [get_bd_intf_pins imem_ctrl/S_AXI]
connect_bd_intf_net [get_bd_intf_pins axi_sc/M02_AXI] [get_bd_intf_pins dmem_ctrl/S_AXI]

connect_bd_net $p_clk \
    [get_bd_pins rst_pl/slowest_sync_clk] [get_bd_pins axi_sc/aclk] \
    [get_bd_pins rvm/s_axi_aclk] [get_bd_pins imem_ctrl/s_axi_aclk] [get_bd_pins dmem_ctrl/s_axi_aclk]
connect_bd_net $p_rst [get_bd_pins rst_pl/ext_reset_in]
connect_bd_net [get_bd_pins rst_pl/peripheral_aresetn] \
    [get_bd_pins axi_sc/aresetn] [get_bd_pins rvm/s_axi_aresetn] \
    [get_bd_pins imem_ctrl/s_axi_aresetn] [get_bd_pins dmem_ctrl/s_axi_aresetn]
connect_bd_net [get_bd_pins rvm/irq] [get_bd_ports irq]

set aspace [get_bd_addr_spaces S_AXI]
if {[llength $aspace] != 1} { error "address space of port S_AXI not found (all: [get_bd_addr_spaces])" }
proc map_slave {intf offset range} {
    set seg [get_bd_addr_segs -quiet ${intf}/*]
    if {[llength $seg] != 1} { set seg [get_bd_addr_segs -quiet -of_objects [get_bd_intf_pins $intf]] }
    if {[llength $seg] != 1} { error "No single address segment for $intf (found '$seg'; all: [get_bd_addr_segs])" }
    assign_bd_address -offset $offset -range $range -target_address_space $::aspace $seg -force
}
map_slave rvm/s_axi       $base_regs 4K
map_slave imem_ctrl/S_AXI $base_imem ${imem_kb}K
map_slave dmem_ctrl/S_AXI $base_dmem ${dmem_kb}K

validate_bd_design

proc prop {name obj} { if {[catch { get_property $name $obj } v]} { return "" }; return $v }
set fh [open [file join $report_dir address_map.txt] w]
puts $fh "system_sim (board design without the PS), stage $stage"
foreach seg [lsort [get_bd_addr_segs -of_objects $aspace]] {
    puts $fh [format "%-26s 0x%08X   %s" [get_property NAME $seg] [get_property OFFSET $seg] [get_property RANGE $seg]]
}
foreach mem {imem dmem} {
    set c [get_bd_cells ${mem}_bram]
    set type  [prop CONFIG.Memory_Type $c]
    set depth [prop CONFIG.Write_Depth_A $c]
    set width [prop CONFIG.Write_Width_A $c]
    set rega  [prop CONFIG.Register_PortA_Output_of_Memory_Primitives $c]
    set regb  [prop CONFIG.Register_PortB_Output_of_Memory_Primitives $c]
    puts $fh "${mem}_bram: $type, $depth x $width bit, output register A/B $rega/$regb"
    if {$type ne "True_Dual_Port_RAM" || $width != 32 || $depth != [set ${mem}_kb] * 256 ||
        [string equal -nocase $rega true] || [string equal -nocase $regb true]} {
        close $fh
        error "${mem}_bram is not the board configuration: $type, $depth x $width, output register $rega/$regb"
    }
}
close $fh

regenerate_bd_layout
save_bd_design
set bd_file [get_files ${bd_name}.bd]
set_property synth_checkpoint_mode None $bd_file        ;# one global synthesis (netlist stage)
generate_target all $bd_file
set wrapper [make_wrapper -files $bd_file -top]
add_files -norecurse $wrapper
set_property top ${bd_name}_wrapper [get_filesets sources_1]
update_compile_order -fileset sources_1

# The testbench connects these wrapper ports by name.
set fh [open $wrapper r]; set wtext [read $fh]; close $fh
set missing {}
foreach p {clk resetn irq} { if {![regexp "\\m${p}\\M" $wtext]} { lappend missing $p } }
foreach ch {aw ar} {
    foreach s {addr len size burst lock cache prot qos valid ready} {
        if {![regexp "\\mS_AXI_${ch}${s}\\M" $wtext]} { lappend missing S_AXI_${ch}${s} }
    }
}
foreach s {wdata wstrb wlast wvalid wready bresp bvalid bready rdata rresp rlast rvalid rready} {
    if {![regexp "\\mS_AXI_${s}\\M" $wtext]} { lappend missing S_AXI_$s }
}
if {[llength $missing]} {
    error "wrapper $wrapper lacks ports [join $missing {, }] used by tb_soc_xif_bd.sv:\n[regexp -all -inline -line {^\s*(input|output).*$} $wtext]"
}
foreach s {awregion arregion awid arid bid rid awuser aruser} {
    if {[regexp "\\mS_AXI_${s}\\M" $wtext]} { error "wrapper has port S_AXI_$s, not driven by tb_soc_xif_bd.sv" }
}
if {$stage eq "bd"} {
    set fh [open [file join $report_dir bd_sim_bd.txt] w]
    puts $fh "system_sim block design and wrapper ports OK: [file join $proj_dir $proj_name.xpr]"
    close $fh
    return
}

# ------------------------------------------------------------------ simulation settings
set sim [get_filesets sim_1]
set_property top tb_soc_xif_bd $sim
set_property top_lib xil_defaultlib $sim
update_compile_order -fileset sim_1
# Quoted: simulate.bat passes these through cmd, which splits unquoted arguments at "=".
set plus "-testplusarg \"cases=$cases\" -testplusarg \"tag=$stage\""
if {$stage eq "netlist"} { append plus " -testplusarg sparse" }
if {$stage eq "mass"}    { append plus " -testplusarg sparse -testplusarg \"sim_cap=2000000000\"" }
set_property -name {xsim.simulate.xsim.more_options} -value $plus -objects $sim
set_property -name {xsim.simulate.runtime} -value {all} -objects $sim
set_property -name {xsim.simulate.log_all_signals} -value {false} -objects $sim
# Keep xsim.elaborate.debug_level at its default (typical): with "off" or "wave", xelab 2022.2
# crashes (EXCEPTION_ACCESS_VIOLATION) while compiling the SmartConnect s00_mmu.

proc sim_report {stage minutes} {
    global proj_dir proj_name report_dir
    set logs [glob -nocomplain [file join $proj_dir $proj_name.sim sim_1 * xsim simulate.log] \
                               [file join $proj_dir $proj_name.sim sim_1 * * xsim simulate.log]]
    set out [file join $report_dir bd_sim_$stage.txt]
    set fh [open $out w]
    puts $fh "tb_soc_xif_bd on system_sim, stage $stage, simulation time $minutes min"
    if {![llength $logs]} {
        puts $fh "BD_SIM_NO_LOG: no simulate.log under [file join $proj_dir $proj_name.sim]"
        close $fh
        return
    }
    set log [lindex $logs 0]
    file copy -force $log [file join $report_dir xsim_$stage.log]
    foreach other {elaborate.log compile.log xvlog.log xelab.log} {
        set f [file join [file dirname $log] $other]
        if {[file isfile $f]} { file copy -force $f [file join $report_dir ${stage}_$other] }
    }
    set lf [open $log r]; set text [read $lf]; close $lf
    set done 0
    foreach line [split $text "\n"] {
        if {[regexp {^(tb_soc_xif_bd:|CASE |CHECK |BD_TB_DONE|Fatal|FATAL|ERROR)} $line]} { puts $fh $line }
        if {[string match "BD_TB_DONE*" $line]} { set done 1 }
    }
    if {!$done} { puts $fh "BD_TB_DONE missing: the simulation stopped early, see xsim_$stage.log" }
    close $fh
}

set t0 [clock seconds]
if {$stage in {behav mass}} {
    launch_simulation -simset sim_1 -mode behavioral
    close_sim -quiet
    sim_report $stage [expr {([clock seconds] - $t0) / 60}]
    return
}

# ------------------------------------------------------------------ netlist: OOC implementation
set xdc [file join $build_dir system_sim_ooc.xdc]
set fh [open $xdc w]
puts $fh "create_clock -period [format %.3f [expr {1000.0 / $clk_mhz}]] -name clk \[get_ports clk\]"
close $fh
add_files -fileset constrs_1 -norecurse $xdc
set_property -name {STEPS.SYNTH_DESIGN.ARGS.MORE OPTIONS} -value {-mode out_of_context} -objects [get_runs synth_1]
launch_runs impl_1 -to_step route_design -jobs 4
wait_on_run impl_1
foreach r {synth_1 impl_1} {
    set st [get_property STATUS [get_runs $r]]
    puts "INFO: $r: $st"
    if {![string match "*Complete*" $st] || [string match "*ERROR*" $st]} {
        error "$r failed ($st): see [file join $proj_dir $proj_name.runs $r runme.log]"
    }
}
open_run impl_1
report_timing_summary -max_paths 10 -file [file join $report_dir netlist_timing_summary.rpt]
report_utilization -hierarchical -hierarchical_depth 6 -file [file join $report_dir netlist_utilization_hier.rpt]
set impl_min [expr {([clock seconds] - $t0) / 60}]
close_design
set t0 [clock seconds]
launch_simulation -simset sim_1 -mode post-implementation -type functional
close_sim -quiet
sim_report netlist [expr {([clock seconds] - $t0) / 60}]
set fh [open [file join $report_dir bd_sim_netlist.txt] a]
puts $fh "synthesis + implementation (out of context, $clk_mhz MHz): $impl_min min"
close $fh
