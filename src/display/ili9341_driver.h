#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_ILI9341.h>
#include "display_driver.h"

class ILI9341Driver : public DisplayDriver {
 public:
  ILI9341Driver();
  bool begin() override;
  void setRotation(uint8_t rotation) override;
  uint16_t width() const override;
  uint16_t height() const override;
  void fillScreen(uint16_t color) override;
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override;
  void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override;
  void drawText(int16_t x, int16_t y, const char* text, uint16_t color,
                uint16_t background, uint8_t scale) override;
 private:
  static constexpr int8_t kTftSck = 14, kTftMiso = 12, kTftMosi = 13;
  static constexpr int8_t kTftCs = 15, kTftDc = 2, kBacklight = 21, kTftReset = -1;
  SPIClass spi_;
  Adafruit_ILI9341 tft_;
};
