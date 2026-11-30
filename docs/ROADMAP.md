# Development Roadmap

Items are not considered complete until implemented and verified.

## Phase 0 — Repository foundation
- [x] Establish repository identity: `own-os`; system name: `VANTERION OS`
- [x] Add project overview and development principles
- [x] Add hardware notes and roadmap
- [x] Choose and document the MIT License

## Phase 1 — Hardware verification
- [ ] Identify exact ESP32 board model and revision
- [ ] Confirm TFT controller and connection
- [ ] Confirm touch controller and connection
- [ ] Record verified pin mapping and board profile
- [ ] Confirm Arduino-ESP32 core and library versions

## Phase 2 — Core system
- [x] Basic boot manager (startup logging only)
- [x] Add initial system-manager skeleton (Serial diagnostics only; hardware testing pending)
- [ ] Expand memory and runtime monitor
- [x] Preferences-backed storage manager (basic bool/uint accessors)
- [x] Fixed-size event queue (8 entries; main-loop use only)

## Phase 3 — Hardware layer
- [ ] Display driver
- [ ] Touch driver
- [ ] Input abstraction

## Phase 4 — User interface
- [ ] Boot screen
- [ ] Lock screen
- [ ] Home screen
- [ ] Navigation and quick settings

## Phase 5 — Applications
- [ ] App lifecycle manager
- [ ] Calculator
- [ ] Clock and timer
- [ ] Notes
- [ ] Settings

## Quality gates
- Compile against the documented board profile.
- Verify startup and touch/display behavior on the physical board.
- Record free heap and minimum free heap during UI use.
- Clearly label untested features.
