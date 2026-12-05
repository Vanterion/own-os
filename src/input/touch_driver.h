#pragma once

#include <Arduino.h>

struct TouchPoint {
  bool pressed = false;
  uint16_t x = 0;
  uint16_t y = 0;
};

class TouchDriver {
 public:
  virtual ~TouchDriver() = default;
  virtual bool begin(uint16_t screenWidth, uint16_t screenHeight) = 0;
  virtual TouchPoint read() = 0;
};
