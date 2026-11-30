# Architecture

## Current foundation

The initial firmware foundation contains a small Arduino entry point and a set of focused system services.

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

## Core services added

- **BootManager:** prints startup progress and exposes a basic ready flag.
- **StorageManager:** wraps the ESP32 Preferences API in the `vanterion` namespace. It currently supports boolean and unsigned 32-bit values.
- **EventManager:** fixed-size queue with eight slots; intended for use from the main loop. It is not a thread-safe cross-task queue.
- **SystemManager:** initializes the services, processes queued events and prints runtime diagnostics.

These services are an initial foundation, not a complete operating system. Error recovery, schema/version migration, event types and hardware integration remain future work.
