@echo off
setlocal EnableExtensions
title VANTERION OS First-Time Full Flash Installer
echo VANTERION OS - FIRST-TIME FULL INSTALL
echo Target: classic ESP32 / ESP32-WROOM-32, 4 MB flash
echo WARNING: This erases internal ESP32 flash, including saved settings.
echo The microSD volume will also be formatted as FAT32 and its files erased.
echo.
for %%F in (bootloader.bin partitions.bin boot_app0.bin VANTERION_OS.bin prepare_sd.ps1) do (
  if not exist "%~dp0%%F" (
    echo ERROR: Missing %%F
    pause
    exit /b 1
  )
)
set /p PORT=Enter ESP32 COM port (example COM5):
if "%PORT%"=="" exit /b 1
where py >nul 2>nul || (echo Install Python 3 first.& pause & exit /b 1)
py -3 -m pip install "esptool>=4.8,<5"
if errorlevel 1 (echo Could not install esptool.& pause & exit /b 1)
set "FLASH_ID_LOG=%TEMP%\vanterion_flash_id_%RANDOM%.log"
echo Checking ESP32 chip and flash capacity before any erase...
py -3 -m esptool --chip esp32 --port "%PORT%" flash_id > "%FLASH_ID_LOG%" 2>&1
if errorlevel 1 (
  type "%FLASH_ID_LOG%"
  del "%FLASH_ID_LOG%" >nul 2>nul
  echo ERROR: Could not identify a supported classic ESP32. Nothing was erased.
  pause
  exit /b 1
)
type "%FLASH_ID_LOG%"
findstr /I /C:"Detected flash size: 4MB" "%FLASH_ID_LOG%" >nul
if errorlevel 1 (
  del "%FLASH_ID_LOG%" >nul 2>nul
  echo ERROR: Flash size was not confirmed as exactly 4MB. Nothing was erased.
  pause
  exit /b 1
)
del "%FLASH_ID_LOG%" >nul 2>nul
echo Flash capacity confirmed: 4MB.
echo.
echo FINAL WARNING: ALL internal ESP32 flash data will be erased.
set /p WIPE_CONFIRM=Type WIPE %PORT% to continue: 
if /I not "%WIPE_CONFIRM%"=="WIPE %PORT%" (
  echo Cancelled. Nothing was erased.
  pause
  exit /b 1
)
py -3 -m esptool --chip esp32 --port "%PORT%" --baud 460800 erase_flash
if errorlevel 1 (echo Erase failed. Check COM port and USB.& pause & exit /b 1)
py -3 -m esptool --chip esp32 --port "%PORT%" --baud 460800 write_flash -z --flash_mode dio --flash_freq 40m --flash_size 4MB 0x1000 "%~dp0bootloader.bin" 0x8000 "%~dp0partitions.bin" 0xe000 "%~dp0boot_app0.bin" 0x10000 "%~dp0VANTERION_OS.bin"
if errorlevel 1 (echo Flash failed.& pause & exit /b 1)
echo.
echo ESP32 firmware installed. Preparing microSD...
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0prepare_sd.ps1"
if errorlevel 1 (
  echo microSD preparation failed or was cancelled.
  echo Firmware is installed, but the SD card still needs preparation.
  pause
  exit /b 1
)
echo.
echo SUCCESS - VANTERION OS and microSD first-time setup completed.
echo Open Serial Monitor at 115200 baud.
pause
