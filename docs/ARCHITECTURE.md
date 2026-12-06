# Architecture

## System layers

1. **System core** — startup, lifecycle state, events, storage and runtime information.
2. **Hardware abstraction** — board-specific display and future touch/SD/connectivity services.
3. **User interface** — screen lifecycle, rendering and navigation.
4. **Applications** — small modules managed by the system.

## Current modules

- `SystemManager`: startup/update lifecycle, state, event processing and diagnostics.
- `StorageManager`: ESP32 Preferences namespace `vanterion`.
- `AudioManager`: mono PCM16 output through the ESP32 internal DAC2 / GPIO26 to the CYD onboard SC8002B amplifier; applies software volume and mute.
- `EventManager`: fixed-size queue with eight slots; main-loop use only.
- `DisplayDriver`: hardware-driver interface.
- `ILI9341Driver`: concrete onboard TFT driver for the common ESP32-2432S028 CYD mapping.
- `DisplayManager`: driver attachment, initialization, status and guarded drawing.
- `TouchDriver`: hardware-independent touch input interface.
- `XPT2046Driver`: onboard touch controller driver using software SPI so VSPI remains available for the microSD slot; reports screen coordinates to the main loop.
- `Screen`: UI lifecycle (`onEnter`, `onUpdate`, `onDraw`, `onExit`).
- `ScreenManager`: switches screens, forwards update/render calls, and dispatches touch events; screen objects remain owned by the application.
- `XPT2046Driver`: reads and averages touch samples from the common CYD touch controller using software SPI. Coordinates use approximate calibration and require physical validation.
- `BootScreen`, `HomeScreen`, and `CalculatorScreen`: startup, touch-launchable home app grid, and a basic arithmetic calculator with decimal, percent, clear, delete, and divide-by-zero handling.
- `WebConfigService`: authenticated AP+STA setup portal, iPhone hotspot provisioning, device/audio status, firmware update, and streamed local media upload, paginated list, HTTP Range download, and delete routes.
- `SDMediaStorage`: onboard microSD mount/retry, safe media paths, chunked file writes, storage status, paginated listing, streamed reads, and deletion.

## Startup flow

1. Start Serial at 115200 baud.
2. Initialize system core and Preferences storage.
3. Attach and initialize the onboard ILI9341 display driver.
4. Enable the built-in backlight.
5. Render the Boot screen.
6. After approximately 1.8 seconds, switch to Home.
7. Start the local setup access point and authenticated web portal.
8. Continue system, web-server and screen updates in the main loop.

The current display driver uses the board's internal PCB connections. No external wiring is required. The driver targets the ILI9341 controller specified by the user's product listing.

## Audio data path

1. An audio source supplies signed mono PCM16 samples to `AudioManager::writePcm16`.
2. AudioManager applies the saved 0–100% gain or mute state.
3. Samples are converted to the ESP32 internal 8-bit DAC format.
4. I2S0 DAC2 / GPIO26 feeds the board's onboard SC8002B amplifier and P4 speaker connector.

No media decoder or application-level audio source is implemented yet; the output path is a driver foundation. The test tone provides a manual hardware-check path.

## Hardware assumptions

- Board family: ESP32-2432S028 (CYD), previously identified by the user.
- TFT: ILI9341 according to the supplied listing.
- Display SPI: HSPI, SCK 14, MISO 12, MOSI 13, CS 15, DC 2.
- Backlight: GPIO21.
- TFT reset: tied to board EN; driver passes -1 for a separate reset pin.
- Common XPT2046 touch mapping is documented in HARDWARE.md but not yet used.

ESP32-2432S028 boards may have display-controller variants. If the physical panel does not match ILI9341, the driver must be adjusted to the actual board revision.

## Web configuration and firmware update

- The device starts a setup AP with SSID `VANTERION-SETUP-XXXXXX`.
- A random 20-character portal password is generated once, saved in Preferences and printed to Serial Monitor.
- Portal URL: `http://192.168.4.1`; HTTP Basic Authentication username: `admin`; password: the generated portal password.
- `/api/status` reports version, uptime, free heap, audio enabled state and volume.
- `/api/audio` updates AudioManager's enabled state and volume (0–100%); both are persisted in Preferences. Software gain is applied when PCM samples are written.
- `/api/audio/test` plays a short 440 Hz tone through the onboard amplifier when audio is enabled.
- `/update` accepts an authenticated `.bin` upload through the ESP32 Update API.
- OTA requires an OTA-capable partition scheme and sufficient free app slot space.

## Validation status

The concrete display/touch/audio drivers and startup integration have passed GitHub Actions compilation. No USB flash or physical display, touch, or speaker test has yet been completed. Do not describe the hardware as verified working until the user tests it.


## Local Media Transfer

The local Media Transfer feature runs inside the existing `WebConfigService` on port 80. The browser uploads media using the WebServer multipart upload callback; each incoming chunk is written directly to the microSD card through `SDMediaStorage`. The firmware does not buffer whole files in RAM. The browser can open or download saved files; the download route streams fixed-size chunks and supports a single HTTP byte range for video seeking.

The common CYD SD slot uses VSPI with CS 5, SCK 18, MISO 19, and MOSI 23. Because the existing XPT2046 driver had assigned VSPI to a different set of pins, touch input now uses bit-banged SPI on GPIO25/32/39/33, leaving the hardware VSPI peripheral for the SD card. The TFT remains on HSPI.

The portal runs in Wi-Fi AP+STA mode. The setup AP remains available while the device attempts to join a saved 2.4 GHz network such as an iPhone Personal Hotspot. mDNS advertises `vanterion.local` when supported; the STA IP is also printed to Serial Monitor.

Storage paths:
- `/VANTERION/MEDIA/IMAGES`
- `/VANTERION/MEDIA/VIDEOS`

Only allowlisted extensions are accepted. Filenames and read/delete paths are validated, duplicate names receive a suffix, writes and reads are streamed, incomplete uploads are removed, listing is paginated at 40 files per page, and a small free-space reserve is retained. The portal can retry mounting a missing SD card while running. microSD mount failure does not block OS startup and the card is never auto-formatted.

This is source implementation only. Compile, exact board revision, SD mounting, sustained writes, iPhone hotspot routing/mDNS, and large-file uploads remain to be physically verified. See [MEDIA_TRANSFER.md](MEDIA_TRANSFER.md).


## SD hardware assumptions

- Common CYD microSD SPI pins: CS GPIO5, SCK GPIO18, MISO GPIO19, MOSI GPIO23.
- SD uses VSPI. Touch uses software SPI to avoid sharing the VSPI peripheral with different pin assignments.
- Exact CYD PCB revision and SD pin mapping must be checked on the physical board before treating this mapping as verified.
