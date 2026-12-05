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
- `XPT2046Driver`: onboard touch controller driver on a separate VSPI bus; reports screen coordinates to the main loop.
- `Screen`: UI lifecycle (`onEnter`, `onUpdate`, `onDraw`, `onExit`).
- `ScreenManager`: switches screens and forwards update/render calls; screen objects remain owned by the application.
- `BootScreen` and `HomeScreen`: startup and static home renderers.
- `WebConfigService`: local Wi-Fi setup AP, HTTP Basic Authentication, device status, audio volume/mute endpoints, and ESP32 Update API upload route.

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

The concrete display/touch/audio drivers and startup integration are source-code implementations only. No Arduino build, USB flash, or physical display test has yet been completed. Do not describe the display as verified working until the user tests it or build/hardware logs confirm it.


## Media Center (planned)

The selected design uses both LittleFS and microSD. A common media storage interface will isolate filesystem details from HTTP handlers. The existing authenticated WebConfigService should own/register Media API routes so the device does not start a second HTTP server on port 80. The browser handles image decoding and video playback; ESP32 serves files in fixed-size chunks and supports HTTP Range requests for seeking. File listings are paginated, uploads are streamed, and only one media stream is allowed initially. SD mount failure must not block boot; do not auto-format filesystems. See [MEDIA_CENTER.md](MEDIA_CENTER.md) for endpoint contracts, path safety, resource limits, and staged implementation.

This is a design plan only. LittleFS, SD, media APIs, Range streaming, uploads, and the web application are not implemented or tested.


## Cloud Media Center (planned)

Cloudflare R2 is the selected primary remote media store. A Cloudflare Worker will host the Media Center web app/API and access a private R2 bucket through a binding. Authenticated browser clients receive short-lived, single-object presigned URLs for direct uploads/downloads, so image/video bytes bypass ESP32 RAM and video playback can use HTTP byte ranges in the browser. R2 signing credentials stay in Worker secrets; the ESP32 stores only a revocable device token in NVS.

The current firmware is SoftAP-only. Cloud connectivity requires adding Wi-Fi STA/AP+STA provisioning and HTTPS/TLS. LittleFS is a bounded local cache/config store; microSD will be a future optional storage adapter/sync source. See [MEDIA_CENTER.md](MEDIA_CENTER.md).

This is design only. No Worker, R2 bucket/binding, CORS, pairing, STA mode, cloud API, or Media Center UI has been implemented or tested.
