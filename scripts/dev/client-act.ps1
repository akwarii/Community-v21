<#
.SYNOPSIS
    Drives the running Neuz window: clicks, typing, key presses, waits and a screenshot of the client area.

.DESCRIPTION
    -Steps is a ';' separated list:
        c:X,Y   left click at client coordinates X,Y
        t:text  type text (WM_CHAR; the field is cleared with 40 backspaces first)
        k:HEX   key press by virtual-key code (hex)
        w:MS    wait
    -Out saves a PNG of the client area (read it to see the screen). Coordinates come from such a screenshot.
    The character PIN pad (only with FLYFF_2ND_PASSWORD=1) only accepts clicks and re-shuffles after every failed
    try: take a screenshot, find the button with the wanted digit, click it, repeat.
#>
param([Parameter(Mandatory)][string]$Steps, [string]$Out = '', [int]$After = 4)

Add-Type -AssemblyName System.Drawing
Add-Type @'
using System; using System.Runtime.InteropServices;
public class NeuzWin {
  [StructLayout(LayoutKind.Sequential)] public struct POINT { public int X, Y; }
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
  [DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr h, ref POINT p);
  [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
  [DllImport("user32.dll")] public static extern void mouse_event(uint f, uint x, uint y, uint d, UIntPtr e);
  [DllImport("user32.dll")] public static extern void keybd_event(byte vk, byte scan, uint flags, UIntPtr e);
  [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
}
'@

$p = Get-Process Neuz -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
if (-not $p) { 'no Neuz window'; exit 1 }
$h = $p.MainWindowHandle
[NeuzWin]::SetForegroundWindow($h) | Out-Null; Start-Sleep -Milliseconds 300
$pt = New-Object NeuzWin+POINT; [NeuzWin]::ClientToScreen($h, [ref]$pt) | Out-Null

foreach ($st in $Steps -split ';') {
    $kind = $st.Substring(0, 1); $arg = $st.Substring(2)
    switch ($kind) {
        'c' {
            $xy = $arg -split ','; $x = [int]$xy[0]; $y = [int]$xy[1]
            [NeuzWin]::SetCursorPos($pt.X + $x - 5, $pt.Y + $y) | Out-Null; Start-Sleep -Milliseconds 120
            [NeuzWin]::SetCursorPos($pt.X + $x, $pt.Y + $y) | Out-Null; Start-Sleep -Milliseconds 200
            [NeuzWin]::mouse_event(2, 0, 0, 0, [UIntPtr]::Zero); Start-Sleep -Milliseconds 120
            [NeuzWin]::mouse_event(4, 0, 0, 0, [UIntPtr]::Zero); Start-Sleep -Milliseconds 400
        }
        't' {
            1..40 | ForEach-Object { [NeuzWin]::PostMessage($h, 0x102, [IntPtr]8, [IntPtr]1) | Out-Null; Start-Sleep -Milliseconds 10 }
            foreach ($ch in $arg.ToCharArray()) { [NeuzWin]::PostMessage($h, 0x102, [IntPtr][int]$ch, [IntPtr]1) | Out-Null; Start-Sleep -Milliseconds 80 }
        }
        'k' {
            $vk = [Convert]::ToByte($arg, 16)
            [NeuzWin]::keybd_event($vk, 0, 0, [UIntPtr]::Zero); Start-Sleep -Milliseconds 80
            [NeuzWin]::keybd_event($vk, 0, 2, [UIntPtr]::Zero); Start-Sleep -Milliseconds 300
        }
        'w' { Start-Sleep -Milliseconds ([int]$arg) }
    }
}
Start-Sleep -Seconds $After

if ($Out) {
    $c = New-Object NeuzWin+RECT; [NeuzWin]::GetClientRect($h, [ref]$c) | Out-Null
    $bmp = New-Object System.Drawing.Bitmap $c.R, $c.B
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.CopyFromScreen($pt.X, $pt.Y, 0, 0, $bmp.Size); $g.Dispose()
    $bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png); $bmp.Dispose()
}
'done'
