# Architecture

## System layers

1. **System core** — startup, lifecycle state, events, persistent settings and runtime information.
2. **Hardware abstraction** — ILI9341 display, XPT2046 touch input, audio output and microSD media services.
3. **User interface** — screen lifecycle, touch dispatch, navigation and app registration.
4. **Applications** — Calculator, Settings, File Manager and Touch Calibration.

## Current modules

- `SystemManager`: startup/update lifecycle, state, event processing and runtime diagnostics.
- `StorageManager`: persistent ESP32 Preferences namespace `vanterion`.
- `AudioManager`: mono PCM16 output through internal DAC2 / GPIO26 to the CYD onboard amplifier; persistent mute and volume.
- `DisplayDriver` / `DisplayManager`: hardware-independent drawing interface and guarded display access.
- `ILI9341Driver`: TFT driver for the common ESP32-2432S028 profile.
- `TouchDriver`: touch input abstraction with screen and raw coordinates.
- `XPT2046Driver`: software-SPI XPT2046 input on GPIO25/32/39/33, with configurable raw calibration bounds.
- `ScreenManager`: screen lifecycle, touch dispatch and redraw.
- `ApplicationManager`: app registration, launch and return-to-home routing.
- `HomeScreen`: touch-launchable app grid.
- `CalculatorScreen`: basic arithmetic, decimal, percent, clear, delete and divide-by-zero handling.
- `SettingsScreen`: persistent audio enable/volume controls and setup AP name display.
- `FileManagerScreen`: read-only listing of up to five image/video files from the existing local microSD media store.
- `TouchCalibrationScreen`: four-point raw touch sampling and persistent min/max calibration.
- `WebConfigService`: AP+STA setup portal, authenticated device/audio status, firmware update and streamed local media transfer.
- `SDMediaStorage`: microSD mount/retry, safe media paths, streamed writes/reads, status, paginated listing and deletion endpoints.

## Startup and input flow

1. Start Serial and initialize the system core/Preferences.
2. Initialize audio and the existing Wi-Fi setup portal.
3. Attach the ILI9341 display and enable the built-in backlight.
4. Initialize XPT2046 input and load saved calibration values.
5. Render Boot, then Home.
6. Register applications with `ApplicationManager`.
7. Debounce touch-down events, dispatch to the active screen, then route app launch/back requests.
8. Save calibration values in Preferences after the four-point wizard completes.

The current calibration wizard determines raw X/Y minimum and maximum values. It does not yet auto-detect swapped axes or invert direction; exact orientation must be confirmed on the user's physical board.

## Audio data path

1. An audio source supplies signed mono PCM16 samples to `AudioManager::writePcm16`.
2. AudioManager applies saved gain or mute.
3. Samples are converted to the ESP32 internal DAC format.
4. I2S0 DAC2 / GPIO26 feeds the onboard amplifier.

No media decoder or application-level audio source is implemented yet; the output path remains a driver foundation.

## Hardware assumptions

- Board family: ESP32-2432S028 CYD; exact PCB revision not confirmed.
- TFT: ILI9341 according to the supplied product listing.
- Display SPI: HSPI, SCK 14, MISO 12, MOSI 13, CS 15, DC 2.
- Backlight: GPIO21.
- Touch: XPT2046 on software SPI GPIO25/32/39/33, IRQ GPIO36.
- microSD: common VSPI mapping CS 5, SCK 18, MISO 19, MOSI 23.
- TFT reset: tied to board EN on the documented profile.

GPIO36 is input-only and has no internal pull-up on the classic ESP32. The board's IRQ electrical behavior must be checked on the exact revision. The touch driver currently expects active-low IRQ.

## Web configuration and local media

The device starts a setup AP named `VANTERION-SETUP-XXXXXX` and serves the local portal at `http://192.168.4.1`. The portal password is generated and persisted by the existing service. Firmware upload is authenticated and uses the ESP32 Update API.

Local media transfer uses the existing `WebConfigService` and `SDMediaStorage`; uploads are streamed to microSD rather than buffered in RAM. Storage paths are `/VANTERION/MEDIA/IMAGES` and `/VANTERION/MEDIA/VIDEOS`. The on-device File Manager currently displays the first five media filenames only; file preview, selection, rename and deletion UI are not implemented.

## Validation status

The repository has a GitHub Actions firmware build workflow. The new application suite must pass its pull-request build before merge. Even after a successful compile, physical validation is still required for touch IRQ, four-point calibration, display orientation, sound output, Wi-Fi portal and microSD access. Do not describe hardware as verified until tested on the actual board.
