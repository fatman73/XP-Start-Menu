$code = @'
using System;
using System.Runtime.InteropServices;
public class Win32Restore {
    [DllImport("user32.dll")]
    public static extern IntPtr FindWindow(string lpClassName, string lpWindowName);
    [DllImport("user32.dll")]
    public static extern bool ShowWindow(IntPtr hWnd, int nCmdShow);
}
'@
Add-Type -TypeDefinition $code -ErrorAction SilentlyContinue
Get-Process XPStartMenu -ErrorAction SilentlyContinue | Stop-Process -Force
$tray = [Win32Restore]::FindWindow("Shell_TrayWnd", $null)
if ($tray -ne [IntPtr]::Zero) { [Win32Restore]::ShowWindow($tray, 5) }
$secTray = [Win32Restore]::FindWindow("Shell_SecondaryTrayWnd", $null)
if ($secTray -ne [IntPtr]::Zero) { [Win32Restore]::ShowWindow($secTray, 5) }
