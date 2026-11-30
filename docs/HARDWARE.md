# Hardware Notes

## Initial target

- ESP32-based 2.8-inch touch display development board
- Display resolution: 240×320 pixels
- Intended UI orientation: landscape, 320×240 pixels
- User-provided product listing description: "ESP32 Arduino LVGL WiFi & Bluetooth development board, 2.8-inch 240×320 TFT LCD with touch"

## Identification status

The product title confirms only the broad category and screen size. It does **not** uniquely identify the board revision or its display/touch controllers. Treat it as a CYD-style ESP32 2.8-inch touch board candidate, not a verified ESP32-2432S028R.

## Details awaiting verification

- Exact product URL, manufacturer/model and PCB revision
- ESP32 module variant
- TFT controller
- Touch controller
- Display and touch pin assignments
- Available PSRAM and flash size

Do not copy pin assignments or controller settings from another visually similar board. Before enabling LVGL or selecting a display library, inspect the front and back PCB markings or the exact product specification.

## Design constraints

- Use the existing board; avoid requiring extra hardware unless necessary.
- Keep draw buffers small and measure actual free heap.
- Keep Wi-Fi and Bluetooth disabled unless a feature needs them.
- Treat heatsinking as thermal assistance, not CPU overclocking.
