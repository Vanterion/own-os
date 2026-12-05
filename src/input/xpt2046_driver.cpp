#include "xpt2046_driver.h"

XPT2046Driver::XPT2046Driver() : spi_(VSPI) {}

bool XPT2046Driver::begin(uint16_t screenWidth, uint16_t screenHeight) {
  screenWidth_ = screenWidth;
  screenHeight_ = screenHeight;

  pinMode(kTouchCs, OUTPUT);
  digitalWrite(kTouchCs, HIGH);
  pinMode(kTouchIrq, INPUT_PULLUP);

  spi_.begin(kTouchSck, kTouchMiso, kTouchMosi, kTouchCs);
  ready_ = screenWidth_ > 0 && screenHeight_ > 0;
  return ready_;
}

uint16_t XPT2046Driver::readRaw(uint8_t command) {
  spi_.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
  digitalWrite(kTouchCs, LOW);
  spi_.transfer(command);
  const uint16_t value = static_cast<uint16_t>(spi_.transfer16(0x0000) >> 3) & 0x0FFF;
  digitalWrite(kTouchCs, HIGH);
  spi_.endTransaction();
  return value;
}

uint16_t XPT2046Driver::clampMap(
    uint16_t value, uint16_t inMin, uint16_t inMax,
    uint16_t outMax, bool invert) const {
  value = constrain(value, inMin, inMax);
  uint32_t mapped = (static_cast<uint32_t>(value - inMin) * outMax) /
                    static_cast<uint32_t>(inMax - inMin);
  if (invert) mapped = outMax - mapped;
  return static_cast<uint16_t>(mapped);
}

TouchPoint XPT2046Driver::read() {
  TouchPoint point;
  if (!ready_ || digitalRead(kTouchIrq) != LOW) return point;

  // The common CYD landscape orientation swaps the raw X/Y axes.
  uint16_t rawX = 0;
  uint16_t rawY = 0;
  for (uint8_t i = 0; i < 3; ++i) {
    rawY += readRaw(0xD0);  // X position conversion
    rawX += readRaw(0x90);  // Y position conversion
  }
  rawX /= 3;
  rawY /= 3;

  point.pressed = true;
  point.x = clampMap(rawX, kRawMinX, kRawMaxX, screenWidth_ - 1, false);
  point.y = clampMap(rawY, kRawMinY, kRawMaxY, screenHeight_ - 1, true);
  return point;
}
