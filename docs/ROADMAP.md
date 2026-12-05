# Development Roadmap

Items are marked complete when implemented in source; hardware verification is tracked separately.

## Phase 0 — Repository foundation
- [x] Establish repository identity and VANTERION OS name
- [x] Add project documentation
- [x] Add MIT License

## Phase 1 — Hardware profile
- [x] Record user-identified ESP32-2432S028 board family
- [x] Record ILI9341 controller from the user's product listing
- [x] Add common onboard TFT pin profile
- [ ] Verify exact PCB/display revision on the physical board
- [ ] Verify touch controller and calibration
- [ ] Confirm flash and PSRAM capacity

## Phase 2 — System core
- [x] Boot manager and lifecycle states
- [x] Error reporting and runtime diagnostics
- [x] Preferences storage
- [x] Fixed-size event queue
- [ ] Compile against ESP32 Arduino core
- [ ] Test persistent storage on board

## Phase 3 — Display and hardware
- [x] Hardware-independent display interface
- [x] Display manager
- [x] Concrete ILI9341 driver for onboard TFT
- [x] Built-in backlight control
- [ ] Compile and verify display output over USB flash
- [x] XPT2046 touch driver and input abstraction (initial calibration)
- [ ] Verify touch coordinates and calibration on board
- [ ] TF card storage driver

## Phase 4 — User interface
- [x] Screen lifecycle and ScreenManager
- [x] Boot screen
- [x] Static Home screen
- [x] Boot-to-Home transition
- [ ] Touch navigation and tap handling
- [ ] Interactive Applications and Settings pages

## Phase 5 — Connectivity and device management
- [x] Local Wi-Fi setup access point and password-protected web portal (source implemented)
- [x] Device status endpoint
- [x] Add AudioManager using onboard I2S DAC2 / GPIO26
- [x] Add PCM16 software volume scaling and mute
- [x] Persist audio volume (0–100%) and enabled state
- [x] Add web portal volume slider and mute control
- [x] Add a short, user-triggered speaker test tone
- [x] Authenticated `.bin` firmware upload endpoint using ESP32 Update API
- [ ] Confirm OTA partition table and test firmware update on hardware
- [ ] Add a media/audio source that feeds PCM16 samples to AudioManager
- [ ] Verify output, mute and volume levels on the physical 3 W speaker
- [ ] Add Wi-Fi client/network configuration

## Phase 6 — GitHub firmware updates
- [x] Add GitHub Actions firmware build on source commits to `main`
- [x] Publish successful firmware builds as GitHub Releases with binary and manifest
- [ ] Verify first automated build and release assets
- [ ] Add internet Wi-Fi client configuration to the ESP32
- [ ] Add GitHub Release version checker and update notification
- [ ] Add user-confirmed OTA download/install with rollback-safe partition checks

## Phase 7 — Applications
- [ ] App lifecycle manager
- [ ] Calculator
- [ ] Clock and timer
- [ ] Notes

## Quality gates
- Compile using the selected ESP32 board profile and documented library versions.
- Verify display/touch behavior on physical hardware.
- Measure free heap during UI use.
- Clearly label untested features.
