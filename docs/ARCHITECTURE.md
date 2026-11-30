# Architecture

## Current foundation

The first firmware commit intentionally contains only a small system entry point and a system manager.

- `VANTERION_OS.ino`: Arduino entry point; delegates startup and loop work.
- `src/system/system_manager.h/.cpp`: owns the basic system lifecycle and periodic runtime diagnostics.

## Planned layers

1. **System core** — startup, lifecycle, events and shared services.
2. **Hardware abstraction** — display, touch and input drivers selected for the verified board revision.
3. **User interface** — rendering, navigation and screen state.
4. **Applications** — small independent apps managed by the system.

## Constraints

The core must not assume a specific TFT/touch controller or GPIO mapping. Hardware drivers will be added only after the exact board revision and controller details are confirmed.

## Current limitations

The current sketch prints status to Serial only. It does not initialize a display, touch controller, Wi-Fi or Bluetooth. Physical-board compilation and testing are still pending.
