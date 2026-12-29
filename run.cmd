@echo off
setlocal
cd /d "%~dp0" || exit /b 1
call "%~dp0env.cmd"
call "%~dp0build.cmd"
if errorlevel 1 goto failed
"%~dp0build\ucrt64\QtNetworkLab.exe"
if errorlevel 1 goto failed
exit /b 0
:failed
pause
exit /b 1
