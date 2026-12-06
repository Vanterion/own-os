#pragma once

#include <Arduino.h>

// Hardware-specific drivers implement this interface.
class DisplayDriver {
 public:
  virtual ~DisplayDriver() = default;
  virtual bool begin() = 0;
  virtual void setRotation(uint8_t rotation) = 0;
  virtual uint16_t width() const = 0;
  virtual uint16_t height() const = 0;
  virtual void fillScreen(uint16_t color) = 0;
  virtual void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) = 0;
  virtual void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) = 0;
  virtual void drawText(int16_t x, int16_t y, const char* text,
                        uint16_t color, uint16_t background, uint8_t scale) = 0;
};
