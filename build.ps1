$ErrorActionPreference = "Stop"

Write-Host "=========================================" -ForegroundColor Cyan
Write-Host " Budowanie Menu Start Windows XP (MSVC)  " -ForegroundColor Cyan
Write-Host "=========================================" -ForegroundColor Cyan

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $scriptDir

# Locate vcvars64.bat
$vcvars = "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
if (-not (Test-Path $vcvars)) {
    $vcvars = "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
}

if (-not (Test-Path $vcvars)) {
    Write-Error "Nie znaleziono pliku vcvars64.bat. Upewnij się, że Visual Studio C++ jest zainstalowane."
    exit 1
}

Write-Host "[1/3] Kompilacja zasobów rc..." -ForegroundColor Yellow
$rcCmd = "call `"$vcvars`" && cd /d `"$scriptDir\src`" && rc /fo `"$scriptDir\resources.res`" resources.rc"
& cmd.exe /c $rcCmd
if ($LASTEXITCODE -ne 0) {
    Write-Error "Błąd podczas kompilacji zasobów rc!"
    exit 1
}

Write-Host "[2/3] Kompilacja kodu źródłowego C++20..." -ForegroundColor Yellow
$sources = @(
    "src\main.cpp",
    "src\theme_manager.cpp",
    "src\lang_manager.cpp",
    "src\taskbar_renderer.cpp",
    "src\taskbar_window.cpp",
    "src\taskbar_manager.cpp",
    "src\app_scanner.cpp",
    "src\shutdown_dialog.cpp",
    "src\all_programs_menu.cpp",
    "src\start_button.cpp",
    "src\start_menu.cpp"
) -join " "

$compileCmd = "call `"$vcvars`" && cd /d `"$scriptDir`" && cl.exe /utf-8 /std:c++20 /O2 /MD /EHsc /W3 /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS $sources resources.res /Fe:XPStartMenu.exe /link /SUBSYSTEM:WINDOWS /MACHINE:X64 gdiplus.lib shlwapi.lib shell32.lib ole32.lib propsys.lib user32.lib gdi32.lib advapi32.lib comctl32.lib powrprof.lib dwmapi.lib"

& cmd.exe /c $compileCmd
if ($LASTEXITCODE -ne 0) {
    Write-Error "Błąd kompilacji C++!"
    exit 1
}

Write-Host "[3/3] Czyszczenie plików tymczasowych..." -ForegroundColor Yellow
Remove-Item -Path "$scriptDir\*.obj", "$scriptDir\resources.res" -ErrorAction SilentlyContinue

Write-Host "=========================================" -ForegroundColor Green
Write-Host " SUKCES! Utworzono: $scriptDir\XPStartMenu.exe" -ForegroundColor Green
Write-Host "=========================================" -ForegroundColor Green
