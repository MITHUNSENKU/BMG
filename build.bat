@echo off
REM =============================================================================
REM BARE METAL MARIO - Build Script
REM Assembles the bootloader + kernel and creates a bootable USB/floppy image
REM =============================================================================

echo ============================================
echo   BARE METAL MARIO - Build System
echo ============================================

REM Find NASM
set NASM=nasm
where nasm >nul 2>&1
if errorlevel 1 (
    if exist "%LOCALAPPDATA%\bin\NASM\nasm.exe" (
        set NASM="%LOCALAPPDATA%\bin\NASM\nasm.exe"
    ) else if exist "C:\Program Files\NASM\nasm.exe" (
        set NASM="C:\Program Files\NASM\nasm.exe"
    ) else if exist "C:\Program Files (x86)\NASM\nasm.exe" (
        set NASM="C:\Program Files (x86)\NASM\nasm.exe"
    ) else (
        echo ERROR: NASM not found! Install from https://www.nasm.us/
        exit /b 1
    )
)

if not exist build mkdir build

echo.
echo [1/3] Assembling bootloader...
%NASM% -f bin src\boot.asm -o build\boot.bin
if errorlevel 1 (
    echo ERROR: Bootloader assembly failed!
    exit /b 1
)
echo       OK - boot.bin created

echo.
echo [2/3] Assembling kernel...
%NASM% -f bin -I src\ src\kernel.asm -o build\kernel.bin
if errorlevel 1 (
    echo ERROR: Kernel assembly failed!
    exit /b 1
)
echo       OK - kernel.bin created

echo.
echo [3/3] Creating bootable disk image...

for %%F in (build\boot.bin) do set BOOT_SIZE=%%~zF
for %%F in (build\kernel.bin) do set KERNEL_SIZE=%%~zF
echo       Boot sector: %BOOT_SIZE% bytes
echo       Kernel:      %KERNEL_SIZE% bytes

powershell -NoProfile -Command "$boot = [System.IO.File]::ReadAllBytes('build\boot.bin'); $kernel = [System.IO.File]::ReadAllBytes('build\kernel.bin'); $total = 1474560; $img = New-Object byte[] $total; [System.Array]::Copy($boot, 0, $img, 0, $boot.Length); [System.Array]::Copy($kernel, 0, $img, $boot.Length, $kernel.Length); [System.IO.File]::WriteAllBytes('build\baremetal_mario.img', $img)"
if errorlevel 1 (
    echo ERROR: Image creation failed!
    exit /b 1
)

echo       OK - baremetal_mario.img created (1.44MB bootable image)
echo.
echo ============================================
echo   BUILD SUCCESSFUL!
echo ============================================
echo.
echo   Output: build\baremetal_mario.img
echo.
echo   To test with QEMU:
echo     run.bat
echo.
echo   To write to USB pendrive:
echo     Use Rufus (DD mode) or Win32DiskImager / dd to write build\baremetal_mario.img
echo.
