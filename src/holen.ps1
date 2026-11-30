$ErrorActionPreference = 'Stop'
$base = 'https://raw.githubusercontent.com/IIxTapOut/BF4-Code/main'
$dir  = $PSScriptRoot
$tmp  = Join-Path $env:TEMP ('bf_holen_' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force $tmp | Out-Null
function Ver($pfad) {
    if (-not (Test-Path $pfad)) { return '' }
    $m = Select-String -Path $pfad -Pattern 'kVer\[\]="([0-9.]+)"'
    if ($m) { return $m.Matches.Groups[1].Value } else { return '' }
}
try {
    Write-Host 'hole Stand...'
    $neu = ''; $soll = ''
    try {
        Invoke-WebRequest "$base/bin/latest.txt" -OutFile "$tmp\latest.txt" -UseBasicParsing
        $z = Get-Content "$tmp\latest.txt"
        if ($z.Count -ge 1) { $neu = $z[0].Trim() }
        if ($z.Count -ge 2) { $soll = $z[1].Trim().ToLower() }
    } catch { Write-Host 'keine Marke, hole ohne Pruefsumme' }

    $lokal = Ver (Join-Path $dir 'bf4.cpp')
    if ($neu -and $lokal -and $neu -eq $lokal) { Write-Host "schon aktuell: $lokal"; exit 0 }

    Invoke-WebRequest "$base/src/bf4.cpp" -OutFile "$tmp\bf4.cpp" -UseBasicParsing
    $neuQuelle = Ver "$tmp\bf4.cpp"
    if ($lokal -and $neuQuelle -and $neuQuelle -eq $lokal) { Write-Host "schon aktuell: $lokal"; exit 0 }

    if ($soll) {
        $ist = (Get-FileHash "$tmp\bf4.cpp" -Algorithm SHA256).Hash.ToLower()
        if ($ist -ne $soll) { Write-Host 'Pruefsumme falsch, nichts ersetzt'; exit 1 }
    } else {
        Write-Host 'Warnung: ohne Pruefsumme geholt'
    }

    if (Test-Path (Join-Path $dir 'bf4.cpp')) {
        Copy-Item (Join-Path $dir 'bf4.cpp') (Join-Path $dir 'bf4.cpp.old') -Force
    }
    Copy-Item "$tmp\bf4.cpp" (Join-Path $dir 'bf4.cpp') -Force
    Write-Host "geholt: $lokal -> $neuQuelle"
} finally {
    Remove-Item $tmp -Recurse -Force -ErrorAction SilentlyContinue
}
