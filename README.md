# VANTERION OS

A lightweight, modular operating-system-style firmware for ESP32 devices.

**Repository:** `Vanterion/own-os`  
**System name:** **VANTERION OS**  
**Version:** `0.1.0-dev`  
**Status:** Early development

VANTERION OS targets the user's ESP32-2432S028 (CYD) board with its built-in 2.8-inch TFT. This is embedded firmware, not Android or desktop Linux.

## Current progress

- [x] Repository foundation and MIT License
- [x] System lifecycle, diagnostics, event queue and Preferences storage
- [x] Hardware-independent display interface and display manager
- [x] Screen lifecycle and screen manager
- [x] Boot and basic Home screen renderers
- [x] On-board ILI9341 driver for the common ESP32-2432S028 pin layout
- [x] Startup integration: Boot screen followed by Home screen
- [x] Add authenticated local Web Configuration portal and OTA upload endpoint (source implemented; hardware test pending)\n- [x] Persist audio enabled/disabled preference (speaker amplifier control pin not yet integrated)\n- [x] Add initial XPT2046 touch input driver\n- [ ] Verify touch calibration and coordinate mapping on the physical board
- [ ] Verify firmware build, OTA partition layout, and display output on the physical board
- [ ] Add interactive navigation and applications

> **Testing status:** The ILI9341 driver and startup integration have been committed, but have not yet been compiled or flashed on the physical board. The current Home screen is static; touch-down coordinates are logged for calibration, but tap navigation is not implemented yet.

## Hardware

- Board: ESP32-2432S028 (CYD)
- Display target: ILI9341, 240×320 panel, landscape UI
- On-board display connections are used internally; no external wiring is required.
- Touch input uses the common onboard XPT2046 pin layout; calibration still needs physical verification.

See [Hardware Notes](docs/HARDWARE.md).

## Arduino IDE setup

Install the following libraries using **Tools → Manage Libraries**:

1. Adafruit GFX Library
2. Adafruit ILI9341

Then:

1. Install the Espressif ESP32 board package.
2. Select the ESP32-WROOM-32-compatible board profile.
3. Open `VANTERION_OS.ino`.
4. Select the board's USB/serial port.
5. Build and upload over USB.
6. Open Serial Monitor at **115200 baud**.

The firmware attempts to initialize the built-in display, shows the VANTERION OS boot screen, then switches to the static Home screen.

## Local Web Configuration and OTA\n\nThe firmware starts a password-protected Wi-Fi setup access point named `VANTERION-SETUP-XXXXXX`. The generated portal password is stored in Preferences and printed to Serial Monitor at 115200 baud. Connect a phone to that access point, then open `http://192.168.4.1`. The portal uses HTTP Basic Authentication (username `admin`, password equal to the portal password) and provides device status, an audio preference toggle, and `.bin` firmware upload.\n\n**Important:** Select an ESP32 partition scheme with OTA app slots before the first upload. OTA will fail if the selected partition table has no OTA slot or insufficient space. The current audio toggle only persists the enabled/disabled preference; the physical 3 W speaker amplifier mute/control pin has not yet been identified or connected in firmware.\n\n## Architecture principles

- Keep system core and UI independent from board-specific GPIO.
- Keep hardware drivers modular behind small interfaces.
- Avoid large dynamic allocations and unnecessary background tasks.
- The event queue is for main-loop use only; it is not thread-safe across FreeRTOS tasks.
- Keep Wi-Fi and Bluetooth disabled until a feature needs them.
- Screen objects are owned by the application; ScreenManager stores non-owning pointers.

## Repository structure

```text
own-os/
├── docs/
├── src/
│   ├── display/
│   │   ├── display_driver.h
│   │   ├── display_manager.cpp / .h
│   │   └── ili9341_driver.cpp / .h
│   ├── input/\n│   │   ├── touch_driver.h\n│   │   └── xpt2046_driver.cpp / .h\n│   ├── network/\n│   │   └── web_config_service.cpp / .h\n│   ├── system/
│   └── ui/
│       ├── boot_screen.cpp / .h
│       ├── home_screen.cpp / .h
│       ├── screen.h
│       └── screen_manager.cpp / .h
├── VANTERION_OS.ino
└── LICENSE
```

## License

MIT — see [LICENSE](LICENSE).
