# Verification of the SoC block design in Vivado 2022.2 (scripts/run_soc_xif_overnight.sh runs them all):
#   -Stage behav    xsim of the block design with the real IP (fpga/soc_xif/tcl/sim_soc_xif.tcl),
#                   cases tb/soc_xif/build/bd_cases/cases_behav.txt (python3 tb/soc_xif/bd_cases.py prepare)
#   -Stage mass     the same xsim with +sparse load / read-back, cases_mass.txt (e.g. 1000 cases)
#   -Stage netlist  out-of-context implementation of that design + post-implementation functional
#                   simulation of the routed netlist (cases_netlist.txt)
#   -Stage bd       only build that block design and check the wrapper ports (a few minutes)
#   -Stage timing   timing analysis of a routed build (fpga/soc_xif/tcl/timing_soc_xif.tcl); -Dcp, or
#                   the routed checkpoint of the newest soc_xif full/impl run in build/vivado/runs
# Folders as run_vivado_soc_xif.ps1: reports/vivado/runs/<yyyyMMdd_HHmmss>_soc_xif_<stage>/ (reports,
# vivado.log, run_info.txt), build/vivado/runs/<same>/ (Vivado project).
#   .\scripts\run_soc_xif_verify.ps1 -Stage behav
#   .\scripts\run_soc_xif_verify.ps1 -Stage timing -Dcp build\vivado\runs\<run>\proj\soc.runs\impl_1\system_wrapper_routed.dcp
param(
    [Parameter(Mandatory=$true)] [ValidateSet("behav", "mass", "netlist", "timing", "bd")] [string]$Stage,
    [string]$Cases = "",
    [string]$Dcp = "",
    [string]$Name = "",
    [string]$VivadoBat = "D:\Xilinx\Vivado\2022.2\bin\vivado.bat"
)
$ErrorActionPreference = "Stop"
$kltnRoot = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (-not (Test-Path -LiteralPath $VivadoBat)) { throw "Vivado launcher not found: $VivadoBat" }

$baseName = if ($Name) { $Name } else { "{0}_soc_xif_{1}" -f (Get-Date -Format "yyyyMMdd_HHmmss"), $Stage }
$runName = $baseName
for ($n = 2; Test-Path -LiteralPath (Join-Path $kltnRoot "reports\vivado\runs\$runName"); $n++) { $runName = "${baseName}_$n" }
$reportDir = Join-Path $kltnRoot "reports\vivado\runs\$runName"
$runDir = Join-Path $kltnRoot "build\vivado\runs\$runName"
New-Item -ItemType Directory -Force $reportDir, $runDir | Out-Null

if ($Stage -eq "timing") {
    if (-not $Dcp) {
        $found = Get-ChildItem -Path (Join-Path $kltnRoot "build\vivado\runs") -Directory |
            Where-Object { $_.Name -match "_soc_xif_(full|impl)_" } | Sort-Object Name -Descending |
            ForEach-Object { Join-Path $_.FullName "proj\soc.runs\impl_1\system_wrapper_routed.dcp" } |
            Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1
        if (-not $found) { throw "No routed checkpoint of a soc_xif full/impl run in build\vivado\runs; give -Dcp" }
        $Dcp = $found
    }
    $Dcp = (Resolve-Path -LiteralPath $Dcp).Path
    $tcl = Join-Path $kltnRoot "fpga\soc_xif\tcl\timing_soc_xif.tcl"
    $tclArgs = @($Dcp, $reportDir)
    $result = Join-Path $reportDir "timing_analysis.txt"
} else {
    if ($Stage -eq "bd") {
        $Cases = "-"                               # block design + wrapper check only
    } else {
        if (-not $Cases) { $Cases = Join-Path $kltnRoot ("tb\soc_xif\build\bd_cases\cases_{0}.txt" -f $Stage) }
        if (-not (Test-Path -LiteralPath $Cases)) { throw "Case list not found: $Cases (python3 tb/soc_xif/bd_cases.py prepare)" }
        $Cases = (Resolve-Path -LiteralPath $Cases).Path -replace '\\', '/'
    }
    $tcl = Join-Path $kltnRoot "fpga\soc_xif\tcl\sim_soc_xif.tcl"
    $tclArgs = @($Stage, $reportDir, $runDir, $Cases)
    $result = Join-Path $reportDir "bd_sim_$Stage.txt"
}

$started = Get-Date
$info = @("design      : rv32if_xif_soc block design, stage $Stage ($tcl)",
          "started     : $($started.ToString('yyyy-MM-dd HH:mm:ss'))", "vivado      : $VivadoBat",
          "reports+log : $reportDir", "build       : $runDir")
if ($Stage -eq "timing") { $info += "checkpoint  : $Dcp" } else { $info += "cases       : $Cases" }
try {
    $info += "git commit  : $(& git -C $kltnRoot log -1 --format="%h %ad %s" --date=format:"%Y-%m-%d %H:%M" 2>$null)"
    $dirty = @(& git -C $kltnRoot status --short -- rtl fpga tb/soc_xif 2>$null)
    $info += "uncommitted : $(if ($dirty.Count) { "$($dirty.Count) file(s) in rtl/ fpga/ tb/soc_xif/" } else { 'none in rtl/ fpga/ tb/soc_xif/' })"
    $info += $dirty | ForEach-Object { "    $_" }
} catch { $info += "git         : not available" }
$infoPath = Join-Path $reportDir "run_info.txt"
$info | Set-Content -LiteralPath $infoPath -Encoding utf8

Write-Host "Vivado 2022.2 batch: SoC $Stage"
Write-Host "Run folder: $reportDir"
$log = Join-Path $reportDir "vivado.log"
# launch_simulation runs "compile.bat" etc. from the simulation folder through cmd, which fails
# ("'compile.bat' is not recognized") when this variable is set in the calling environment.
Remove-Item Env:NoDefaultCurrentDirectoryInExePath -ErrorAction SilentlyContinue
Push-Location $runDir
try {
    & $VivadoBat -mode batch -source $tcl -log $log -journal (Join-Path $reportDir "vivado.jou") -tclargs @tclArgs | Out-Host
} finally { Pop-Location }
$status = "completed"
if ($LASTEXITCODE -eq -1073741819) { $status = "FAILED: Vivado crashed with 0xC0000005 (access violation)" }
elseif ($LASTEXITCODE -ne 0) { $status = "FAILED: Vivado exited with code $LASTEXITCODE (see $log)" }
elseif (-not (Test-Path -LiteralPath $result)) { $status = "FAILED: Vivado returned without producing $result" }
Add-Content -LiteralPath $infoPath -Encoding utf8 -Value @(
    "finished    : $((Get-Date).ToString('yyyy-MM-dd HH:mm:ss'))  ($([int]((Get-Date) - $started).TotalMinutes) min)",
    "status      : $status")
Write-Host ""
if (Test-Path -LiteralPath $result) { Get-Content -LiteralPath $result }
Write-Host "RUN_FOLDER $reportDir"
if ($status -like "FAILED*") {
    Get-Content -LiteralPath $log -ErrorAction SilentlyContinue | Select-String -Pattern "^(ERROR|CRITICAL WARNING)" |
        Select-Object -First 15 | ForEach-Object { Write-Host $_.Line }
    throw "$status`nRun folder: $reportDir"
}
