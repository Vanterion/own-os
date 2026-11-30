# VANTERION OS

A lightweight, modular operating-system-style firmware for ESP32 devices.

**Repository:** `Vanterion/own-os`  
**System name:** **VANTERION OS**  
**Version:** `0.1.0-dev`  
**Status:** Early development

VANTERION OS targets an ESP32 board with a 2.8-inch ILI9341 TFT touch display. The planned UI orientation is landscape (320×240). This is embedded firmware, not Android or desktop Linux.

## Current progress

- [x] Repository foundation and MIT License
- [x] Arduino entry point and boot manager
- [x] System lifecycle states, error reporting and runtime information
- [x] Fixed-size event queue (8 events)
- [x] Preferences storage for bool, uint32 and String values
- [x] Hardware-independent display driver interface
- [x] Display manager API and basic boot-screen renderer
- [ ] Implement concrete ILI9341 driver after confirming board pin mapping
- [ ] Compile and verify on the physical target
- [ ] Verify touch controller and GPIO mapping

> **Testing status:** The new display layer is an abstraction only. No concrete TFT driver is connected, and the code has not yet been compiled or tested on the physical board.

## Architecture principles

- Keep system core and UI independent from board-specific GPIO.
- Keep hardware drivers modular behind small interfaces.
- Avoid large dynamic allocations and unnecessary background tasks.
- Keep the event queue for main-loop use; it is not thread-safe across FreeRTOS tasks.
- Keep Wi-Fi and Bluetooth disabled until a feature needs them.

## Hardware target

- ESP32 dual-core board (seller-stated)
- 2.8-inch TFT, ILI9341 controller
- 320×240 pixel matrix; orientation can be configured
- Touch controller, exact board revision and GPIO map still unverified

See [Hardware Notes](docs/HARDWARE.md).

## Getting started

1. Install Arduino IDE and Espressif's Arduino-ESP32 core.
2. Open `VANTERION_OS.ino`.
3. Select the correct ESP32 board profile once the exact board model is confirmed.
4. Build and upload.
5. Open Serial Monitor at **115200 baud**.

The current sketch initializes the system core and Preferences storage, then prints system state and memory/CPU diagnostics. The display abstraction and boot screen are not yet wired to a physical driver.

## Repository structure

```text
own-os/
├── docs/
├── src/
│   ├── display/
│   │   ├── display_driver.h
│   │   └── display_manager.cpp / .h
│   ├── system/
│   │   ├── boot_manager.cpp / .h
│   │   ├── event_manager.cpp / .h
│   │   ├── storage_manager.cpp / .h
│   │   ├── system_info.h
│   │   ├── system_manager.cpp / .h
│   │   └── system_state.h
│   └── ui/
│       └── boot_screen.cpp / .h
├── VANTERION_OS.ino
├── .gitignore
├── LICENSE
└── README.md
```

## License

MIT — see [LICENSE](LICENSE).
