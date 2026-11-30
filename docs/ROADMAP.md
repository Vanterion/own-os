# Development Roadmap

Items are not considered complete until implemented and verified.

## Phase 0 — Repository foundation
- [x] Establish repository identity and VANTERION OS name
- [x] Add project documentation
- [x] Add MIT License

## Phase 1 — Hardware verification
- [x] Identify TFT controller from listing: ILI9341
- [ ] Identify exact ESP32 board model and revision
- [ ] Confirm touch controller and interface
- [ ] Record verified GPIO / SPI / backlight / SD pin mapping
- [ ] Confirm flash and PSRAM capacity
- [ ] Confirm Arduino-ESP32 core and library versions

## Phase 2 — System core
- [x] Basic boot manager
- [x] System lifecycle states
- [x] Degraded startup and storage error reporting
- [x] Runtime information (uptime, heap, CPU frequency/core count)
- [x] Preferences storage (bool, uint32, String)
- [x] Fixed-size event queue (8 entries; main-loop use only)
- [ ] Compile core against ESP32 Arduino core
- [ ] Test persistent storage and runtime diagnostics on board
- [ ] Add event identifiers and dispatch handlers

## Phase 3 — Hardware layer
- [ ] ILI9341 display abstraction and driver
- [ ] Touch controller identification and driver
- [ ] Input abstraction
- [ ] TF card storage driver

## Phase 4 — User interface
- [ ] Boot screen
- [ ] Home screen
- [ ] Navigation and quick settings
- [ ] Settings interface

## Phase 5 — Applications
- [ ] App lifecycle manager
- [ ] Calculator
- [ ] Clock and timer
- [ ] Notes

## Quality gates
- Compile against the documented board profile.
- Verify display/touch behavior on physical hardware.
- Measure free heap and minimum free heap during UI use.
- Clearly label untested features.
