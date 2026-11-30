# Architecture

## System layers

1. **System core** — startup, lifecycle state, events, storage and runtime information.
2. **Hardware abstraction** — board-specific display and future touch/SD/connectivity services.
3. **User interface** — screen lifecycle, rendering and navigation.
4. **Applications** — small modules managed by the system.

## Current modules

- `SystemManager`: startup/update lifecycle, state, event processing and diagnostics.
- `StorageManager`: ESP32 Preferences namespace `vanterion`.
- `EventManager`: fixed-size queue with eight slots; main-loop use only.
- `DisplayDriver`: hardware-driver interface.
- `ILI9341Driver`: concrete onboard TFT driver for the common ESP32-2432S028 CYD mapping.
- `DisplayManager`: driver attachment, initialization, status and guarded drawing.
- `Screen`: UI lifecycle (`onEnter`, `onUpdate`, `onDraw`, `onExit`).
- `ScreenManager`: switches screens and forwards update/render calls; screen objects remain owned by the application.
- `BootScreen` and `HomeScreen`: startup and static home renderers.

## Startup flow

1. Start Serial at 115200 baud.
2. Initialize system core and Preferences storage.
3. Attach and initialize the onboard ILI9341 display driver.
4. Enable the built-in backlight.
5. Render the Boot screen.
6. After approximately 1.8 seconds, switch to Home.
7. Continue system and screen updates in the main loop.

The current display driver uses the board's internal PCB connections. No external wiring is required. The driver targets the ILI9341 controller specified by the user's product listing.

## Hardware assumptions

- Board family: ESP32-2432S028 (CYD), previously identified by the user.
- TFT: ILI9341 according to the supplied listing.
- Display SPI: HSPI, SCK 14, MISO 12, MOSI 13, CS 15, DC 2.
- Backlight: GPIO21.
- TFT reset: tied to board EN; driver passes -1 for a separate reset pin.
- Common XPT2046 touch mapping is documented in HARDWARE.md but not yet used.

ESP32-2432S028 boards may have display-controller variants. If the physical panel does not match ILI9341, the driver must be adjusted to the actual board revision.

## Validation status

The concrete driver and startup integration are source-code implementations only. No Arduino build, USB flash, or physical display test has yet been completed. Do not describe the display as verified working until the user tests it or build/hardware logs confirm it.
