# Hardware Notes

## Initial target

- ESP32-based 2.8-inch touch display development board
- Display resolution: 240×320 pixels
- Intended UI orientation: landscape, 320×240 pixels
- User-provided listing title: "ESP32 Arduino LVGL WiFi & Bluetooth development board, 2.8-inch 240×320 TFT LCD with touch"
- User-provided Shopee short link: https://th.shp.ee/3TP5GY4y

## Identification status

The provided short link could not be opened directly during verification. A web search surfaced a Shopee listing with the same product title, but the available listing text still does not establish the exact board revision or the TFT/touch controller. Treat this as an ESP32 2.8-inch touch-board candidate, not a verified ESP32-2432S028R.

## Details awaiting verification

- Exact product page and selected variant
- Manufacturer/model and PCB revision
- ESP32 module variant
- TFT controller
- Touch controller
- Display and touch pin assignments
- Available PSRAM and flash size

Do not copy pin assignments or controller settings from another visually similar board. Before enabling LVGL or selecting a display library, inspect the front and back PCB markings or obtain the exact product specification.

## Design constraints

- Use the existing board; avoid requiring extra hardware unless necessary.
- Keep draw buffers small and measure actual free heap.
- Keep Wi-Fi and Bluetooth disabled unless a feature needs them.
- Treat heatsinking as thermal assistance, not CPU overclocking.
