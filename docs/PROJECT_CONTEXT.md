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
- XPT2046 touch map used by the current driver: CLK 25, MOSI 32, MISO 39, CS 33, IRQ 36. The current driver uses software SPI so hardware VSPI is free for the SD slot. Initial calibration bounds are approximate and need physical verification.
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
- First GitHub Actions run (`47507924949`) failed before compilation because Arduino CLI expected the sketch folder's main file to match the folder name (`own-os.ino`), while the actual sketch is `VANTERION_OS.ino`. The workflow was corrected to stage the sketch under `.ci/VANTERION_OS/`; subsequent builds have compiled and published successfully.

### Network and web configuration
- `WebConfigService`: starts a password-protected local Wi-Fi AP plus optional STA connection with a Basic Auth web portal at `http://192.168.4.1`.
- AP SSID is `VANTERION-SETUP-XXXXXX`; a random 20-character password is stored in Preferences and printed to Serial at boot.
- Web portal provides status, volume slider (0–100%), mute toggle, a user-triggered short test tone, and `.bin` firmware uploads through ESP32 `Update`. Audio settings are persisted through AudioManager.
- OTA requires an OTA-capable partition scheme and has not been tested. The authenticated portal exposes volume (0–100%), mute and a short test tone through AudioManager; physical speaker output has not been tested.

### Audio
- `AudioManager` initializes I2S0 built-in DAC mode and selects DAC2 / GPIO26, which feeds the CYD onboard SC8002B amplifier.
- Volume (0–100%) and mute state are stored in Preferences. `writePcm16()` applies software gain to signed mono PCM16 samples.
- The web portal exposes volume, mute and a short 440 Hz test tone. There is not yet a media decoder/player or an application that supplies general PCM audio; output remains a driver foundation.
- Audio code has passed GitHub Actions compilation; physical speaker output has not been tested.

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
- The initial GitHub Actions run failed because the sketch folder and `.ino` filename did not match. This was fixed by staging under `.ci/VANTERION_OS/`; later builds succeeded.
- ESP32 cannot yet check GitHub for new firmware; internet Wi-Fi client configuration and device-side GitHub OTA updater remain to be implemented.

- GitHub Actions compilation is now passing; no USB flash or physical-board test has been completed.
- AudioManager source is committed but not compiled or physically tested; no media source currently feeds PCM samples to it.
- No USB flash or physical display test yet.
- Touch controller driver is implemented, but calibration is not physically verified.
- Home screen is static; touch-down coordinates are logged but no touch navigation is connected.
- Wi-Fi AP+STA web configuration and OTA upload source are implemented. Local microSD media transfer is implemented in source but its latest hardening changes still need compilation and physical testing. Bluetooth and application manager are not implemented.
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


## Current Media Transfer decision (2026-12-05)

The current direction supersedes the earlier LittleFS + microSD and Cloudflare R2 Media Center proposals. User wants a simple local upload flow: iPhone Personal Hotspot -> ESP32 web portal -> onboard microSD. No Cloudflare R2, Worker, remote gallery, or second ESP32 board is part of this feature.

### Implementation added to source (not yet verified)
- New `src/storage/sd_media_storage.h/.cpp`: microSD mount, directories, filename sanitization, image/video extension allowlist, chunked writes, file listing, delete, storage status.
- Existing `WebConfigService` remains the only HTTP server. Added Wi-Fi AP+STA mode, NVS-saved SSID/password form, mDNS hostname `vanterion.local`, media status/list/upload/delete endpoints, and a browser upload progress UI.
- Uploads write each WebServer multipart chunk directly to microSD. No full media file is buffered in RAM. Incomplete files are removed on abort/write failure. One upload at a time.
- Storage folders: `/VANTERION/MEDIA/IMAGES` and `/VANTERION/MEDIA/VIDEOS`.
- Allowed extensions: JPG/JPEG, PNG, BMP, GIF, MP4, MOV, M4V. Uploading/storing a video does not mean the ESP32 can decode/play it.
- Common CYD SD pins: CS 5, SCK 18, MISO 19, MOSI 23. Touch driver was changed from hardware VSPI to bit-banged SPI to leave VSPI available for SD. Verify exact PCB revision before hardware use.
- Wi-Fi portal starts AP+STA. User configures the iPhone hotspot SSID/password through the authenticated setup portal, then enables the hotspot. ESP32 Wi-Fi is 2.4 GHz only. mDNS is attempted; Serial prints the STA IP as fallback.

### Not yet verified
- The hardened Media Transfer source compiled successfully in Actions run `47511902899`; physical microSD and iPhone tests remain outstanding.
- No physical microSD mount/read/write test.
- No sustained or large video upload test.
- No confirmation that iPhone Personal Hotspot routes Safari requests to the ESP32 STA address or resolves `vanterion.local` on the user's iPhone.
- No physical verification of SD pins/PCB revision or touch calibration after the software-SPI change.
- Do not claim build success or hardware operation until logs/tests confirm it.

See `docs/MEDIA_TRANSFER.md` for the current design. The older `docs/MEDIA_CENTER.md` is now a superseded note.


## Latest stability and media-transfer hardening (2026-12-05)

Current source commit: `76ffbd95cabe89757452536e47fdad712d0c3e33`.

Changes committed:
- Reduced SD SPI clock to 4 MHz for broader card compatibility.
- Added SD reinitialization and periodic retry when the card is absent/unavailable.
- Added strict media-path validation for reads and deletes, including matching image/video directories to the extension.
- Added paginated file listing (40 items maximum per response).
- Added authenticated streamed file open/download with single-range HTTP support for browser video seeking.
- Added browser upload cancellation and periodic device status refresh, including numeric STA IP display.
- Added STA connection transition handling to avoid attempting mDNS startup on every main-loop iteration.
- Disabled Wi-Fi modem sleep while the transfer portal is active to favor sustained transfer stability.

Build history and fixes:
- Baseline commit `01de4e8` compiled and published successfully in Actions run `47510268521`.
- First hardening attempts exposed source-generation mistakes: literal newline escapes in the web service header and invalid JSON string escaping in the paginated-list handler. These were corrected in later commits.
- Latest build for commit `76ffbd9` is Actions run `47511428650`; check its result before using the firmware package.

Still not verified:
- No physical microSD mount/read/write test.
- No sustained large-video upload or HTTP Range seeking test.
- No iPhone Personal Hotspot routing/mDNS test.
- No physical verification of SD pin mapping, touch response, or calibration.
- No software change can remove physical ESP32 RAM, SD speed, Wi-Fi throughput, card format, or board-revision constraints.


### Additional power-loss protection (follow-up after 76ffbd9)
- Uploads now write to a sibling `.part` temporary file rather than exposing the final filename during transfer.
- On successful flush, the temporary file is renamed to the final media path.
- Aborted uploads remove the temporary file when the card is available.
- At mount, stale `.part` files from power loss or card removal are cleaned from the two media folders.
- This follow-up is committed separately and requires its own fresh compile before release.


### Firmware release provenance fix
- Found that `gh release create` without an explicit target can attach a release tag to the branch HEAD if a newer commit lands while an older workflow is still running.
- Updated `.github/workflows/firmware-build.yml` to pass `--target "$GITHUB_SHA"`, so each release tag points to the exact source commit used by that build.
- The change itself needs a new workflow run to verify.


### Current verified build state (2026-12-05)
- Commit `16b410e` (atomic temporary-file uploads and cleanup) compiled and published successfully in Actions run `47511744156`.
- Commit `4d3240f` (version metadata alignment and removal of the unsupported battery threshold) compiled and published successfully in Actions run `47511902899`.
- Commit `58120d2` pins release tags to the exact source commit with `gh release create --target "$GITHUB_SHA"`. Actions run `47512026682` completed successfully, and tag `build-10` was verified to point to commit `58120d270be81507268f4c3bec2dcdf257080039`.
- Earlier failed hardening builds were caused by literal newline escapes in a header and over-escaped JSON string literals; both were corrected, and later compilation passed.
- Build success confirms compilation/package/release workflow only. It does not confirm operation on the physical CYD, SD card, iPhone hotspot, touch panel, or speaker.
