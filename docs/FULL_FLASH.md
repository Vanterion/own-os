# VANTERION OS First-Time Full Flash

This package targets the classic ESP32 / ESP32-WROOM-32 with 4 MB flash. Confirm the board's actual flash capacity before installation.

## Package
- \`bootloader.bin\` at \`0x1000\`
- \`partitions.bin\` at \`0x8000\`
- \`boot_app0.bin\` at \`0xE000\`
- \`VANTERION_OS.bin\` at \`0x10000\`
- \`flash_full.bat\` for Windows
- \`prepare_sd.ps1\` to prepare the microSD
- \`manifest.json\` with file sizes and SHA-256 hashes

## First-time installation
1. Extract the FullFlash ZIP.
2. Install Python 3 with the \`py\` launcher.
3. Insert the 32 GB microSD and connect the supported classic ESP32 4 MB board over USB.
4. Close Serial Monitor and other programs using the COM port.
5. Run \`flash_full.bat\` and enter the ESP32 COM port.
6. After firmware flashing, select the microSD drive letter from the detected removable drives.
7. Check the displayed drive letter, label and size. Type the exact confirmation \`ERASE X\` (replace X with the selected letter) to proceed.
8. The selected removable volume is formatted as FAT32 with label \`VANTERION\`. Its existing partition layout is kept. The installer creates:
   - \`VANTERION\MEDIA\IMAGES\`
   - \`VANTERION\MEDIA\VIDEOS\`
11. Wait for the installer to report SUCCESS. Open Serial Monitor at 115200 baud.

## Data-loss warning
Formatting erases all files on the selected microSD volume. The installer only offers Windows volumes detected as removable and checks for a size consistent with a 32 GB card. It does not repartition or securely wipe the physical card. Do not select a USB drive or another removable device.

The installer also erases all internal ESP32 flash, including saved settings and Wi-Fi credentials. Use only on supported classic ESP32 hardware with 4 MB flash; do not use on ESP32-S2/S3/C3 or boards with a different flash capacity. This is a first-time installer; use a firmware-only update process for later updates so the SD card is not formatted again.
