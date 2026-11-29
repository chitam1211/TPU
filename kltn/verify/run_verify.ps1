# =============================================================================
# run_verify.ps1 - bien dich + chay toan bo testbench trong Verify/ bang Icarus Verilog
# -----------------------------------------------------------------------------
# Cach dung (chay tu bat ky dau):
#   powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1              # tat ca
#   powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1 -Only madd*  # loc theo ten thu muc
#   powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1 -NoSystem    # bo qua test he thong
#   powershell -ExecutionPolicy Bypass -File Verify\run_verify.ps1 -SystemOnly  # chi test he thong
# Ket qua:
#   matrix\sv\<lenh>\<lenh>.log, matrix\sv\<lenh>\dut_trace.txt   (moi testbench tung lenh)
#   system\tb_system\system_test.log, system_test_workaround.log
#   system\tb_top\top_test.log
#   summary.log                                    (bang tong hop PASS/FAIL)
# Yeu cau: iverilog / vvp (Icarus Verilog 12) trong PATH.
# =============================================================================
param(
    [string]$Only = "*",
    [switch]$NoSystem,
    [switch]$SystemOnly
)

$ErrorActionPreference = "Stop"
$Root   = $PSScriptRoot
# RTL (khong CV-X-IF): ban local KLTN\Source_code\rme_rtl neu co, neu khong thi lay tu repo
# (Verify nam o kltn\verify cua repo TPU: rtl\matrix_if = IP ma tran + core_matrix, rtl\core_if = CPU).
$Local  = Join-Path $Root "..\Source_code\rme_rtl"
if (Test-Path $Local) {
    $Rtl = (Resolve-Path $Local).Path
    $Cpu = Join-Path $Rtl "core_if"          # CPU RV32IF (pipeline co valid/stall)
} elseif (Test-Path (Join-Path $Root "..\rtl\matrix_if")) {
    $Rtl = (Resolve-Path (Join-Path $Root "..\rtl\matrix_if")).Path
    $Cpu = (Resolve-Path (Join-Path $Root "..\rtl\core_if")).Path
} else {
    Write-Host "Khong tim thay RTL (..\Source_code\rme_rtl hoac ..\rtl\matrix_if)" -ForegroundColor Red
    exit 1
}
Write-Host "RTL: $Rtl"
$MxSv   = Join-Path $Root "matrix\sv"         # 58 testbench tung lenh
$Common = Join-Path $MxSv "common"
$SysDir = Join-Path $Root "system"

if (-not (Get-Command iverilog -ErrorAction SilentlyContinue)) {
    Write-Host "Khong tim thay iverilog trong PATH" -ForegroundColor Red
    exit 1
}

# RTL cua IP ma tran (thu tu: package truoc)
$MatrixRtl = @("matrix_cfg_pkg.sv", "fp32_fma_pkg.sv", "matrix_dispatch.sv", "matrix_ew.sv", "matrix_ew_fp.sv",
               "matrix_mac_int.sv", "matrix_mac_fp.sv", "matrix_misc.sv", "matrix_regfile.sv",
               "matrix_tile_ls.sv", "matrix_core_v2.sv") | ForEach-Object { Join-Path $Rtl $_ }

# CPU RV32IF: core_if/*.v tru Core.v / Microprocessor.v (top CPU doc lap; o day core_matrix.v thay Core.v).
$CpuRtl = Get-ChildItem $Cpu -Filter *.v | Where-Object { $_.Name -notin @("Core.v", "Microprocessor.v") } |
          ForEach-Object { $_.FullName }
$SystemRtl = $CpuRtl + (@("core_matrix.v", "rv32if_matrix_microprocessor.v") |
                        ForEach-Object { Join-Path $Rtl $_ }) + $MatrixRtl

function Invoke-Tool([string]$exe, [string[]]$toolArgs, [string]$logFile) {
    $quoted = ($toolArgs | ForEach-Object { '"' + $_ + '"' }) -join " "
    cmd /c "$exe $quoted > `"$logFile`" 2>&1"
    return $LASTEXITCODE
}

function Get-Summary([string]$logPath) {
    $r = [ordered]@{ Pass = "-"; Fail = "-"; Result = "NO LOG" }
    if (Test-Path $logPath) {
        foreach ($line in Get-Content $logPath) {
            if ($line -match "So lenh PASS\s+:\s*(\d+)")  { $r.Pass = $Matches[1] }
            if ($line -match "So lenh FAIL\s+:\s*(\d+)")  { $r.Fail = $Matches[1] }
            if ($line -match "KET QUA\s+:\s*(\w+)")       { $r.Result = $Matches[1] }
        }
    }
    return $r
}

function Run-Tb([string]$dir, [string[]]$sources, [string]$tb, [string[]]$defines, [string]$logName, [string]$tag) {
    $build = Join-Path $dir "build"
    New-Item -ItemType Directory -Force $build | Out-Null
    $vvp = Join-Path $build ("tb" + $tag + ".vvp")
    $ivArgs = @("-g2012") + $defines + @("-I", $Common, "-I", $dir, "-o", $vvp,
              (Join-Path $Common "tb_matrix_pkg.sv")) + $sources + @($tb)
    $rc = Invoke-Tool "iverilog" $ivArgs (Join-Path $build ("compile" + $tag + ".log"))
    if ($rc -ne 0) {
        return [ordered]@{ Pass = "-"; Fail = "-"; Result = "COMPILE ERROR" }
    }
    Push-Location $dir
    try {
        Invoke-Tool "vvp" @("-n", $vvp) (Join-Path $build ("sim" + $tag + ".log")) | Out-Null
    } finally {
        Pop-Location
    }
    return Get-Summary (Join-Path $dir $logName)
}

$rows = @()

if (-not $SystemOnly) {
    $dirs = Get-ChildItem $MxSv -Directory |
            Where-Object { $_.Name -notin @("common", "tools", "rvme") -and $_.Name -like $Only } |
            Sort-Object Name
    foreach ($d in $dirs) {
        $tb = Get-ChildItem $d.FullName -Filter "tb_*.sv" | Select-Object -First 1
        if (-not $tb) { continue }
        $res = Run-Tb $d.FullName $MatrixRtl $tb.FullName @() ($d.Name + ".log") ""
        $rows += [pscustomobject]@{ Test = $d.Name; Pass = $res.Pass; Fail = $res.Fail; Result = $res.Result }
        $color = if ($res.Result -eq "PASS") { "Green" } else { "Red" }
        Write-Host ("{0,-16} PASS={1,-3} FAIL={2,-3} {3}" -f $d.Name, $res.Pass, $res.Fail, $res.Result) -ForegroundColor $color
    }
}

if (-not $NoSystem -and ("system_test" -like $Only -or $SystemOnly -or $Only -eq "*")) {
    $sd = Join-Path $SysDir "tb_system"
    $tb = Join-Path $sd "tb_system.sv"
    foreach ($mode in @(@{ Tag = ""; Def = @(); Log = "system_test.log"; Name = "system_test" },
                        @{ Tag = "_wa"; Def = @("-DFETCH_WORKAROUND"); Log = "system_test_workaround.log";
                           Name = "system_test (FETCH_WORKAROUND)" })) {
        $res = Run-Tb $sd $SystemRtl $tb $mode.Def $mode.Log $mode.Tag
        $rows += [pscustomobject]@{ Test = $mode.Name; Pass = $res.Pass; Fail = $res.Fail; Result = $res.Result }
        $color = if ($res.Result -eq "PASS") { "Green" } else { "Red" }
        Write-Host ("{0,-30} PASS={1,-3} FAIL={2,-3} {3}" -f $mode.Name, $res.Pass, $res.Fail, $res.Result) -ForegroundColor $color
    }
}

# Testbench cho file top rv32if_matrix_microprocessor (10 kich ban; dem = so diem kiem tra)
if (-not $NoSystem -and ("top_test" -like $Only -or $SystemOnly -or $Only -eq "*")) {
    $td = Join-Path $SysDir "tb_top"
    $res = Run-Tb $td $SystemRtl (Join-Path $td "tb_top.sv") @() "top_test.log" ""
    $rows += [pscustomobject]@{ Test = "top_test (diem kiem tra)"; Pass = $res.Pass; Fail = $res.Fail; Result = $res.Result }
    $color = if ($res.Result -eq "PASS") { "Green" } else { "Red" }
    Write-Host ("{0,-30} PASS={1,-3} FAIL={2,-3} {3}" -f "top_test", $res.Pass, $res.Fail, $res.Result) -ForegroundColor $color
}

# ---- summary.log ----
$sumPass = ($rows | Where-Object { $_.Pass -match '^\d+$' } | Measure-Object -Property Pass -Sum).Sum
$sumFail = ($rows | Where-Object { $_.Fail -match '^\d+$' } | Measure-Object -Property Fail -Sum).Sum
$nOk     = ($rows | Where-Object { $_.Result -eq "PASS" }).Count
$out = @()
$out += "=========================================================================="
$out += " TONG HOP KIEM TRA  -  " + (Get-Date -Format "yyyy-MM-dd HH:mm:ss")
$out += "=========================================================================="
$out += ("{0,-32} {1,6} {2,6}  {3}" -f "Testbench", "PASS", "FAIL", "KET QUA")
$out += "--------------------------------------------------------------------------"
foreach ($r in $rows) { $out += ("{0,-32} {1,6} {2,6}  {3}" -f $r.Test, $r.Pass, $r.Fail, $r.Result) }
$out += "--------------------------------------------------------------------------"
$out += ("Tong so lenh PASS / FAIL (cong don)  : {0} / {1}" -f $sumPass, $sumFail)
$out += ("So testbench PASS / tong             : {0} / {1}" -f $nOk, $rows.Count)
$out += "=========================================================================="
$summary = Join-Path $Root "summary.log"
$out | Set-Content -Encoding utf8 $summary
Write-Host ""
$out | ForEach-Object { Write-Host $_ }
