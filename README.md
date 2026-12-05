# VANTERION OS

A lightweight, modular operating-system-style firmware for ESP32 devices.

**Repository:** `Vanterion/own-os`  
**System name:** **VANTERION OS**  
**Version:** `0.2.0-dev`  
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
- [x] Add authenticated local Web Configuration portal and OTA upload endpoint (source implemented; hardware test pending)
- [x] Add AudioManager for onboard amplifier output through internal DAC2 / GPIO26
- [x] Apply software PCM volume scaling (0–100%) and mute state
- [x] Persist audio volume and enabled state in Preferences
- [x] Add authenticated web controls for volume and mute
- [x] Add a user-triggered short speaker test tone in the web portal
- [x] Add initial XPT2046 touch input driver
- [ ] Verify touch calibration and coordinate mapping on the physical board
- [ ] Verify firmware build, OTA partition layout, and display output on the physical board
- [ ] Add interactive navigation and applications
- [x] Add streamed image/video upload, paginated media browser, download and HTTP Range streaming routes (source implemented; hardware validation pending)

> **Testing status:** The ILI9341 driver and startup integration have been committed, but have not yet been compiled or flashed on the physical board. The current Home screen is static; touch-down coordinates are logged for calibration, but tap navigation is not implemented yet. The latest firmware hardening changes still require a fresh build and physical testing.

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

## GitHub firmware builds

Every source-code push to `main` triggers `.github/workflows/firmware-build.yml`. If compilation succeeds, GitHub Actions publishes a Release containing `VANTERION_OS.bin` and `manifest.json`; the release tag is pinned to the exact commit that triggered that build. Documentation-only changes do not trigger a build. The first run exposed a sketch-folder naming mismatch; the workflow now stages the sketch in a folder named `VANTERION_OS`. Check the Actions result before using a Release. This is the build-and-publish stage; automatic device-side GitHub update checking and installation are not implemented yet.

## Local Web Configuration and OTA

The firmware starts a password-protected Wi-Fi setup access point named `VANTERION-SETUP-XXXXXX`. The generated portal password is stored in Preferences and printed to Serial Monitor at 115200 baud. Connect a phone to that access point, then open `http://192.168.4.1`. The portal uses HTTP Basic Authentication (username `admin`, password equal to the portal password) and provides device status, audio mute and volume controls (0–100%), a short test tone button, and `.bin` firmware upload. Volume scaling is applied to signed PCM16 samples before output through the ESP32 internal DAC2 on GPIO26 to the onboard SC8002B amplifier.

**Important:** Select an ESP32 partition scheme with OTA app slots before the first upload. OTA will fail if the selected partition table has no OTA slot or insufficient space. The onboard amplifier input is driven by GPIO26 (internal DAC2); no additional amplifier module or user wiring is planned. AudioManager currently provides the PCM output and software gain path, but a media/player source has not yet been added. A short test tone is available in the web portal; physical audio output and volume steps still need testing.

## Architecture principles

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
│   ├── input/
│   │   ├── touch_driver.h
│   │   └── xpt2046_driver.cpp / .h
│   ├── network/
│   │   └── web_config_service.cpp / .h
│   ├── system/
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


## Local Media Transfer

The local Media Transfer feature accepts supported image and video files from a phone browser and writes upload chunks directly to the CYD onboard microSD card. It reuses the existing authenticated `WebConfigService`; no Cloudflare R2, separate web server, or second ESP32 board is required.

- iPhone Personal Hotspot connection can be configured in the local portal (2.4 GHz Wi-Fi).
- SD storage uses the common CYD pins CS 5, SCK 18, MISO 19, MOSI 23.
- Touch input uses software SPI so the VSPI peripheral can be reserved for the SD card.
- Supported upload extensions: JPG/JPEG, PNG, BMP, GIF, MP4, MOV, M4V.
- Uploads and downloads are streamed in small chunks; video download supports HTTP byte ranges for browser seeking without buffering whole files in ESP32 RAM.
- Uploads are written to temporary `.part` files and renamed only after successful completion; abandoned temporary files are cleaned at mount.\n- File listing is paginated (up to 40 entries per request); uploads can be cancelled and incomplete files are removed.
- Files are stored under `/VANTERION/MEDIA/IMAGES` and `/VANTERION/MEDIA/VIDEOS`.

See [Media Transfer Design](docs/MEDIA_TRANSFER.md). Source implementation is committed. The earlier baseline compiled successfully. The current hardening revision is undergoing a fresh GitHub Actions build; physical SD/hotspot tests are still required.
