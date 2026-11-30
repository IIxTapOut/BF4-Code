@echo off
setlocal
set VSW=
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do set VSW=%%i
if "%VSW%"=="" (echo Visual Studio nicht gefunden & pause & exit /b 1)
call "%VSW%\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++20 /O2 /MT /EHsc /DNDEBUG bf4.cpp /link user32.lib gdi32.lib psapi.lib winhttp.lib
if errorlevel 1 (echo Build fehlgeschlagen & pause & exit /b 1)
del /q *.obj 2>nul
echo Fertig: bf4.exe
pause
