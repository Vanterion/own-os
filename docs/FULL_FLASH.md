# VANTERION OS Full Flash

This package targets the classic ESP32 / ESP32-WROOM-32 with 4 MB flash.

## Package
- `bootloader.bin` at `0x1000`
- `partitions.bin` at `0x8000`
- `boot_app0.bin` at `0xE000`
- `VANTERION_OS.bin` at `0x10000`
- `flash_full.bat` for Windows
- `manifest.json` with file sizes and SHA-256 hashes

## Partition layout
| Region | Offset | Size |
|---|---:|---:|
| NVS | 0x9000 | 20 KB |
| OTA data | 0xE000 | 8 KB |
| App slot 0 | 0x10000 | 1.5 MB |
| App slot 1 | 0x190000 | 1.5 MB |
| SPIFFS | 0x310000 | 960 KB |

## Install
1. Extract the FullFlash ZIP.
2. Install Python 3 with the `py` launcher.
3. Connect a supported classic ESP32 4 MB board over USB.
4. Close Serial Monitor and other programs using the COM port.
5. Run `flash_full.bat`, enter the COM port and wait for SUCCESS.
6. Open Serial Monitor at 115200 baud.

**Warning:** The installer erases all internal ESP32 flash, including saved settings and Wi-Fi credentials. It does not erase the external microSD card. Use only on classic ESP32 hardware with 4 MB flash; do not use on ESP32-S2/S3/C3 or boards with different flash capacity.
