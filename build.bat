@echo off
REM Build script for Windows

echo Building Radar Flight Simulator...

gcc -Wall -Wextra -std=c11 -O2 -o radar_sim.exe main.c json_parser.c radar_simulation.c radar_display.c -lm

if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo Run with: radar_sim.exe
) else (
    echo Build failed!
    exit /b 1
)
