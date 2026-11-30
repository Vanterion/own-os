# VANTERION OS

A lightweight, modular operating-system-style firmware for ESP32 devices.

**Repository:** `Vanterion/own-os`  
**System name:** **VANTERION OS**  
**Version:** `0.1.0-dev`  
**Status:** Early development

VANTERION OS targets an ESP32 board with a 2.8-inch ILI9341 TFT touch display. The planned UI orientation is landscape (320×240). This is an embedded firmware project, not Android or desktop Linux.

## Current progress

- [x] Repository foundation and MIT License
- [x] Arduino entry point
- [x] Boot manager
- [x] System lifecycle states and basic error reporting
- [x] Runtime information structure (uptime, heap, CPU frequency and core count)
- [x] Fixed-size event queue (8 events)
- [x] Preferences storage for bool, uint32 and String values
- [ ] Compile and verify core on the physical target
- [ ] Verify board GPIO and touch controller
- [ ] Add ILI9341 display driver and UI

> **Testing status:** The code changes are committed, but have not yet been compiled or tested on the physical board. Do not treat hardware support as verified.

## Core design

- Keep the system core independent from board-specific GPIO.
- Avoid large dynamic allocations and unnecessary background tasks.
- Keep hardware services modular.
- Report degraded startup if persistent storage cannot initialize.
- Keep the event queue for main-loop use; it is not thread-safe across FreeRTOS tasks.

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

The current firmware initializes the core and Preferences storage, then prints system state and memory/CPU diagnostics. It does not initialize TFT, touch, Wi-Fi or Bluetooth yet.

## Repository structure

```text
own-os/
├── docs/
│   ├── ARCHITECTURE.md
│   ├── HARDWARE.md
│   ├── PROJECT_CONTEXT.md
│   └── ROADMAP.md
├── src/
│   └── system/
│       ├── boot_manager.cpp / .h
│       ├── event_manager.cpp / .h
│       ├── storage_manager.cpp / .h
│       ├── system_info.h
│       ├── system_manager.cpp / .h
│       └── system_state.h
├── VANTERION_OS.ino
├── .gitignore
├── LICENSE
└── README.md
```

## License

MIT — see [LICENSE](LICENSE).
