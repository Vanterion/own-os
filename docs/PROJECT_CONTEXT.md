# VANTERION OS — Chat Handoff Context

Use this file to resume work in a new ChatGPT conversation. Read this file and the linked project docs before making changes.

## Project identity

- GitHub repository: https://github.com/Vanterion/own-os
- Default branch: `main`
- Repository slug: `own-os`
- Product/system name shown to users: **VANTERION OS**
- License: MIT
- Target: ESP32 Wi-Fi/Bluetooth board with 2.8-inch ILI9341 TFT touch display
- Intended UI orientation: landscape, 320×240
- Development environment: Arduino IDE on Windows

## User preferences and working rules

- Explain in simple, direct Thai.
- Make real changes in the GitHub repository when asked to continue development.
- Avoid repeating information and avoid unnecessary hardware purchases.
- Preserve the system name **VANTERION OS**; do not call the product OWN OS. `own-os` is only the repository name.
- Do not guess board pinouts, touch controllers, or board revisions.
- Never claim code compiles or works on hardware unless it has actually been tested.
- Keep the firmware lightweight and modular.

## Hardware facts

From the user's supplied Shopee listing and detailed specification:
- Product link: https://th.shp.ee/3TP5GY4y
- ESP32 dual-core 32-bit, up to 240 MHz (seller-stated)
- Internal SRAM: 520 KB (seller-stated)
- 2.8-inch TFT, ILI9341 controller
- Resolution listed as 320×240; the earlier product title said 240×320, likely orientation wording for the same pixel matrix.
- 65K / 16-bit RGB color
- Wi-Fi 802.11 b/g/n; Bluetooth 4.2 BR/EDR and BLE (seller-stated)
- PCB onboard antenna, stated 2 dBi
- TF card slot mentioned
- Seller lists 5 V operating voltage and 115 mA display current; scope of these electrical figures is not confirmed.
- Seller mentions UART, SPI, SDIO, I2C, IR, ADC, DAC and PWM; "I/O:22" is a seller-stated count, not a verified GPIO map.
- Default serial speed stated as 115200 bps.

## Hardware still unverified

- Exact ESP32 chip/module and board revision
- Touch controller model and interface
- TFT SPI/control/backlight pin mapping
- Touch pin mapping and interrupt behavior
- TF/SD pin mapping and SPI bus sharing
- Flash and PSRAM capacity
- Whether 5 V / 115 mA refer to the whole board or display only
- Which of the claimed 22 I/O pins are actually exposed and usable

Important electrical caution: do not connect 5 V signals directly to ESP32 GPIO. Treat ESP32 GPIO as 3.3 V logic unless exact board documentation proves otherwise.

The ILI9341 controller is sufficiently identified to plan an ILI9341-compatible display driver, but do not assume the touch controller or pinout from it. Request clear front/back PCB photos or the board pinout before wiring or enabling touch.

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
- No verified board pin map or touch controller.
- Firmware has not been compiled and tested on the physical target board.
- Treat current code as an initial scaffold, not a finished operating system.

## Next development priorities

1. Obtain/verify board pinout and touch controller.
2. Confirm exact ESP32 module, flash and PSRAM.
3. Add an ILI9341 display abstraction/driver using verified pin assignments.
4. Add touch input abstraction after identifying the touch controller.
5. Build boot screen and home screen.
6. Update README, ROADMAP, ARCHITECTURE, HARDWARE, and this handoff file whenever project state changes.

## Instructions for the next ChatGPT session

Start by reading this file from the repository:
https://github.com/Vanterion/own-os/blob/main/docs/PROJECT_CONTEXT.md

Then inspect the current repository files and recent commits before editing. Continue from the actual GitHub state; do not assume this handoff file is more current than the repository.
