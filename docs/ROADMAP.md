# Development Roadmap

Items are marked complete when implemented in source; hardware verification is tracked separately.

## Phase 0 — Repository foundation
- [x] Repository identity, documentation and MIT License

## Phase 1 — Hardware profile
- [x] Record ESP32-2432S028 board family and ILI9341 display profile
- [x] Add onboard TFT and common touch/SD pin profiles
- [ ] Verify exact PCB/display/touch revision on the physical board
- [ ] Verify touch IRQ electrical behavior and coordinate orientation
- [ ] Confirm flash and PSRAM capacity

## Phase 2 — System core
- [x] Boot manager, lifecycle states, diagnostics and event queue
- [x] Persistent Preferences storage
- [ ] Test persistent storage on board

## Phase 3 — Display and hardware
- [x] Display abstraction, manager and ILI9341 driver
- [x] XPT2046 touch input driver with configurable calibration
- [x] Existing microSD media storage and streaming service
- [ ] Verify display, touch calibration and microSD on board

## Phase 4 — User interface and applications
- [x] Screen lifecycle and touch dispatch
- [x] Boot-to-Home transition and touch app launcher
- [x] ApplicationManager registration and navigation
- [x] Calculator app
- [x] Settings app: persistent audio mute and volume
- [x] File Manager: read-only first-five media listing
- [x] Four-point touch calibration wizard and persistent min/max values
- [ ] Add axis swap/inversion auto-detection and touch gesture support
- [ ] File preview, select, rename and delete UI
- [ ] Clock, timer and notes apps

## Phase 5 — Connectivity and device management
- [x] Local Wi-Fi setup portal and device status endpoint
- [x] AudioManager, mute, volume and test tone
- [x] Authenticated firmware upload endpoint
- [ ] Verify Wi-Fi client and OTA update on hardware
- [ ] Add media decoder/audio source
- [ ] Verify speaker output and microSD streaming on hardware

## Phase 6 — GitHub firmware updates
- [x] GitHub Actions firmware build and release workflow
- [ ] Verify current pull-request build and release assets
- [ ] Add GitHub Release version checker and update notification
- [ ] Add user-confirmed OTA install and rollback-safe checks

## Quality gates
- Compile using the selected ESP32 board profile and documented libraries.
- Verify display/touch behavior on the exact physical board.
- Measure free heap while switching apps and browsing media.
- Keep source implementation and physical verification statuses separate.
