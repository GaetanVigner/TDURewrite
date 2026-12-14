# Launches TDU once (or several times) on cores 0-7 under the machine lock; screenshots at given seconds (Any360 GPU only).
# Prints "=== <args> (<log>)" per launch for tools/frame_lows.py.
param(
    [string[]]$Variants,            # each an argument string, optionally '<exe>|<args>'; launched in turn, -Repeat times
    [int]$Seconds = 60,
    [int]$Repeat = 1,
    [int[]]$Shots = @(),            # seconds after start at which to trigger a screenshot
    [string]$ShotDir = '',
    [string]$Tag = 'run',
    [string]$Exe = 'F:\TDU\TDURewrite\out\build\tdu.exe',
    [string]$Lock = 'F:\Crackdown\any360-machine.lock',
    [int64]$Affinity = 0xFF,
    [switch]$BothLanes,             # A/B pairs whose lows are compared hold lane A (cores 0xFF) and lane B
    [switch]$WholeMachine,
    [int]$ProfileAt = 0,             # >0: run cpu_profile.ps1 -Pid <tdu> -Seconds $ProfileSeconds -Top 60 from this second
    [int]$ProfileSeconds = 60,
    [string]$ProfileDir = '',          # with -BothLanes: no -Cores, so unlocked jobs (builds) are suspended during the launches
    [string]$PresentMode = 'immediate',  # 'unset' leaves Any360's own choice
    [string]$User = 'F:\Crackdown\scratch\tdu\tdu-user',
    [switch]$OffScreen               # park the game's windows at (-32000,-32000) without activating them (hidden launches)
)
$ErrorActionPreference = 'Stop'
# Any360 presents FIFO unless told otherwise; FIFO can quantize to the display rate (and paces at ~4 Hz on the
# Radeon since 12-09), so every measured launch presents immediate (REWRITE_REFRESH_RULES.md, "Present mode").
if ($PresentMode -eq 'unset') { Remove-Item Env:ANY360_PRESENT_MODE -ErrorAction SilentlyContinue }
else { $env:ANY360_PRESENT_MODE = $PresentMode }
if ($OffScreen -and -not ('TduPark' -as [type])) {
    Add-Type -TypeDefinition @'
using System; using System.Runtime.InteropServices;
public static class TduPark {
    delegate bool EnumProc(IntPtr h, IntPtr l);
    [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc f, IntPtr l);
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
    [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
    [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
    [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int cx, int cy, uint flags);
    [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
    // Moves every visible top-level window of the process to (-32000,-32000): no size change, no z-order change,
    // no activation. Returns how many it moved.
    public static int Run(int pid) {
        int moved = 0;
        EnumWindows((h, l) => {
            uint p; GetWindowThreadProcessId(h, out p);
            RECT r;
            if (p == (uint)pid && IsWindowVisible(h) && GetWindowRect(h, out r) && r.L > -30000) {
                if (SetWindowPos(h, IntPtr.Zero, -32000, -32000, 0, 0, 0x0001 | 0x0004 | 0x0010)) moved++;
            }
            return true;
        }, IntPtr.Zero);
        return moved;
    }
}
'@
}
$exe = $Exe
$logs = Join-Path (Split-Path $Exe) 'logs'
New-Item -ItemType Directory -Force $logs | Out-Null
$lock = $Lock
$user = $User

function Enter-LocalLock([string]$path, [string]$what) {
    while ($true) {
        try {
            $fs = [IO.File]::Open($path, 'CreateNew', 'Write', 'None')
            $b = [Text.Encoding]::UTF8.GetBytes("$PID $what $(Get-Date -Format s)")
            $fs.Write($b, 0, $b.Length); $fs.Close(); return
        } catch {
            $text = "$(Get-Content $path -Raw -ErrorAction SilentlyContinue)".Trim()
            $age = try { ((Get-Date) - (Get-Item $path -ErrorAction Stop).LastWriteTime).TotalMinutes } catch { 0 }
            $stale = $false
            if ($text -match '^(\d+)\s') { $stale = -not (Get-Process -Id ([int]$Matches[1]) -ErrorAction SilentlyContinue) }
            elseif ($age -gt 2) { $stale = $true }
            if ($stale) { Write-Host "stale lock removed: '$text'"; Remove-Item $path -Force -ErrorAction SilentlyContinue; continue }
            Write-Host "lock held: $text"; Start-Sleep 60
        }
    }
}
# Lane A goes through the shared FIFO helper (REWRITE_REFRESH_RULES.md); lane B keeps its own lock file.
$lane = if ($lock -eq 'F:\Crackdown\any360-machine-radeon.lock') { 'B' } else { 'A' }
. F:\Crackdown\tools\machine-lock.ps1
$take = if ($BothLanes) { 'AB' } else { $lane }
$cores = if ($lane -eq 'A') { $Affinity } else { 0xFF }
$held = $false
try {
    if ($WholeMachine) { Enter-MachineLock -Lane AB -Name 'TDU refresh-tdu session launches' }
    elseif ($take -eq 'B') { Enter-MachineLock -Lane B -Name 'TDU refresh-tdu session launches' }
    else { Enter-MachineLock -Lane $take -Cores $cores -Name 'TDU refresh-tdu session launches' }
    $held = $true
    for ($r = 0; $r -lt $Repeat; $r++) {
        for ($vi = 0; $vi -lt $Variants.Count; $vi++) {
            $v = $Variants[$vi]
            $exe = $Exe
            if ($v -match '^([^|]+)\|(.*)$') { $exe = $Matches[1]; $v = $Matches[2] }
            $logs = Join-Path (Split-Path $exe) 'logs'
            New-Item -ItemType Directory -Force $logs | Out-Null
            # Under the lock: wait until no other title/test process runs, then record any that appear during the launch.
            $others = 'any360_bench|crackdown|simpsons|codbo|mirrorsedge|splitsecond|svr2009|wwe|gfx_.*tests|xenia|rexglue|^tdu$'
            while ($true) {
                $busy = @(Get-Process | Where-Object { $_.Name -match $others } | ForEach-Object { "$($_.Name)#$($_.Id)" })
                if ($busy.Count -eq 0) { break }
                Write-Host "under lock, waiting: $($busy -join ', ')"; Start-Sleep 30
            }
            $smi = 'C:\Windows\System32\nvidia-smi.exe'
            if (Test-Path $smi) { Write-Host "nvidia-smi before: $((& $smi --query-gpu=utilization.gpu,memory.used --format=csv,noheader) -join ' ')" }
            $seen = @{}; $buildSeen = $false
            $before = @(Get-ChildItem $logs -Filter 'tdu_*.log' | ForEach-Object Name)
            $shot = if ($ShotDir) { Join-Path $ShotDir "$Tag-v$vi-r$r.png" } else { '' }
            $argline = "--user_data_root=`"$user`" $v"
            if ($shot) { $argline += " --any360_gpu_screenshot=`"$shot`"" }
            $p = Start-Process $exe -ArgumentList $argline -WorkingDirectory (Split-Path $exe) -PassThru
            Start-Sleep -Milliseconds 300
            try { $p.ProcessorAffinity = [IntPtr]$Affinity } catch {}
            $t0 = Get-Date
            $taken = @()
            $prof = $null
            $parked = 0
            while (((Get-Date) - $t0).TotalSeconds -lt $Seconds -and -not $p.HasExited) {
                $el = ((Get-Date) - $t0).TotalSeconds
                if ($OffScreen) { $parked += [TduPark]::Run($p.Id) }
                foreach ($s in $Shots) {
                    if ($el -ge $s -and $taken -notcontains $s) {
                        $taken += $s
                        if ($shot) {
                            if (Test-Path $shot) { Move-Item $shot ($shot -replace '\.png$', "-prev-$(Get-Random).png") -Force }
                            New-Item -ItemType File "$shot.go" -Force | Out-Null
                            for ($w = 0; $w -lt 40 -and -not (Test-Path $shot); $w++) { Start-Sleep -Milliseconds 250 }
                            Start-Sleep -Milliseconds 500
                            if (Test-Path $shot) { Move-Item $shot ($shot -replace '\.png$', "-t$s.png") -Force }
                        }
                    }
                }
                if ($ProfileAt -gt 0 -and -not $prof -and $el -ge $ProfileAt) {
                    $pout = Join-Path $ProfileDir "$Tag-v$vi-r$r-profile.txt"
                    $prof = Start-Process powershell -ArgumentList "-NoProfile -ExecutionPolicy Bypass -File `"$PSScriptRoot\cpu_profile.ps1`" -Pid $($p.Id) -Seconds $ProfileSeconds -Top 60 -Out `"$pout`"" -WindowStyle Hidden -PassThru
                    Write-Host "profile started at $([int]$el) s: $pout"
                }
                Get-Process | Where-Object { $_.Name -match $others -and $_.Id -ne $p.Id } | ForEach-Object { $seen["$($_.Name)#$($_.Id)"] = 1 }
                if (Get-Process -Name cl, ninja, link, clang-cl, lld-link -ErrorAction SilentlyContinue) { $buildSeen = $true }
                Start-Sleep -Milliseconds 250
            }
            Write-Host "other processes during the launch: $(if ($seen.Count) { $seen.Keys -join ', ' } else { 'none' })"
            Write-Host "build running during the launch: $(if ($buildSeen) { 'yes' } else { 'no' })"
            if ($OffScreen) { Write-Host "window parked off-screen: $parked move(s)" }
            if ($prof) { $prof.WaitForExit(120000) | Out-Null }
            $exited = $p.HasExited
            if (-not $exited) { Stop-Process -Id $p.Id -Force }
            Start-Sleep 2
            $log = Get-ChildItem $logs -Filter 'tdu_*.log' | Where-Object { $before -notcontains $_.Name } |
                Sort-Object LastWriteTime | Select-Object -Last 1
            Write-Host "=== $(Split-Path (Split-Path $exe) -Leaf) $v ($($log.Name))$(if ($exited) { ' EXITED early' })"
        }
    }
} finally {
    if ($held) { Exit-MachineLock -Lane $take }
}
