$ErrorActionPreference = 'Stop'
$base = 'https://raw.githubusercontent.com/IIxTapOut/BF4-Code/main'
$dir  = $PSScriptRoot
$tmp  = Join-Path $env:TEMP ('bf_holen_' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force $tmp | Out-Null
try {
    Write-Host 'hole Stand...'
    Invoke-WebRequest "$base/bin/latest.txt" -OutFile "$tmp\latest.txt" -UseBasicParsing
    $zeilen = Get-Content "$tmp\latest.txt"
    $neu  = $zeilen[0].Trim()
    $soll = $zeilen[1].Trim().ToLower()
    $lokal = (Select-String -Path (Join-Path $dir 'bf4.cpp') -Pattern 'kVer\[\]="([0-9.]+)"').Matches.Groups[1].Value
    if ($neu -eq $lokal) { Write-Host "schon aktuell: $lokal"; exit 0 }
    Invoke-WebRequest "$base/src/bf4.cpp" -OutFile "$tmp\bf4.cpp" -UseBasicParsing
    $ist = (Get-FileHash "$tmp\bf4.cpp" -Algorithm SHA256).Hash.ToLower()
    if ($ist -ne $soll) { Write-Host 'Pruefsumme falsch, nichts ersetzt'; exit 1 }
    Copy-Item (Join-Path $dir 'bf4.cpp') (Join-Path $dir 'bf4.cpp.old') -Force
    Copy-Item "$tmp\bf4.cpp" (Join-Path $dir 'bf4.cpp') -Force
    Write-Host "geholt: $lokal -> $neu"
} finally {
    Remove-Item $tmp -Recurse -Force -ErrorAction SilentlyContinue
}
