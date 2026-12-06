#pragma once

#include <Arduino.h>
#include "touch_driver.h"

// XPT2046 software-SPI driver; leaves hardware VSPI available for microSD.
class XPT2046Driver : public TouchDriver {
 public:
  XPT2046Driver();
  bool begin(uint16_t screenWidth, uint16_t screenHeight) override;
  TouchPoint read() override;
 private:
  static constexpr int8_t kTouchSck = 25, kTouchMiso = 39, kTouchMosi = 32;
  static constexpr int8_t kTouchCs = 33, kTouchIrq = 36;
  // Approximate calibration for the common CYD revision; tune on-device if needed.
  static constexpr uint16_t kRawMinX = 250, kRawMaxX = 3850;
  static constexpr uint16_t kRawMinY = 250, kRawMaxY = 3850;
  uint16_t screenWidth_ = 320, screenHeight_ = 240;
  bool ready_ = false;
  uint16_t readRaw(uint8_t command);
  uint16_t clampMap(uint16_t value, uint16_t inMin, uint16_t inMax,
                    uint16_t outMax, bool invert) const;
};
