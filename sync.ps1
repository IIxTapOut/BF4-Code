Set-Location $PSScriptRoot
git pull -q --rebase
$vsw = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath
if (-not $vsw) { Write-Host "Visual Studio fehlt" -ForegroundColor Red; pause; exit 1 }
cmd /c "`"$vsw\VC\Auxiliary\Build\vcvars64.bat`" >nul && cd /d "$PSScriptRoot\src" && cl /nologo /std:c++20 /O2 /MT /EHsc bf4.cpp /link user32.lib gdi32.lib psapi.lib winhttp.lib
if (Test-Path "src\bf4.exe") { Write-Host "`nBuild OK: src\bf4.exe" -ForegroundColor Green }
else { Write-Host "`nBuild FEHLER" -ForegroundColor Red }
pause
