@echo off
cd /d "%~dp0"
echo Compiling...
g++ -std=c++17 -O2 -static src\main.cpp -o disaster_relief.exe
if errorlevel 1 (
  echo Compilation failed. Check that g++ is installed and in PATH.
  pause
  exit /b 1
)
disaster_relief.exe
pause
