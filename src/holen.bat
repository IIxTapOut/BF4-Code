@echo off
cd /d "%~dp0"
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0holen.ps1"
if errorlevel 1 (echo nichts geaendert & pause & exit /b 1)
call "%~dp0build.bat"
