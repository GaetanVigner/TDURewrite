# Test Drive Unlimited in the shape of the window, up to 60 FPS.
# Starts the game (or attaches to it if it is already starting) and changes three things in ITS MEMORY ONLY:
#   1. the 3D cameras' aspect ratio, so the engine renders and culls for the real window shape
#   2. the game's "2D" pass gets a rectangle of its own, so HUD and menus keep their original shape in the centre
#      (the original rectangle is shared with full-screen effects, which must stay full width)
#   3. the port's letterbox calculation, so the picture fills the window
# No game file is modified. Every location is checked first: an unknown game version is left alone.
# -Fps: the frame rate limit. The game draws one frame for every two screen ticks, so it gets twice as many ticks;
# its clocks and driving follow real time, so its speed stays the same. -Fps 30 is the console's.
param([int]$Scale = 3, [int]$Msaa = 2, [int]$Fps = 60, [string]$UserData = '', [string]$ExtraArgs = '', [string]$WorkDir = '', [switch]$Quiet)
$ErrorActionPreference = 'Stop'
$title = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$exe = Join-Path $title 'out\build\tdu.exe'
$log = Join-Path $PSScriptRoot 'ultrawide.log'
function Say($t) { $l = "$(Get-Date -Format 'HH:mm:ss') $t"; Add-Content -LiteralPath $log -Value $l -Encoding utf8; Write-Output $l }
function Stop-WithMessage($t) {
    Say "STOPPED: $t"
    if (-not $Quiet) { Add-Type -AssemblyName System.Windows.Forms; [void][Windows.Forms.MessageBox]::Show($t, 'TDU Ultrawide') }
    exit 1
}
Set-Content -LiteralPath $log -Value '' -Encoding utf8
Add-Type -TypeDefinition @'
using System; using System.Runtime.InteropServices;
public static class Mem {
  [DllImport("kernel32.dll", SetLastError=true)] static extern IntPtr OpenProcess(uint a, bool i, int p);
  [DllImport("kernel32.dll", SetLastError=true)] static extern bool ReadProcessMemory(IntPtr h, IntPtr a, byte[] b, IntPtr n, out IntPtr r);
  [DllImport("kernel32.dll", SetLastError=true)] static extern bool WriteProcessMemory(IntPtr h, IntPtr a, byte[] b, IntPtr n, out IntPtr r);
  [DllImport("kernel32.dll", SetLastError=true)] static extern bool VirtualProtectEx(IntPtr h, IntPtr a, IntPtr n, uint p, out uint o);
  [DllImport("kernel32.dll")] static extern bool FlushInstructionCache(IntPtr h, IntPtr a, IntPtr n);
  [DllImport("user32.dll")] static extern bool GetClientRect(IntPtr w, out RECT r);
  [DllImport("user32.dll")] static extern bool SetProcessDPIAware();
  public struct RECT { public int L, T, R, B; }
  static IntPtr h;
  // VM operation, read, write, query
  public static bool Open(int pid) { SetProcessDPIAware(); h = OpenProcess(0x0438, false, pid); return h != IntPtr.Zero; }
  public static byte[] Read(long a, int n) { var b = new byte[n]; IntPtr r; return ReadProcessMemory(h, (IntPtr)a, b, (IntPtr)n, out r) && (long)r == n ? b : null; }
  // Game data is shared memory that may be read-write but never executable; the port's code is the opposite.
  public static bool Write(long a, byte[] b, bool code) {
    uint o, x; IntPtr r;
    if (!VirtualProtectEx(h, (IntPtr)a, (IntPtr)b.Length, code ? 0x40u : 0x04u, out o)) return false;
    bool ok = WriteProcessMemory(h, (IntPtr)a, b, (IntPtr)b.Length, out r);
    VirtualProtectEx(h, (IntPtr)a, (IntPtr)b.Length, o, out x);
    if (code) FlushInstructionCache(h, (IntPtr)a, (IntPtr)b.Length);
    return ok && (long)r == b.Length;
  }
  public static bool WriteF(long a, float v) { return Write(a, BE(v), false); }
  public static byte[] BE(float v) { var b = BitConverter.GetBytes(v); Array.Reverse(b); return b; }
  public static long ReadU(long a) { var b = Read(a, 4); if (b == null) return -1; return ((long)b[0] << 24) | ((long)b[1] << 16) | ((long)b[2] << 8) | b[3]; }
  public static bool WriteU(long a, long v) { return Write(a, new byte[] { (byte)(v >> 24), (byte)(v >> 16), (byte)(v >> 8), (byte)v }, false); }
  // The fixed build's "fill the window" switch, by its name in the program's data; 0 when this is another build.
  public static long FindSwitch(long at, int size) {
    byte[] n = System.Text.Encoding.ASCII.GetBytes("TDU_UW_FILL_V1\0\0"); const int step = 1 << 20;
    for (long o = 0; o < size; o += step) {
      int len = (int)Math.Min(step + 32, size - o); byte[] b = Read(at + o, len); if (b == null) continue;
      for (int i = Array.IndexOf(b, n[0]); i >= 0 && i + 20 <= len; i = Array.IndexOf(b, n[0], i + 1)) {
        int k = 1; while (k < 16 && b[i + k] == n[k]) k++;
        if (k == 16) return at + o + i + 16;
      }
    }
    return 0;
  }
  public static float ReadF(long a) { var b = Read(a, 4); if (b == null) return float.NaN; Array.Reverse(b); return BitConverter.ToSingle(b, 0); }
  public static double Aspect(IntPtr w) { RECT r; return w != IntPtr.Zero && GetClientRect(w, out r) && r.B > 0 ? (double)r.R / r.B : 0; }
}
'@
$game = Get-Process -Name tdu -ErrorAction SilentlyContinue | Select-Object -First 1
if (-not $game) {
    if (-not (Test-Path -LiteralPath $exe)) { Stop-WithMessage "Game not found: $exe" }
    $userArg = if ($UserData) { "--user_data_root=`"$UserData`" " } else { '' }
    if (-not $WorkDir) { $WorkDir = Split-Path -Parent $exe }
    $a = "--game_data_root=`"$title\game`" $userArg--any360_gpu_scale=$Scale --any360_gpu_msaa=$Msaa --any360_gpu_vblank_hz=$(2 * $Fps) --any360_guest_msaa_one_sample=on --vsync=true $ExtraArgs"
    $game = Start-Process -FilePath $exe -ArgumentList $a -WorkingDirectory $WorkDir -PassThru
    Say "Started $exe (resolution ${Scale}x, MSAA ${Msaa}x, up to $Fps FPS, vsync on)"
} else { Say 'Attached to the running game' }
if (-not [Mem]::Open($game.Id)) { Stop-WithMessage 'Could not open the game process.' }

# The port maps the console's memory at the first free of 0x100000000, 0x200000000, 0x400000000 and so on.
$bases = 32..46 | ForEach-Object { [long]1 -shl $_ }
$constantAt = 0x823B017CL                    # the game's shared 16:9 value
$sharedRect = 0x831FC92CL
$ownRect = 0x823D5900L                       # unused padding after the game's .pdata section
$narrow = [float](16 / 9)
$barsOld = [byte[]](0x0F,0xC6,0xD8,0x55,0xF3,0x0F,0x5D,0xD8,0x0F,0xC6,0xDB,0x00)
$barsNew = [byte[]](,0x90 * 12)
function Same($x, $y) { $x -and (-not (Compare-Object $x $y -SyncWindow 0)) }

# Wait for the game's image and window.
$deadline = (Get-Date).AddSeconds(60)
while ($true) {
    $game.Refresh()
    if ($game.HasExited) { Stop-WithMessage 'The game closed before it finished starting.' }
    $guest = $bases | Where-Object { $v = [Mem]::ReadF($_ + $constantAt); $v -ge 1.777 -and $v -lt 6 } | Select-Object -First 1
    if ($guest -and $game.MainWindowHandle -ne 0) { break }
    if ((Get-Date) -gt $deadline) { Stop-WithMessage 'This game version is not the one this helper was made for (16:9 value not found). Nothing was changed.' }
    Start-Sleep -Milliseconds 100
}
$constant = $guest + $constantAt
$cameras = 0x831F8CF0L, 0x831FC950L, 0x831FD6C0L | ForEach-Object { $guest + $_ }
$rect2d = $guest + $ownRect
$rectUsers = 0x831FCA3CL, 0x83201EF8L | ForEach-Object { $guest + $_ }   # the 2D pass and its definition
Say ('Game memory at 0x{0:X}' -f $guest)
$base = $game.MainModule.BaseAddress.ToInt64()
$bars = [Mem]::FindSwitch($base, $game.MainModule.ModuleMemorySize); $isCode = $false
if ($bars) { $barsOld = [byte[]](0,0,0,0); $barsNew = [byte[]](1,0,0,0); Say 'Fixed build' }
else { $bars = $base + 0x2EE091AL; $isCode = $true; Say 'Official build' }
$code = [Mem]::Read($bars, $barsOld.Length); $barsOffAtStart = Same $code $barsNew
if (-not $barsOffAtStart -and -not (Same $code $barsOld)) { Stop-WithMessage 'This game version is not the one this helper was made for (picture code differs). Nothing was changed.' }

# The spare place must be empty, or already hold this helper's rectangle from an earlier attach.
$spare = [Mem]::Read($rect2d, 32)
if (-not $spare -or (($spare | Where-Object { $_ }) -and [Mem]::ReadF($rect2d + 12) -ne 1)) { Stop-WithMessage 'The helper could not find its spare memory. Nothing was changed.' }
if (-not ($spare | Where-Object { $_ })) { [void][Mem]::Write($rect2d + 16, [Mem]::Read($guest + $sharedRect + 16, 16), $false) }
$wide = $narrow; $last = $narrow; $barsOff = $barsOffAtStart; $failures = 0
while (-not $game.HasExited) {
    $game.Refresh(); if ($game.HasExited) { break }
    $now = [Mem]::Aspect($game.MainWindowHandle)
    if ($now -gt 0.5) {
        $want = [float][Math]::Max($now, 16 / 9)          # narrower windows keep the port's own bars
        if ([Math]::Abs($want - $wide) -gt 0.002) { $last = $wide; $wide = $want; Say ('Window aspect {0:n4}' -f $now) }
        # The camera and the HUD first. Objects the game sets up later, or resets, are brought back to the same shape.
        $ok = $true
        if ([Math]::Abs([Mem]::ReadF($constant) - $wide) -gt 1e-5) { $ok = [Mem]::WriteF($constant, $wide) -and $ok }
        foreach ($c in $cameras) {
            $v = [Mem]::ReadF($c + 0x14)
            if ([Math]::Abs($v - $wide) -gt 1e-4 -and ([Math]::Abs($v - $narrow) -lt 1e-4 -or [Math]::Abs($v - $last) -lt 1e-4)) { $ok = [Mem]::WriteF($c + 0x14, $wide) -and $ok }
        }
        $k = [float]($narrow / $wide); $x = [float]((1 - $k) / 2)
        if ([Math]::Abs([Mem]::ReadF($rect2d + 8) - $k) -gt 1e-5) {
            $ok = [Mem]::WriteF($rect2d, $x) -and [Mem]::WriteF($rect2d + 4, 0) -and [Mem]::WriteF($rect2d + 8, $k) -and [Mem]::WriteF($rect2d + 12, 1) -and $ok
        }
        if ([Mem]::ReadF($rect2d + 12) -eq 1) {
            foreach ($u in $rectUsers) { if ([Mem]::ReadU($u) -eq $sharedRect) { $ok = [Mem]::WriteU($u, $ownRect) -and $ok } }
        }
        # The black bars go only once the camera and the HUD are confirmed, so the picture is never just stretched.
        $ready = $ok -and $wide -gt $narrow + 0.002 -and [Math]::Abs([Mem]::ReadF($constant) - $wide) -lt 1e-5 -and [Math]::Abs([Mem]::ReadF($rect2d + 8) - $k) -lt 1e-5 -and [Mem]::ReadU($rectUsers[0]) -eq $ownRect
        if ($ready -ne $barsOff) {
            if ([Mem]::Write($bars, $(if ($ready) { $barsNew } else { $barsOld }), $isCode)) { $barsOff = $ready; Say $(if ($ready) { 'Ultrawide on (camera and HUD confirmed)' } else { 'Standard picture' }) }
        }
        if (-not $ok) { $failures++; if ($failures -eq 1) { Say 'A change could not be written; retrying' } }
    }
    Start-Sleep -Milliseconds 200
}
Say "Game closed (failed writes: $failures)"
