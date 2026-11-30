# VANTERION OS

A lightweight, modular operating-system-style interface for ESP32 devices.

**Repository:** `Vanterion/own-os`  
**Device/system name:** **VANTERION OS**  
**Status:** Early development

VANTERION OS is being built for a 2.8-inch ESP32 touch-display board. The initial interface target is landscape (320×240). This project is not Android or desktop Linux; it is an embedded application framework running on ESP32 firmware.

## Current progress

- [x] Repository foundation and project documentation
- [x] MIT License
- [x] Initial Arduino sketch and system-manager skeleton
- [x] Basic boot, storage and fixed-size event services
- [ ] Verify the exact development board and hardware revision
- [ ] Add and test display and touch drivers
- [ ] Build the first graphical interface

> **Testing note:** The initial code is a foundation only. It has not yet been confirmed on the physical target board. Hardware-specific features will not be marked complete until tested.

## Goals

- Keep RAM and flash usage low.
- Use a modular core that is separate from hardware drivers.
- Provide a touch-friendly landscape interface.
- Make system services and small apps easy to add.
- Keep builds reproducible and document tested hardware.

## Planned features

| Feature | Status |
|---|---|
| Startup and system lifecycle | Basic boot manager added |
| Runtime and memory diagnostics | Basic Serial diagnostics |
| Persistent settings | Preferences wrapper added |
| Display and touch support | Waiting for board verification |
| Boot, lock and home screens | Planned |
| App manager | Planned |
| Built-in utilities | Planned |

## Hardware target

- ESP32-based 2.8-inch touch display board
- Display resolution: 240×320
- Intended UI orientation: landscape, 320×240

The exact ESP32 variant, TFT controller, touch controller, flash/PSRAM configuration and pin mapping are not yet verified. See [Hardware Notes](docs/HARDWARE.md) before selecting drivers.

## Getting started

1. Install **Arduino IDE**.
2. Install the **ESP32 board package** using Espressif's Arduino core.
3. Open `VANTERION_OS.ino`.
4. Select the correct ESP32 board profile only after identifying your board.
5. Build and upload when the board profile is confirmed.

The current sketch starts the core services, initializes ESP32 Preferences storage, and reports runtime information over Serial. Display and touch initialization are not included yet.

## Repository structure

```text
own-os/
├── docs/
│   ├── ARCHITECTURE.md
│   ├── HARDWARE.md
│   └── ROADMAP.md
├── src/
│   └── system/
│       ├── boot_manager.cpp / .h
│       ├── event_manager.cpp / .h
│       ├── storage_manager.cpp / .h
│       └── system_manager.cpp / .h
├── VANTERION_OS.ino
├── .gitignore
├── LICENSE
└── README.md
```

## Development principles

- Measure memory instead of guessing.
- Avoid unnecessary background tasks and large dynamic allocations.
- Keep hardware-specific code out of the system core.
- Do not assume pin mappings from a visually similar board.
- Mark features as tested only after compiling and checking them on hardware.

## License

This project is licensed under the [MIT License](LICENSE).
