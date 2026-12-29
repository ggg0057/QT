@echo off
setlocal
cd /d "%~dp0" || exit /b 1
call "%~dp0env.cmd"
cmake --preset ucrt64 || exit /b 1
cmake --build --preset ucrt64 || exit /b 1
ctest --preset ucrt64 || exit /b 1
