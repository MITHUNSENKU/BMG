@echo off
REM =============================================================================
REM BARE METAL MARIO - Run in QEMU emulator
REM =============================================================================

set QEMU=qemu-system-i386
where qemu-system-i386 >nul 2>&1
if errorlevel 1 (
    if exist "%LOCALAPPDATA%\bin\qemu\qemu-system-i386.exe" (
        set QEMU="%LOCALAPPDATA%\bin\qemu\qemu-system-i386.exe"
    ) else if exist "C:\Program Files\qemu\qemu-system-i386.exe" (
        set QEMU="C:\Program Files\qemu\qemu-system-i386.exe"
    ) else (
        echo ERROR: QEMU not found!
        echo Install from: https://www.qemu.org/download/#windows
        exit /b 1
    )
)

if not exist build\baremetal_mario.img (
    echo ERROR: Game image not found! Run build.bat first.
    exit /b 1
)

echo Starting Bare Metal Mario in QEMU...
echo.
echo Controls:
echo   Arrow Keys or A/D - Move left/right
echo   Space / Up / W    - Jump
echo   Enter             - Start / Restart
echo   ESC               - Quit game
echo.

%QEMU% -drive format=raw,file=build\baremetal_mario.img -audiodev dsound,id=snd0 -machine pcspk-audiodev=snd0

echo.
echo Game closed.
