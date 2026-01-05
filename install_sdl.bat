@echo off
echo Installing SDL2 and SDL2_ttf via vcpkg...
echo.

REM Check if vcpkg is installed
where vcpkg >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo vcpkg not found in PATH.
    echo.
    echo Installing vcpkg...
    
    cd C:\
    if not exist "vcpkg" (
        git clone https://github.com/Microsoft/vcpkg.git
        cd vcpkg
        call bootstrap-vcpkg.bat
    ) else (
        cd vcpkg
    )
    
    echo.
    echo Adding vcpkg to PATH for this session...
    set PATH=%PATH%;C:\vcpkg
)

echo.
echo Installing SDL2...
vcpkg install sdl2:x64-windows

echo.
echo Installing SDL2_ttf...
vcpkg install sdl2-ttf:x64-windows

echo.
echo Installation complete!
echo.
echo To integrate with your system, run:
echo vcpkg integrate install
echo.
pause
