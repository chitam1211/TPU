# Where did the logic of the flattened RTL instances go? (Vivado 2022.2, batch)
#   vivado -mode batch -source flatten_trace_soc_xif.tcl -tclargs <synth.dcp> <spec.txt> <out.txt> [prefix]
# <synth.dcp>  synthesized checkpoint of rv32if_xif_soc, e.g. the out-of-context run of the block design
#              cell: <build>/proj/soc.runs/system_rvm_0_synth_1/system_rvm_0.dcp (prefix "inst")
# <spec.txt>   one line per flattened instance: "<path below rv32if_xif_soc> <net> <net> ...", the nets
#              its outputs drive in the parent module (python scripts/soc_xif_hier_report.py spec ...)
# <out.txt>    one line per finding:
#   NET   <inst> <net> <bits found> <hierarchy of the net> <hierarchy of the driving cells:count>
#   NONET <inst> <net>                          (no net of that name left: renamed or optimized away)
#   CONE  <inst> <hierarchy> <LUT> <CARRY8> <MUXF> <FF/DSP/RAM startpoints>
#         combinational cells in the fan-in of those nets, back to the nearest registers, grouped by
#         the hierarchy that now contains them (the cone can also take in logic of neighbouring blocks)
# Names: synthesis renames most cells after the register or net they feed, so the trace follows the
# netlist structure from the RTL output nets instead of searching cell names.
set dcp [lindex $argv 0]; set spec [lindex $argv 1]; set out [lindex $argv 2]
set prefix [expr {[llength $argv] > 3 ? [lindex $argv 3] : "inst"}]
open_checkpoint $dcp
set fh [open $out w]
puts $fh "# checkpoint $dcp"
puts $fh "# top [get_property TOP [current_design]], part [get_property PART [current_design]]"

proc hier_of {cell} {
    set p [get_property PARENT $cell]
    return [expr {$p eq "" ? "<top>" : $p}]
}

# All nets of the design, by full name without the bit index. A net of a flattened instance keeps its
# RTL path as its name ("<kept parent>/u_cu0/load"), so the exact RTL path finds it, at any depth.
set by_name [dict create]
foreach n [get_nets -hier] {
    dict lappend by_name [regsub {\[\d+\]$} [get_property NAME $n] {}] $n
}
puts "nets indexed: [dict size $by_name] names"

set sf [open $spec r]
while {[gets $sf line] >= 0} {
    set line [string trim $line]
    if {$line eq "" || [string index $line 0] eq "#"} { continue }
    set inst [lindex $line 0]
    set rel [string trimleft $inst /]
    set parent_path "$prefix/[file dirname $rel]"
    if {[file dirname $rel] eq "."} { set parent_path $prefix }
    set drivers {}
    foreach sig [lrange $line 1 end] {
        set key "${parent_path}/${sig}"
        if {![dict exists $by_name $key]} { puts $fh "NONET $inst $sig"; continue }
        set nets [dict get $by_name $key]
        set kinds {}; set where {}
        foreach n $nets {
            dict incr where [get_property PARENT_CELL $n]
            foreach p [get_pins -quiet -leaf -of_objects $n -filter {DIRECTION == OUT}] {
                set c [get_cells -of_objects $p]
                dict incr kinds [hier_of $c]
                lappend drivers $p
            }
        }
        set wl {}; dict for {k v} $where { lappend wl "$k:$v" }
        set kl {}; dict for {k v} $kinds { lappend kl "$k:$v" }
        puts $fh "NET $inst $sig [llength $nets] [join $wl ,] [expr {[llength $kl] ? [join $kl ,] : {-}}]"
    }
    if {![llength $drivers]} { continue }
    set cone [all_fanin -quiet -flat -only_cells [lsort -unique $drivers]]
    set cnt [dict create]
    foreach c $cone {
        set r [get_property REF_NAME $c]
        set h [hier_of $c]
        if {![dict exists $cnt $h]} { dict set cnt $h {0 0 0 0} }
        set v [dict get $cnt $h]
        if {[string match LUT* $r]} { lset v 0 [expr {[lindex $v 0] + 1}] } \
        elseif {[string match CARRY* $r]} { lset v 1 [expr {[lindex $v 1] + 1}] } \
        elseif {[string match MUXF* $r]} { lset v 2 [expr {[lindex $v 2] + 1}] } \
        elseif {[regexp {^(FD|RAMB|DSP|SRL|RAM)} $r]} { lset v 3 [expr {[lindex $v 3] + 1}] } \
        else { continue }
        dict set cnt $h $v
    }
    dict for {h v} $cnt { puts $fh "CONE $inst $h [join $v { }]" }
}
close $sf
close $fh
puts "FLATTEN_TRACE_DONE $out"
