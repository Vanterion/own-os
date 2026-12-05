#pragma once

#include <Arduino.h>
#include <SPI.h>
#include "touch_driver.h"

// Common onboard XPT2046 wiring for ESP32-2432S028 CYD boards.
// Calibration defaults are starting values and must be checked on hardware.
class XPT2046Driver : public TouchDriver {
 public:
  XPT2046Driver();
  bool begin(uint16_t screenWidth, uint16_t screenHeight) override;
  TouchPoint read() override;

 private:
  static constexpr int8_t kTouchSck = 25;
  static constexpr int8_t kTouchMiso = 39;
  static constexpr int8_t kTouchMosi = 32;
  static constexpr int8_t kTouchCs = 33;
  static constexpr int8_t kTouchIrq = 36;

  static constexpr uint16_t kRawMinX = 250;
  static constexpr uint16_t kRawMaxX = 3850;
  static constexpr uint16_t kRawMinY = 250;
  static constexpr uint16_t kRawMaxY = 3850;

  SPIClass spi_;
  uint16_t screenWidth_ = 320;
  uint16_t screenHeight_ = 240;
  bool ready_ = false;

  uint16_t readRaw(uint8_t command);
  uint16_t clampMap(uint16_t value, uint16_t inMin, uint16_t inMax,
                    uint16_t outMax, bool invert) const;
};
