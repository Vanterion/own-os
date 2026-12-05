# Hardware Notes

## Target board

- Board: ESP32-2432S028 (CYD / Cheap Yellow Display), as previously identified by the user.
- User-provided product link: https://th.shp.ee/3TP5GY4y
- ESP32-WROOM-32 family; seller listing states dual-core up to 240 MHz and 520 KB SRAM.
- Display: 2.8-inch TFT, 240×320 pixels; intended landscape orientation is 320×240.
- The user's supplied listing identifies the TFT controller as ILI9341.
- Touch controller is assumed to be XPT2046 for the common CYD layout; the driver is implemented but calibration and physical response are not yet verified.

## On-board display connections

The current ILI9341 driver uses the common ESP32-2432S028 CYD onboard mapping. These are PCB connections, not wires the user needs to add.

| Signal | ESP32 GPIO |
|---|---:|
| TFT SCK | 14 |
| TFT MISO | 12 |
| TFT MOSI | 13 |
| TFT CS | 15 |
| TFT DC | 2 |
| TFT reset | -1 (board reset tied to EN) |
| Backlight | 21 |

- Display SPI uses the ESP32 HSPI peripheral.
- The backlight is enabled by setting GPIO21 HIGH.
- XPT2046 touch: CLK 25, MOSI 32, MISO 39, CS 33, IRQ 36. The firmware initializes a separate VSPI bus for touch.
- GPIO uses 3.3 V logic. Do not apply 5 V signals to ESP32 GPIO.

## Important board-variant note

ESP32-2432S028 boards have appeared with different display-controller batches/revisions. The user's supplied listing states ILI9341, so the current firmware targets ILI9341. If the panel stays white or displays incorrectly after flashing, stop and verify the exact panel/controller revision rather than changing pins at random. No additional wiring is required for the onboard screen.

## Arduino IDE setup

Install these libraries through Arduino IDE Library Manager:

1. **Adafruit GFX Library**
2. **Adafruit ILI9341**

Select an ESP32 board profile matching ESP32-WROOM-32. The current code targets a 4 MB flash configuration where supported by the selected board profile; verify the exact board option before uploading.

## Speaker and connectivity\n\n- The user already has a separate 3 W speaker; do not add a speaker purchase to the parts list.\n- The amplifier/control GPIO is not yet recorded. Firmware currently stores the audio enabled/disabled preference but does not claim to electrically mute the amplifier.\n- Web configuration uses the ESP32's built-in Wi-Fi in SoftAP mode; no additional Wi-Fi module is required.\n- OTA firmware upload requires a partition layout with OTA slots.\n\n## Touch calibration

The initial XPT2046 driver uses approximate raw calibration bounds (250–3850) and a landscape axis mapping. Touch coordinates must be checked on the actual board; adjust `kRawMinX`, `kRawMaxX`, `kRawMinY`, and `kRawMaxY` in `src/input/xpt2046_driver.h` if needed.

## Still unverified

- Exact PCB revision and display-controller batch beyond the user's listing.
- Touch controller revision and calibration.
- Actual flash size and whether PSRAM is present.
- Firmware compile and physical-board test.

## Design constraints

- Use the existing board only; no external wiring or extra modules are required for the built-in display.
- Keep Wi-Fi and Bluetooth disabled until a feature needs them.
- Keep display/UI code modular and measure free heap on hardware.
