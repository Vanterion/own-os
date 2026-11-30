# VANTERION OS — Chat Handoff Context

Use this file to resume work in a new ChatGPT conversation. Read this file and the linked project docs before making changes.

## Project identity

- GitHub repository: https://github.com/Vanterion/own-os
- Default branch: `main`
- Repository slug: `own-os`
- Product/system name shown to users: **VANTERION OS**
- License: MIT
- Target platform: ESP32-based 2.8-inch touch display
- Intended UI orientation: landscape, 320×240
- Development environment: Arduino IDE on Windows

## User preferences and working rules

- Explain in simple, direct Thai.
- Make real changes in the GitHub repository when asked to continue development.
- Avoid repeating information and avoid unnecessary hardware purchases.
- Preserve the system name **VANTERION OS**; do not call the product OWN OS. `own-os` is only the repository name.
- Do not guess board pinouts, display controllers, touch controllers, or board revisions.
- Never claim code compiles or works on hardware unless it has actually been tested.
- Keep the firmware lightweight and modular.

## Hardware facts and unknowns

Known target:
- ESP32 Arduino Wi-Fi/Bluetooth 2.8-inch 240×320 TFT touch development board, based on the product title supplied by the user.
- User supplied Shopee short link: https://th.shp.ee/3TP5GY4y
- A search surfaced a Shopee listing with the same product title, but the short link could not be directly resolved and the accessible listing details do not verify the exact board revision or controllers.
- Intended landscape UI: 320×240.

Still unverified:
- Exact product page and selected variant
- Board model and revision
- ESP32 module variant
- TFT controller
- Touch controller
- GPIO pin mapping
- Flash and PSRAM configuration

Do not add a display or touch driver until the exact board and controllers are confirmed. Ask for clear front/back PCB photos or a screenshot of the listing's specification/variant section if needed.

## Repository state

Current files:
```text
own-os/
├── docs/
│   ├── ARCHITECTURE.md
│   ├── HARDWARE.md
│   ├── PROJECT_CONTEXT.md
│   └── ROADMAP.md
├── src/
│   └── system/
│       ├── boot_manager.cpp
│       ├── boot_manager.h
│       ├── event_manager.cpp
│       ├── event_manager.h
│       ├── storage_manager.cpp
│       ├── storage_manager.h
│       ├── system_manager.cpp
│       └── system_manager.h
├── VANTERION_OS.ino
├── .gitignore
├── LICENSE
└── README.md
```

## Implemented foundation

- `VANTERION_OS.ino`: Arduino `setup()` and `loop()` entry point.
- `BootManager`: basic startup logging and ready flag.
- `StorageManager`: ESP32 Preferences wrapper using namespace `vanterion`, currently bool and uint32 accessors.
- `EventManager`: fixed-size queue with 8 slots. Designed for main-loop use; not thread-safe across FreeRTOS tasks.
- `SystemManager`: initializes boot and storage services, processes queued events, and prints uptime/free heap/minimum free heap over Serial.
- Serial diagnostics are emitted every 5 seconds.

## Important limitations

- No TFT initialization or graphics UI yet.
- No touch input yet.
- No verified board profile or pin map.
- Firmware has not been compiled and tested on the physical target board.
- Treat current code as an initial scaffold, not a finished operating system.

## Next development priorities

1. Verify exact board model/revision and controller details.
2. Improve core services and error handling.
3. Add a display abstraction and driver only after hardware verification.
4. Add touch input abstraction and driver.
5. Build boot screen and home screen.
6. Update README, ROADMAP, ARCHITECTURE, HARDWARE, and this handoff file whenever project state changes.

## Instructions for the next ChatGPT session

Start by reading this file from the repository:
https://github.com/Vanterion/own-os/blob/main/docs/PROJECT_CONTEXT.md

Then inspect the current repository files and recent commits before editing. Continue from the actual GitHub state; do not assume this handoff file is more current than the repository.
