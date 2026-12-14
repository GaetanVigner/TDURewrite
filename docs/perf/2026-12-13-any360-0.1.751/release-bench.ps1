. 'F:\Crackdown\scratch\tdu\parse-shim.ps1'
# TDU release bench on the latest Any360 main (owner request 2026-12-12, relayed by the in-game handler):
# the README table's protocol (2026-11-27: driving route, uncapped, 1280x720, NVIDIA, 5 launches, frames after 185 s)
# plus 5 launches at 1440p (scale 2), alternating 720/1440 in one -Lane AB slot (no -Cores), windows off-screen.
$sp = 'F:\Crackdown\scratch\tdu'
$any = 'F:\Any360\any360-tdu'
git -C $any fetch -q origin
git -C $any checkout -q --detach origin/main
$ver = (git -C $any describe --tags HEAD); $hash = (git -C $any log -1 --format=%h)
Write-Host "RELEASE main = $ver $hash"
# TDU's D3D layout header regenerated on 0.1.735+ (fonctions handler, 2026-12-12): applied here, after batch 2's builds.
$hdr = "$sp\d3d_layout-0.1.735.h"
if (Test-Path $hdr) {
    if ((Get-FileHash $hdr).Hash -ne (Get-FileHash F:\TDU\TDURewrite\src\d3d_layout.h).Hash) { Copy-Item $hdr F:\TDU\TDURewrite\src\d3d_layout.h -Force; Write-Host 'RELEASE: src/d3d_layout.h regenerated on 0.1.735 applied' }
    else { Write-Host 'RELEASE: src/d3d_layout.h already current' }
} else { Write-Host 'RELEASE: no regenerated d3d_layout.h yet'; return }
$dir = "$sp\pairs\release-$ver"; New-Item -ItemType Directory -Force "$dir\logs" | Out-Null
. F:\Crackdown\tools\machine-lock.ps1
$env:ANY360_NASM_DIR = 'F:\Crackdown\tools\nasm\nasm-2.16.03'
$bdRel = 'out\build-rel'; $bd = "F:\TDU\TDURewrite\$bdRel"; $log = 'F:\TDU\TDURewrite\out\build-rel-configure.log'
Remove-Item "$bd\tdu.exe" -Force -ErrorAction SilentlyContinue
Push-Location F:\TDU\TDURewrite
Invoke-TitleBuild -Name 'refresh-tdu TDU release' -Priority Normal -ScriptBlock { powershell -NoProfile -ExecutionPolicy Bypass -File build.ps1 -BuildDir $bdRel -Any360 $any *> $log; Add-Content $log "build.ps1 exit code: $LASTEXITCODE" }
Pop-Location
Write-Host "release configure+build log: $((Get-Item $log).Length) bytes; $(Get-Content $log -Tail 1)"
$vsRoot = 'F:\VisualStudio'
foreach ($line in (cmd.exe /c "`"$(Join-Path $vsRoot 'Common7\Tools\VsDevCmd.bat')`" -arch=x64 -host_arch=x64 -no_logo >nul && set")) { if ($line -match '^([^=]+)=(.*)$') { Set-Item -Path "Env:$($Matches[1])" -Value $Matches[2] } }
$env:PATH = "$(Join-Path $vsRoot 'VC\Tools\Llvm\x64\bin');$env:PATH"
. F:\Crackdown\tools\machine-lock.ps1
try { Invoke-Build -BuildDir $bd -Title TDU -Name 'refresh-tdu TDU release status' | Out-Null; Assert-FreshBuild $bd; Write-Host "RELEASE build fresh: $(Get-Content "$bd\any360-build-status.txt")" }
catch { Write-Host "RELEASE BUILD FAILED: $_"; Get-Content $log -Tail 15; return }
$drive = '15:start,20:start,25:start,30:start,100:a,160:b,166:b,175:rt/90000'
$common = "--any360_gpu=true --any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio --any360_gpu_vblank_hz=1000 --vsync=false --any360_gpu_device=NVIDIA --any360_input_script=$drive"
$v720 = "$bd\tdu.exe|$common"; $v1440 = "$bd\tdu.exe|$common --any360_gpu_scale=2"
$order = @($v720, $v1440, $v1440, $v720, $v720, $v1440, $v1440, $v720, $v720, $v1440)
Assert-FreshBuild $bd
$out = & "$sp\tdulaunch.ps1" -Variants $order -Seconds 262 -Shots @(240) -ShotDir $dir -Tag rel -Affinity 0xFF -PresentMode immediate -BothLanes -WholeMachine -OffScreen 6>&1 | Out-String -Width 4000
$out | Set-Content "$dir\launch.txt"
$runs720 = @(); $runs1440 = @()
foreach ($m in [regex]::Matches($out, '(?s)=== (\S+) (.*?)\((tdu_\d+\.log)\)')) {
    $lg = $m.Groups[3].Value; $is1440 = $m.Groups[2].Value -match 'gpu_scale=2'
    $f = "$(if ($is1440) { '1440p' } else { '720p' })-$lg"
    Copy-Item "$bd\logs\$lg" "$dir\logs\$f" -Force
    if ($is1440) { $runs1440 += "=== any360 ($f)" } else { $runs720 += "=== any360 ($f)" }
    Write-Host "$f errors=$((Select-String "$dir\logs\$f" -Pattern '\[error\]|\[critical\]' | Measure-Object).Count) any360-gfx=$((Select-String "$dir\logs\$f" -Pattern 'runs through any360::sys and any360::gfx' -SimpleMatch | Measure-Object).Count) presented=$((Select-String "$dir\logs\$f" -Pattern 'frames presented' | Select-Object -Last 1).Line -replace '.*?(\d+ frames presented, \d+ not).*', '$1')"
}
$runs720 | Set-Content "$dir\runs-720p.txt" -Encoding ascii
$runs1440 | Set-Content "$dir\runs-1440p.txt" -Encoding ascii
foreach ($k in '720p', '1440p') {
    Write-Host "##### $k"
    Push-Location $any; python -I tools/frame_lows.py "$dir\runs-$k.txt" "$dir\logs" --after 185 2>&1 | Tee-Object "$dir\frame_lows-$k.txt" | Out-Null; Pop-Location
    Get-Content "$dir\frame_lows-$k.txt"
}
Push-Location $dir; foreach ($s in Get-ChildItem 'rel-v*-t240.png') { python "$sp\luma.py" $s.Name }; Pop-Location
Select-String -Path "$dir\launch.txt" -Pattern 'other processes|build running|parked' | ForEach-Object Line
Write-Host '##### reldone'
