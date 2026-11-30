# VANTERION OS

An experimental lightweight operating-system-style interface for ESP32 devices.

> Repository: `own-os` · System name: **VANTERION OS**

## Project status

**Early development — repository foundation.** Hardware-specific display and touch drivers are not finalized. Features will be marked as tested only after compilation and verification on the target board.

## Goals

- Lightweight interface for ESP32 memory constraints
- Modular system core and hardware drivers
- Touch-friendly landscape interface targeting 320×240
- Simple app lifecycle and system navigation
- Clear documentation and reproducible builds

## Planned components

| Component | Purpose | Status |
|---|---|---|
| Core system | Startup and system lifecycle | Planned |
| Memory monitor | Heap and runtime diagnostics | Planned |
| Storage manager | Persistent settings | Planned |
| Event manager | System input and events | Planned |
| Display driver | TFT initialization and drawing | Awaiting hardware verification |
| Touch driver | Touch input | Awaiting hardware verification |
| User interface | Boot, lock and home screens | Planned |
| App manager | Launch and switch apps | Planned |

## Initial hardware target

ESP32-based 2.8-inch 240×320 touch display board, intended to run in landscape orientation (320×240).

The exact board revision, TFT controller, touch controller and pin mapping must be verified before selecting a hardware profile.

## Development environment

The project is intended for the Arduino ESP32 ecosystem. Exact board package and library versions will be documented after hardware verification.

## Repository layout

```text
own-os/
├── docs/
│   ├── HARDWARE.md
│   └── ROADMAP.md
├── src/
│   ├── system/
│   ├── drivers/
│   ├── ui/
│   └── apps/
├── .gitignore
└── README.md
```

## Development principles

- Keep memory use predictable.
- Avoid unnecessary background tasks and dynamic allocations.
- Separate hardware-specific code from the system core.
- Prefer small, reviewable changes.
- Never claim a feature works until it has been tested.

## License

No license has been selected yet. All rights remain with the repository owner unless a license is added.
