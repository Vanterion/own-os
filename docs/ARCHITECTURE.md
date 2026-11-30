# Architecture

## System layers

1. **System core** — startup, lifecycle state, events, storage and runtime information.
2. **Hardware abstraction** — display, touch, SD and connectivity services, selected for the verified board revision.
3. **User interface** — display rendering, navigation and screen state.
4. **Applications** — small modules managed by the system.

The system core must not depend on specific TFT/touch GPIO assignments. Hardware drivers are separate modules.

## Current core modules

- `BootManager`: records startup time and reports basic boot readiness.
- `SystemManager`: owns startup/update lifecycle, state, error status, event processing and runtime diagnostics.
- `SystemState`: `Starting`, `Ready`, `Degraded`, `Error`, `Stopped`.
- `SystemError`: currently includes `None` and `StorageUnavailable`.
- `SystemInfo`: reports system name/version/platform, uptime, free/minimum heap, CPU frequency and core count.
- `EventManager`: fixed-size queue with eight slots. Main-loop use only; not safe for concurrent posting from multiple FreeRTOS tasks.
- `StorageManager`: ESP32 Preferences namespace `vanterion`; bool, uint32 and String accessors. Writes are verified by reading the stored value back.

## Startup behavior

1. Arduino starts Serial at 115200 baud.
2. System manager prints the VANTERION OS banner and development version.
3. Boot manager marks basic startup complete.
4. Storage manager opens Preferences.
5. If storage opens, system state becomes `Ready`; if not, it becomes `Degraded` and records `StorageUnavailable`.
6. Runtime information is printed immediately and every five seconds.

A degraded startup still allows the main loop and non-storage services to run. The `begin()` return value is false unless the system reaches `Ready`.

## Hardware and memory constraints

- ILI9341 TFT controller is identified from the user's product specification.
- Exact board revision, touch controller and GPIO mapping remain unverified.
- Do not initialize the TFT or touch hardware until the pin map and controller interfaces are confirmed.
- Keep LVGL buffers small and measure actual heap usage.
- The event queue is intentionally fixed-size to avoid dynamic allocation.

## Validation status

Core code is committed but has not yet been compiled against a confirmed ESP32 board profile or tested on physical hardware. Do not label it production-ready.
