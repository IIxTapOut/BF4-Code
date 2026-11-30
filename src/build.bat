@echo off
setlocal
cd /d "%~dp0"
set "LOG=%TEMP%\bfcl.txt"
set "EXE=%~dp0bf4.exe"

set "VSWEXE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWEXE%" (echo Visual Studio nicht gefunden & pause & exit /b 1)
set "VSW="
"%VSWEXE%" -latest -property installationPath > "%TEMP%\bfvs.txt" 2>nul
set /p VSW=<"%TEMP%\bfvs.txt"
if not defined VSW (echo Visual Studio nicht gefunden & pause & exit /b 1)

taskkill /f /im bf4.exe >nul 2>&1
del /q "%EXE%" >nul 2>&1
if exist "%EXE%" (echo bf4.exe ist gesperrt & pause & exit /b 1)

call "%VSW%\VC\Auxiliary\Build\vcvars64.bat" >nul
echo -- cl /W4 -- > "%LOG%"
cl /nologo /std:c++20 /O2 /MT /EHsc /DNDEBUG /W4 bf4.cpp /link user32.lib gdi32.lib psapi.lib winhttp.lib bcrypt.lib advapi32.lib >> "%LOG%" 2>&1
type "%LOG%"
if errorlevel 1 (echo Build fehlgeschlagen & pause & exit /b 1)
if not exist "%EXE%" (echo bf4.exe fehlt & pause & exit /b 1)
del /q *.obj 2>nul

if exist "%~dp0test.ps1" powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0test.ps1"

powershell -NoProfile -Command "$v=(Select-String -Path '%~dp0bf4.cpp' -Pattern 'kVer\[\]=\"([0-9.]+)\"').Matches.Groups[1].Value; $h=(Get-FileHash '%~dp0bf4.exe' -Algorithm SHA256).Hash.ToLower(); New-Item -ItemType Directory -Force '%~dp0..\bin' | Out-Null; Copy-Item '%~dp0bf4.exe' '%~dp0..\bin\bf4.exe' -Force; Set-Content -Path '%~dp0..\bin\latest.txt' -Value $v,$h -Encoding ascii; Write-Host ('Release ' + $v)"
echo Fertig: bf4.exe, Release in bin\
pause
