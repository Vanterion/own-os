# Hardware Notes

## Target board

- ESP32 Wi-Fi + Bluetooth development board with 2.8-inch TFT touch display
- User-provided Shopee short link: https://th.shp.ee/3TP5GY4y
- User-provided product title: "ESP32 Arduino LVGL WiFi & Bluetooth development board, 2.8-inch 240×320 TFT LCD with touch"

## Display specifications (from the user's pasted listing)

- Screen size: 2.8 inches
- Display type: TFT
- TFT driver/controller: ILI9341
- Resolution stated in the detailed specification: 320×240
- Earlier product title stated 240×320; treat this as the same pixel matrix with orientation-dependent wording until verified on-device.
- Visible area: 43.2 × 57.6 mm (as listed)
- Color: 65K / 16-bit RGB (from the earlier listing text)
- Viewing angle: greater than 60° (as listed)
- Operating temperature: -20 to 70 °C (as listed)
- Display operating voltage: 5 V (as listed)
- Display current consumption: 115 mA (as listed; confirm whether this is panel-only or the complete board)

## ESP32 and connectivity specifications (from the user's pasted listing)

- ESP32 dual-core 32-bit processor
- Clock speed up to 240 MHz
- Listing claims up to 600 DMIPS
- Internal SRAM: 520 KB
- Wi-Fi: 802.11 b/g/n, 2.412–2.484 GHz
- Bluetooth: 4.2 BR/EDR and BLE
- PCB onboard antenna, listed gain 2 dBi
- Serial default: 115200 bps
- Listing mentions UART, SPI, SDIO, I2C, IR, ADC, DAC and PWM interfaces
- Listing text says "I/O: 22"; interpret as a seller-stated I/O count only, not a verified usable pin map.
- TF card slot is mentioned in the product details.
- SmartConfig / AirKiss provisioning is mentioned.

## Identification status

The ILI9341 display controller is now identified from the detailed product specification supplied by the user. This is enough to plan an ILI9341-compatible display driver, but it does not establish the exact board revision or GPIO wiring.

## Still unverified

- Exact ESP32 module / chip variant and board revision
- Touch controller model and interface
- TFT SPI pin assignments, control pins and backlight pin
- Touch pin assignments / interrupt behavior
- TF/SD interface pin assignments and whether it shares the SPI bus
- Actual flash and PSRAM capacity
- Whether 5 V and 115 mA describe the whole board or only the display module
- Whether all 22 claimed I/O pins are exposed and usable

Do not infer a touch controller or GPIO map from the ILI9341 part number. Do not assume ESP32 GPIO pins tolerate 5 V: treat ESP32 GPIO as 3.3 V logic unless the exact board documentation proves otherwise. Before connecting external signals, verify voltage levels and the board pinout.

## Design constraints

- Intended UI orientation: landscape, 320×240.
- Use the existing board; avoid requiring extra hardware unless necessary.
- Keep LVGL draw buffers small and measure actual free heap.
- Keep Wi-Fi and Bluetooth disabled unless a feature needs them.
- Firmware has not yet been compiled or tested on the physical board.
