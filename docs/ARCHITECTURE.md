# Architecture

## System layers

1. **System core** — startup, lifecycle state, events, storage and runtime information.
2. **Hardware abstraction** — display, touch, SD and connectivity services, selected for the verified board revision.
3. **User interface** — display rendering, navigation and screen state.
4. **Applications** — small modules managed by the system.

The system core and UI must not depend on specific TFT/touch GPIO assignments. Hardware drivers are separate modules.

## Current core modules

- `BootManager`: records startup time and reports basic boot readiness.
- `SystemManager`: owns startup/update lifecycle, state, error status, event processing and runtime diagnostics.
- `SystemState`: `Starting`, `Ready`, `Degraded`, `Error`, `Stopped`.
- `SystemInfo`: system name/version/platform, uptime, free/minimum heap, CPU frequency and core count.
- `EventManager`: fixed-size queue with eight slots; main-loop use only.
- `StorageManager`: ESP32 Preferences namespace `vanterion`; bool, uint32 and String accessors.
- `DisplayDriver`: hardware-driver interface for initialization, rotation, dimensions, fill and text drawing.
- `DisplayManager`: attaches a driver and exposes a small status-checked display API.
- `Screen`: common UI screen lifecycle (`onEnter`, `onUpdate`, `onDraw`, `onExit`).
- `ScreenManager`: switches between screens and forwards update/render calls. It stores non-owning pointers; the application must keep each screen object alive while it is active.
- `BootScreen`: minimal VANTERION OS title/version screen.
- `HomeScreen`: static first home layout; it is not yet interactive.

## Display and screen flow

1. A board-specific class implements `DisplayDriver`.
2. The application attaches that driver to `DisplayManager`.
3. `DisplayManager::begin(rotation)` initializes the driver and sets orientation.
4. The application constructs screen objects whose lifetime covers their use.
5. `ScreenManager::setScreen(screen)` calls the previous screen's `onExit`, then the new screen's `onEnter` and first render.
6. The main loop calls `ScreenManager::update()`; call `render()` when a redraw is needed.

The interface does not select pins or initialize SPI itself. A concrete ILI9341 driver must be added only after the exact board wiring is verified. The screen manager and screens are not yet connected to the sketch.

## Startup behavior

1. Arduino starts Serial at 115200 baud.
2. System manager prints the VANTERION OS banner and development version.
3. Boot manager marks basic startup complete.
4. Storage manager opens Preferences.
5. If storage opens, system state becomes `Ready`; if not, it becomes `Degraded`.
6. Runtime information is printed immediately and every five seconds.

## Hardware and memory constraints

- ILI9341 TFT controller is identified from the user's product specification.
- Exact board revision, touch controller and GPIO mapping remain unverified.
- Do not infer touch controller or GPIO pins from ILI9341.
- Keep LVGL draw buffers small if LVGL is introduced; measure actual heap usage.
- The event queue is fixed-size to avoid dynamic allocation.

## Validation status

The display abstraction, screen lifecycle and static screen renderers are committed but have not been compiled or tested on hardware. No concrete ILI9341 driver is connected. Do not label the display as operational.
