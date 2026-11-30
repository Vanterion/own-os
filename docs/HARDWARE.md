# Hardware Notes

## Initial target

- ESP32-based 2.8-inch touch display board
- Display resolution: 240×320 pixels
- Intended UI orientation: landscape, 320×240 pixels

## Details awaiting verification

- ESP32 module variant
- TFT controller
- Touch controller
- Display and touch pin assignments
- Available PSRAM and flash size

Do not copy pin assignments from another CYD revision without checking the actual board.

## Design constraints

- Use the existing board; avoid requiring extra hardware unless necessary.
- Keep draw buffers small and measure actual free heap.
- Keep Wi-Fi and Bluetooth disabled unless a feature needs them.
- Treat heatsinking as thermal assistance, not CPU overclocking.
