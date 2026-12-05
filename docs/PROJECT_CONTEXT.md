# VANTERION OS — Chat Handoff Context

Read this file and the current repository before continuing project work.

## Identity and workflow

- Repository: https://github.com/Vanterion/own-os
- Branch: `main`
- Product/system name: **VANTERION OS** (repository slug `own-os` is not the product name)
- Development environment: Arduino IDE on Windows
- User wants to use the existing board only, with no extra wiring or modules; firmware is flashed over USB.
- Keep firmware lightweight and modular. Do not claim builds or hardware tests that have not happened.

## Hardware profile

- User previously identified the board as **ESP32-2432S028 (CYD / Cheap Yellow Display)**.
- User's supplied product listing identifies the 2.8-inch TFT controller as **ILI9341**, resolution 240×320 (landscape orientation 320×240).
- ESP32-WROOM-32 family; listing claims dual-core up to 240 MHz and 520 KB SRAM.
- Common onboard display map used by the current driver: SCK 14, MISO 12, MOSI 13, CS 15, DC 2, backlight 21, reset tied to EN.
- XPT2046 touch map used by the current driver: CLK 25, MOSI 32, MISO 39, CS 33, IRQ 36. Initial calibration bounds are approximate and need physical verification.
- Board revisions/display batches may differ. The current driver targets the ILI9341 version stated by the user's listing.
- No external wiring is needed for the built-in TFT.

## Current code

### System core
- BootManager, SystemManager, SystemState, SystemInfo.
- StorageManager using Preferences namespace `vanterion`.
- EventManager: fixed 8-entry queue, main-loop use only.

### Display
- `DisplayDriver`: hardware abstraction interface.
- `DisplayManager`: attach, initialize, status and guarded drawing.
- `ILI9341Driver`: onboard display driver using ESP32 HSPI and the common ESP32-2432S028 pin profile.
- `ILI9341Driver` controls the onboard backlight on GPIO21.

### Input
- `TouchDriver`: hardware-independent touch interface.
- `XPT2046Driver`: onboard XPT2046 driver on a separate VSPI bus using common GPIO 25/39/32/33/36.
- Main loop logs touch-down coordinates to Serial for calibration. Initial calibration bounds are approximate; no tap actions are connected yet.

### GitHub firmware pipeline
- Added `.github/workflows/firmware-build.yml`: source-code pushes to `main` trigger Arduino CLI compilation for `esp32:esp32:esp32:PartitionScheme=default`.
- On successful compilation, workflow publishes a GitHub Release with `VANTERION_OS.bin` and `manifest.json`; documentation-only changes are ignored.
- Added `firmware/manifest.json` as the update metadata template.
- Device-side GitHub polling, internet Wi-Fi client setup, update notification, and automatic/confirmed OTA installation are NOT implemented yet. The current device starts only a local SoftAP portal; it cannot fetch GitHub Releases until an internet connection mode is added.
- First GitHub Actions run (`47507924949`) failed before compilation because Arduino CLI expected the sketch folder's main file to match the folder name (`own-os.ino`), while the actual sketch is `VANTERION_OS.ino`. The workflow is being corrected to stage the sketch under `.ci/VANTERION_OS/`; the next run must verify actual compilation and Release publication.

### Network and web configuration
- `WebConfigService`: starts a password-protected local Wi-Fi AP with a Basic Auth web portal at `http://192.168.4.1`.
- AP SSID is `VANTERION-SETUP-XXXXXX`; a random 20-character password is stored in Preferences and printed to Serial at boot.
- Web portal provides status, volume slider (0–100%), mute toggle, a user-triggered short test tone, and `.bin` firmware uploads through ESP32 `Update`. Audio settings are persisted through AudioManager.
- OTA requires an OTA-capable partition scheme and has not been tested. The authenticated portal exposes volume (0–100%), mute and a short test tone through AudioManager; physical speaker output has not been tested.

### Audio
- `AudioManager` initializes I2S0 built-in DAC mode and selects DAC2 / GPIO26, which feeds the CYD onboard SC8002B amplifier.
- Volume (0–100%) and mute state are stored in Preferences. `writePcm16()` applies software gain to signed mono PCM16 samples.
- The web portal exposes volume, mute and a short 440 Hz test tone. There is not yet a media decoder/player or an application that supplies general PCM audio; output remains a driver foundation.
- No Arduino compile or physical speaker test has been completed.

### UI
- `Screen`: enter/update/draw/exit lifecycle.
- `ScreenManager`: screen switching and update/render forwarding; stores non-owning pointers.
- `BootScreen`: VANTERION OS logo/version renderer.
- `HomeScreen`: static initial home layout.
- Main sketch initializes the system, starts the display, shows Boot for about 1.8 seconds, then changes to Home.

## Arduino IDE dependencies

Install via Library Manager:
- Adafruit GFX Library
- Adafruit ILI9341

Select an ESP32-WROOM-32-compatible board profile and upload via USB. Serial Monitor: 115200 baud.

## Not implemented / not verified
- GitHub Actions workflow first run failed because the sketch folder and `.ino` filename did not match; workflow fix now stages the sketch in a correctly named folder. Recheck the next run before claiming build/release success.
- ESP32 cannot yet check GitHub for new firmware; internet Wi-Fi client configuration and device-side GitHub OTA updater remain to be implemented.

- No Arduino compile result yet.
- AudioManager source is committed but not compiled or physically tested; no media source currently feeds PCM samples to it.
- No USB flash or physical display test yet.
- Touch controller driver is implemented, but calibration is not physically verified.
- Home screen is static; touch-down coordinates are logged but no touch navigation is connected.
- Wi-Fi AP web configuration and OTA upload source are implemented but not compiled or tested. Wi-Fi client configuration, Bluetooth, SD card and application manager are not implemented.
- Exact PCB revision, flash and PSRAM remain unverified.

## Next steps

2. User installs the two Adafruit libraries and flashes the firmware over USB.
3. Verify the selected partition scheme has OTA app slots; upload OTA only after initial USB flash.
4. If compile fails, use the exact compiler output to fix it.
5. If the screen works, calibrate touch and implement tap navigation.
6. If the screen stays blank or wrong, verify the panel controller/revision before changing pin definitions.
7. Update this handoff and related docs after meaningful changes.

## Resume instructions

Read the latest repository state and this file before continuing:
https://github.com/Vanterion/own-os/blob/main/docs/PROJECT_CONTEXT.md


## Media Center decision (2026-12-05)

User selected **both LittleFS and microSD** for the Media Center.
- LittleFS: small local assets, metadata, thumbnail/cache files, and optional small images.
- microSD: primary bulk photo/video storage.
- NVS/Preferences remains for settings and credentials; it is not media storage.
- Media Center web app will be served through the existing authenticated WebConfigService, reusing its WebServer rather than starting another server.
- Planned API includes storage status, paginated listing, file reads, streamed upload, delete, and mkdir. Video playback is browser-side; ESP32 serves bounded chunks with HTTP Range support for seeking.
- Initial constraints: one concurrent media stream, small fixed transfer buffer, paginated listings, streamed uploads, strict path validation, extension/MIME allowlist, no auto-format on mount failure.
- Exact SD slot pins, flash partition sizes, and board revision must be verified before implementation.
- Design specification: `docs/MEDIA_CENTER.md`.
- **Not implemented or tested:** LittleFS, SD driver, Media API, Range streaming, upload/delete, and Media Center web UI. Existing repository still has Preferences/NVS only.


## Media Center decision update (2026-12-05)

The user changed the storage decision: **Cloudflare R2 is now the primary remote media storage**, replacing microSD as the immediate primary store because microSD is not ready. The architecture must remain ready for microSD later.
- R2 private bucket stores original photos/videos. Cloudflare Worker hosts the Media Center web app and API, uses an R2 binding for object operations, and issues short-lived presigned URLs for direct browser/device transfers.
- Do not make the R2 bucket public. Never put R2 S3 access keys or general Cloudflare API tokens in ESP32 firmware or browser code. Store signing credentials as Worker secrets; device uses a separate revocable device token in NVS.
- Browser uploads and playback go directly to R2 using short-lived URLs, keeping media bytes out of ESP32 RAM and avoiding routing large video through the board. Use multipart uploads for large/resumable files.
- ESP32 will need Wi-Fi STA or AP+STA provisioning and HTTPS/TLS to reach Cloudflare. Current firmware is SoftAP-only, so cloud connectivity is not implemented.
- LittleFS remains a bounded local cache/config store; NVS stores Wi-Fi/device credentials. microSD becomes a future optional storage adapter and sync source without changing the Worker API.
- Full design: `docs/MEDIA_CENTER.md`.
- **Not implemented:** Worker, R2 bucket/binding, CORS, app authentication, device pairing, STA mode, cloud API, LittleFS, SD, Media Center UI. No Cloudflare resources created or device tests performed.
