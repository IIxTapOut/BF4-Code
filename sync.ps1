Set-Location $PSScriptRoot

if (-not (Test-Path ".\bundle.txt")) {
    Write-Host "bundle.txt fehlt" -ForegroundColor Red
    pause; exit 1
}

git pull -q --rebase

$src = Get-Content ".\bundle.txt" -Raw
$p = [regex]::Split($src, "(?m)^===== FILE: (.+?) =====\r?\n")
for ($i = 1; $i -lt $p.Count; $i += 2) {
    $name = $p[$i].Trim(); $body = $p[$i + 1]

    if ($name -match '\.(cpp|h|hpp)$') {
        $cut = $body.IndexOf("`n````")
        if ($cut -ge 0) { $body = $body.Substring(0, $cut + 1) }
        $body = ($body -split "`r?`n" | Where-Object { $_ -notmatch '^```+$' }) -join "`n"
    }

    $full = Join-Path "src" $name
    New-Item -ItemType Directory -Force (Split-Path $full) | Out-Null
    [IO.File]::WriteAllText($full, $body, [Text.UTF8Encoding]::new($false))
    Write-Host "-> $name"
}

$vsw = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath
if (-not $vsw) { Write-Host "Visual Studio fehlt" -ForegroundColor Red; pause; exit 1 }

cmd /c "`"$vsw\VC\Auxiliary\Build\vcvars64.bat`" >nul && cd /d "$PSScriptRoot\src" && cl /nologo /std:c++20 /O2 /MT /EHsc bf4.cpp /link user32.lib gdi32.lib psapi.lib winhttp.lib

if (Test-Path "src\bf4.exe") { Write-Host "`nBuild OK: src\bf4.exe" -ForegroundColor Green }
else { Write-Host "`nBuild FEHLER" -ForegroundColor Red }
pause
