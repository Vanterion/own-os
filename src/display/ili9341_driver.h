#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_ILI9341.h>
#include "display_driver.h"

// On-board display driver for the common ESP32-2432S028 CYD layout.
// These pins are internal board connections; no external wiring is required.
class ILI9341Driver : public DisplayDriver {
 public:
  ILI9341Driver();

  bool begin() override;
  void setRotation(uint8_t rotation) override;
  uint16_t width() const override;
  uint16_t height() const override;
  void fillScreen(uint16_t color) override;
  void drawText(
    int16_t x,
    int16_t y,
    const char* text,
    uint16_t color,
    uint16_t background,
    uint8_t scale
  ) override;

 private:
  static constexpr int8_t kTftSck = 14;
  static constexpr int8_t kTftMiso = 12;
  static constexpr int8_t kTftMosi = 13;
  static constexpr int8_t kTftCs = 15;
  static constexpr int8_t kTftDc = 2;
  static constexpr int8_t kBacklight = 21;
  static constexpr int8_t kTftReset = -1;  // Board reset is tied to ESP32 EN.

  SPIClass spi_;
  Adafruit_ILI9341 tft_;
};
