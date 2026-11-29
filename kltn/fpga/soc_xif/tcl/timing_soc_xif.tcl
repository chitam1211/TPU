# =============================================================================
# Timing analysis of a routed SoC build (build_soc_xif.tcl, mode full or impl): where the critical
# paths are, block by block, and what limits Fmax. Only reads the checkpoint; nothing is rebuilt.
#
#   vivado -mode batch -source timing_soc_xif.tcl -tclargs <routed.dcp> <report_dir>
# Started by scripts/run_soc_xif_verify.ps1 -Stage timing. Writes in <report_dir>:
#   timing_analysis.txt   summary: clock, WNS/TNS/WHS, Fmax, worst path per block (ending in /
#                         starting in it), near-critical endpoints per block, worst path in detail
#   block_paths.rpt       report_timing of the worst path of each block
#   top_paths.rpt         50 worst setup paths (one per endpoint)
#   design_analysis.rpt   report_design_analysis: path characteristics, logic level distribution
#   qor_suggestions.rpt, methodology.rpt, check_timing.rpt, high_fanout.rpt, clock_utilization.rpt
# =============================================================================
if {[llength $argv] < 2} { error "usage: timing_soc_xif.tcl <routed.dcp> <report_dir>" }
set dcp        [file normalize [lindex $argv 0]]
set report_dir [file normalize [lindex $argv 1]]
file mkdir $report_dir
open_checkpoint $dcp

proc rpt {name} { return [file join $::report_dir $name] }
proc try_cmd {what script} {
    if {[catch {uplevel 1 $script} msg]} { puts "WARNING: $what failed: $msg" }
}

set clk [lindex [get_clocks] 0]
set period [get_property PERIOD $clk]
set wp  [get_timing_paths -max_paths 1 -nworst 1 -setup]
set hp  [get_timing_paths -max_paths 1 -nworst 1 -hold]
set wns [get_property SLACK $wp]
set whs [get_property SLACK $hp]
set tns "?"; set fail "?"
set ts_lines [split [report_timing_summary -no_detailed_paths -return_string] "\n"]
set i [lsearch -regexp $ts_lines {^\s*WNS\(ns\)\s+TNS\(ns\)}]
if {$i >= 0} {
    set v [regexp -inline -all {\S+} [lindex $ts_lines [expr {$i + 2}]]]
    if {[llength $v] >= 3} { lassign $v _w tns fail }
}
proc fmax {slack} {
    if {$slack eq "" || $slack eq "inf"} { return "-" }
    return [format "%.1f" [expr {1000.0 / ($::period - $slack)}]]
}

# Short name of a cell / pin: strip the block design prefix.
proc short {name} {
    regsub {^system_i/} $name {} name
    regsub {^rvm/inst/} $name {rvm/} name
    return $name
}

# ------------------------------------------------------------------ blocks
# Sequential cells (flip-flops, BRAM, DSP registers) of a hierarchy; a block is "<label> <pattern>",
# pattern relative to the top. Blocks are found from the hierarchy, so names need not be known.
set blocks {}
proc add_block {label pattern {exclude ""}} {
    set f "IS_SEQUENTIAL && NAME =~ $pattern"
    if {$exclude ne ""} { append f " && NAME !~ $exclude" }
    set cells [get_cells -quiet -hierarchical -filter $f]
    if {[llength $cells]} { lappend ::blocks [list $label $cells] }
}
set top_children [lsort [get_cells -quiet -filter {IS_PRIMITIVE == 0} system_i/*]]
foreach c $top_children {
    set n [get_property NAME $c]
    if {[string match */rvm $n]} { continue }
    add_block [short $n] $n/*
}
set rvm_inst [lindex [get_cells -quiet system_i/rvm/inst] 0]
if {$rvm_inst ne ""} {
    add_block "rvm glue (registers, counters, irq)" system_i/rvm/inst/* system_i/rvm/inst/u_cm/*
    foreach lvl {system_i/rvm/inst/u_cm system_i/rvm/inst/u_cm/u_core system_i/rvm/inst/u_cm/u_coproc} {
        foreach c [lsort [get_cells -quiet -filter {IS_PRIMITIVE == 0} $lvl/*]] {
            set n [get_property NAME $c]
            if {[string match */u_core $n] || [string match */u_coproc $n]} {
                add_block "[short $n] (all)" $n/*
                continue
            }
            add_block [short $n] $n/*
        }
    }
    # one level deeper inside the matrix core (fp_mac, register file, load/store, ...)
    foreach c [lsort [get_cells -quiet -filter {IS_PRIMITIVE == 0} system_i/rvm/inst/u_cm/u_coproc/*/*]] {
        add_block [short [get_property NAME $c]] [get_property NAME $c]/*
    }
}
set ram [get_cells -quiet -hierarchical -filter {REF_NAME =~ RAMB*}]
if {[llength $ram]} { lappend blocks [list "all BRAM primitives (RAMB*)" $ram] }
set dsp [get_cells -quiet -hierarchical -filter {REF_NAME =~ DSP*}]
if {[llength $dsp]} { lappend blocks [list "all DSP48E2" $dsp] }

proc path_row {p} {
    if {$p eq ""} { return [list "" "" "" "" ""] }
    return [list [get_property SLACK $p] [get_property LOGIC_LEVELS $p] \
                 [short [get_property STARTPOINT_PIN $p]] [short [get_property ENDPOINT_PIN $p]] \
                 [format "%.2f" [get_property DATAPATH_DELAY $p]]]
}

set bp [rpt block_paths.rpt]
file delete -force $bp
set rows {}
foreach b $blocks {
    lassign $b label cells
    set pin [get_timing_paths -quiet -max_paths 1 -nworst 1 -setup -to $cells]
    set pout [get_timing_paths -quiet -max_paths 1 -nworst 1 -setup -from $cells]
    lappend rows [list $label [llength $cells] [path_row $pin] [path_row $pout]]
    if {$pin ne ""} {
        set fh [open $bp a]; puts $fh "\n######## worst path ending in: $label"; close $fh
        report_timing -of_objects $pin -input_pins -append -file $bp
    }
}

# ------------------------------------------------------------------ near-critical endpoints
set near [get_timing_paths -quiet -max_paths 20000 -nworst 1 -setup -slack_lesser_than 1.0]
set bins [dict create]
proc owner {pin} {
    set n [short $pin]
    set parts [split $n /]
    if {[lindex $parts 0] eq "rvm" && [llength $parts] > 3} {
        set d [expr {[lindex $parts 1] eq "u_cm" ? 4 : 2}]
        return [join [lrange $parts 0 [expr {min($d, [llength $parts] - 2)}]] /]
    }
    return [lindex $parts 0]
}
foreach p $near {
    set s [get_property SLACK $p]
    set o [owner [get_property ENDPOINT_PIN $p]]
    set k [expr {$s < 0 ? 0 : ($s < 0.5 ? 1 : 2)}]
    if {![dict exists $bins $o]} { dict set bins $o [list 0 0 0] }
    set l [dict get $bins $o]
    lset l $k [expr {[lindex $l $k] + 1}]
    dict set bins $o $l
}

# ------------------------------------------------------------------ reports
report_timing -max_paths 50 -nworst 1 -sort_by slack -input_pins -file [rpt top_paths.rpt]
try_cmd design_analysis {
    report_design_analysis -timing -max_paths 50 -file [rpt design_analysis.rpt]
    report_design_analysis -logic_level_distribution -logic_level_dist_paths 5000 -append -file [rpt design_analysis.rpt]
}
try_cmd complexity   { report_design_analysis -complexity -hierarchical_depth 4 -file [rpt design_complexity.rpt] }
try_cmd congestion   { report_design_analysis -congestion -file [rpt design_congestion.rpt] }
try_cmd qor          { report_qor_suggestions -max_paths 100 -file [rpt qor_suggestions.rpt] }
try_cmd methodology  { report_methodology -file [rpt methodology.rpt] }
try_cmd check_timing { check_timing -verbose -file [rpt check_timing.rpt] }
try_cmd fanout       { report_high_fanout_nets -timing -load_types -max_nets 30 -file [rpt high_fanout.rpt] }
try_cmd clocks       { report_clock_utilization -file [rpt clock_utilization.rpt] }

# Worst path, cell by cell (what the 28 levels are)
set cells_of_path {}
foreach pin [get_pins -quiet -of_objects $wp] {
    set c [get_cells -quiet -of_objects $pin]
    if {$c eq "" || [lsearch -exact $cells_of_path $c] >= 0} { continue }
    lappend cells_of_path $c
}

# ------------------------------------------------------------------ timing_analysis.txt
set fh [open [rpt timing_analysis.txt] w]
puts $fh "Timing analysis of $dcp"
puts $fh "clock [get_property NAME $clk]: period $period ns ([format %.3f [expr {1000.0 / $period}]] MHz)"
puts $fh [format "WNS %s ns   TNS %s ns   failing endpoints %s   WHS %s ns" $wns $tns $fail $whs]
puts $fh "Fmax estimate of the whole design = 1000 / (period - WNS) = [fmax $wns] MHz"
puts $fh "(an estimate: the router stops improving paths once they meet the constraint; a build at a"
puts $fh " higher clock shows what the tool can really reach, see the clock sweep)"
puts $fh ""
puts $fh "Worst path:"
lassign [path_row $wp] s lv st en dd
puts $fh "  slack $s ns, $lv logic levels, data path $dd ns"
puts $fh "  logic [format %.2f [get_property DATAPATH_LOGIC_DELAY $wp]] ns, route [format %.2f [get_property DATAPATH_NET_DELAY $wp]] ns, skew [get_property SKEW $wp] ns, uncertainty [get_property UNCERTAINTY $wp] ns"
puts $fh "  from $st"
puts $fh "  to   $en"
set types [dict create]
set hiers [dict create]
foreach c $cells_of_path {
    dict incr types [get_property REF_NAME $c]
    dict incr hiers [owner [get_property NAME $c]/x]
}
set tl {}
dict for {k v} $types { lappend tl "$k x$v" }
set hl {}
dict for {k v} $hiers { lappend hl "$k ($v)" }
puts $fh "  cells on the path: [join $tl {, }]"
puts $fh "  blocks on the path: [join $hl {, }]"
puts $fh ""

puts $fh "Worst setup path per block (Fmax = what the block alone would allow; - = no path)"
puts $fh "  ending in the block: paths whose endpoint (flip-flop D, BRAM / DSP input) is in the block"
puts $fh [format "  %-46s %6s | %8s %5s %7s | %8s %5s %7s" block seq "in:slack" lvls Fmax "out:slack" lvls Fmax]
foreach r $rows {
    lassign $r label n pin pout
    puts $fh [format "  %-46s %6s | %8s %5s %7s | %8s %5s %7s" [string range $label 0 45] $n \
        [lindex $pin 0] [lindex $pin 1] [fmax [lindex $pin 0]] [lindex $pout 0] [lindex $pout 1] [fmax [lindex $pout 0]]]
}
puts $fh ""
puts $fh "Start / end points of those worst paths (block_paths.rpt has them in full)"
foreach r $rows {
    lassign $r label n pin pout
    if {[lindex $pin 0] eq ""} { continue }
    puts $fh "  $label"
    puts $fh "    in : [lindex $pin 2] -> [lindex $pin 3]"
    if {[lindex $pout 0] ne ""} { puts $fh "    out: [lindex $pout 2] -> [lindex $pout 3]" }
}
puts $fh ""
puts $fh "Endpoints with setup slack < 1.0 ns ([llength $near] found, at most 20000 listed), by block of the endpoint"
puts $fh [format "  %-50s %8s %10s %10s" block "< 0" "0 .. 0.5" "0.5 .. 1.0"]
foreach o [lsort [dict keys $bins]] {
    lassign [dict get $bins $o] a b c
    puts $fh [format "  %-50s %8s %10s %10s" $o $a $b $c]
}
puts $fh ""
puts $fh "Other reports in this folder: top_paths.rpt, block_paths.rpt, design_analysis.rpt (logic level"
puts $fh "distribution), qor_suggestions.rpt, methodology.rpt, check_timing.rpt, high_fanout.rpt"
close $fh
puts "Timing analysis: [rpt timing_analysis.txt]"
