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

## Current repository structure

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

## Implemented core (committed, not yet compiled/tested)

- `BootManager`: basic startup readiness and startup timestamp.
- `SystemState`: Starting, Ready, Degraded, Error, Stopped.
- `SystemError`: None and StorageUnavailable.
- `SystemInfo`: name/version/platform, uptime, free/minimum heap, CPU frequency and core count.
- `SystemManager`: initializes boot and storage, handles state, processes events and prints diagnostics every 5 seconds.
- `StorageManager`: Preferences namespace `vanterion`; bool, uint32 and String read/write helpers. Writes are read back for verification.
- `EventManager`: fixed 8-event queue, designed for main-loop use only, not thread-safe across FreeRTOS tasks.
- `VANTERION_OS.ino`: Serial 115200, initializes SystemManager, calls update in loop with a 1 ms yield delay.

## Startup behavior

If Preferences initializes, system state is Ready. If storage initialization fails, state becomes Degraded and the system still runs non-storage portions. `SystemManager::begin()` returns true only for Ready.

## Not implemented / not verified

- No TFT initialization or graphical UI.
- No touch input.
- No Wi-Fi/Bluetooth manager.
- No TF/SD manager.
- GPIO and touch controller unknown.
- No compile or physical-board test has been performed. Code is a development scaffold, not production-ready.

## Next steps

1. Compile the current core with a suitable ESP32 Arduino board profile.
2. Fix compile issues based on actual compiler output.
3. Test Preferences and Serial diagnostics on the board.
4. Identify touch controller and exact pin map.
5. Add ILI9341 display module and UI after confirming board wiring.
6. Update this file and related docs after every meaningful project change.

## Resume instructions

Read the latest repository state and this handoff file before editing:
https://github.com/Vanterion/own-os/blob/main/docs/PROJECT_CONTEXT.md
