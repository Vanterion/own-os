#pragma once

#include <Arduino.h>
#include "display_driver.h"

enum class DisplayStatus : uint8_t { Detached = 0, Initializing, Ready, Failed };

class DisplayManager {
 public:
  bool attach(DisplayDriver& driver);
  bool begin(uint8_t rotation = 1);
  void clear(uint16_t color);
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
  void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
  void drawText(int16_t x, int16_t y, const char* text, uint16_t color,
                uint16_t background, uint8_t scale = 1);
  DisplayStatus status() const;
  bool isReady() const;
  uint16_t width() const;
  uint16_t height() const;
 private:
  DisplayDriver* driver_ = nullptr;
  DisplayStatus status_ = DisplayStatus::Detached;
  uint8_t rotation_ = 1;
};
