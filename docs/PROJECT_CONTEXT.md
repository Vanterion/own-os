# VANTERION OS — Chat Handoff Context

Read this file and the current repository before continuing project work.

## Identity and workflow

- Repository: https://github.com/Vanterion/own-os
- Branch: `main`
- Product/system name: **VANTERION OS** (repository slug `own-os` is not the product name)
- License: MIT
- Development environment: Arduino IDE on Windows
- User prefers simple, direct Thai and actual repository updates.
- Keep firmware lightweight and modular. Do not guess pinouts or claim unverified tests.

## Hardware facts

From the user's supplied Shopee listing and specifications:
- Product link: https://th.shp.ee/3TP5GY4y
- ESP32 dual-core 32-bit, up to 240 MHz, 520 KB internal SRAM (seller-stated)
- 2.8-inch TFT with ILI9341 controller
- 320×240 pixel matrix; earlier 240×320 refers to alternate orientation wording
- Wi-Fi 802.11 b/g/n and Bluetooth 4.2 BR/EDR + BLE (seller-stated)
- TF card slot, onboard PCB antenna (seller-stated)
- Touch controller, exact board revision, GPIO map, flash and PSRAM remain unverified

Do not connect 5 V signals directly to ESP32 GPIO. Treat GPIO as 3.3 V logic unless authoritative board documentation confirms otherwise.

## Repository structure

```text
own-os/
├── docs/
│   ├── ARCHITECTURE.md
│   ├── HARDWARE.md
│   ├── PROJECT_CONTEXT.md
│   └── ROADMAP.md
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
│       ├── boot_screen.cpp / .h
│       ├── home_screen.cpp / .h
│       ├── screen.h
│       └── screen_manager.cpp / .h
├── VANTERION_OS.ino
├── .gitignore
├── LICENSE
└── README.md
```

## Implemented system core

- `BootManager`: startup readiness and timestamp.
- `SystemState`: Starting, Ready, Degraded, Error, Stopped.
- `SystemManager`: boot/storage lifecycle, event processing and runtime diagnostics.
- `SystemInfo`: name/version/platform, uptime, heap, CPU frequency and core count.
- `StorageManager`: Preferences namespace `vanterion`; bool, uint32 and String helpers.
- `EventManager`: fixed 8-event queue; main-loop use only.

## Display and UI foundation

- `DisplayDriver`: hardware-independent interface for begin, rotation, dimensions, screen fill and text drawing.
- `DisplayManager`: driver attachment, initialization, status, dimensions and guarded drawing.
- `Screen`: common screen lifecycle methods: enter, update, draw and exit.
- `ScreenManager`: switches screens and forwards update/render calls. It stores non-owning pointers, so screen objects must remain alive while in use.
- `BootScreen`: minimal VANTERION OS title/version renderer.
- `HomeScreen`: static home layout with system title and placeholder Applications/Settings labels.

The screen lifecycle and renderers are hardware-independent. They are not yet connected to the main sketch.

## Not implemented / not verified

- No concrete ILI9341 driver or physical display output.
- No touch input; touch controller unknown.
- No Wi-Fi/Bluetooth manager.
- No TF/SD manager.
- GPIO, board revision, flash and PSRAM unknown.
- No compile or physical-board test has been performed.

## Next steps

1. Verify exact board and GPIO/SPI/backlight wiring.
2. Add a concrete ILI9341 driver using the verified pin map.
3. Connect DisplayManager and ScreenManager to startup.
4. Add touch input and interactive navigation after controller identification.
5. Compile and test on the actual board; fix issues from real compiler output.
6. Update this file and related docs after meaningful changes.

## Resume instructions

Read the latest repository state and this handoff file before editing:
https://github.com/Vanterion/own-os/blob/main/docs/PROJECT_CONTEXT.md
