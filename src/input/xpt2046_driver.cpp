#include "xpt2046_driver.h"

XPT2046Driver::XPT2046Driver() {}

bool XPT2046Driver::begin(uint16_t screenWidth, uint16_t screenHeight) {
  screenWidth_ = screenWidth;
  screenHeight_ = screenHeight;
  pinMode(kTouchSck, OUTPUT);
  pinMode(kTouchMosi, OUTPUT);
  pinMode(kTouchMiso, INPUT);
  pinMode(kTouchCs, OUTPUT);
  pinMode(kTouchIrq, INPUT);
  digitalWrite(kTouchSck, LOW);
  digitalWrite(kTouchMosi, LOW);
  digitalWrite(kTouchCs, HIGH);
  ready_ = screenWidth_ > 0 && screenHeight_ > 0;
  return ready_;
}

uint16_t XPT2046Driver::readRaw(uint8_t command) {
  digitalWrite(kTouchCs, LOW);
  for (int8_t bit = 7; bit >= 0; --bit) {
    digitalWrite(kTouchSck, LOW);
    digitalWrite(kTouchMosi, (command >> bit) & 0x01);
    delayMicroseconds(1);
    digitalWrite(kTouchSck, HIGH);
    delayMicroseconds(1);
  }

  uint16_t value = 0;
  for (uint8_t bit = 0; bit < 16; ++bit) {
    digitalWrite(kTouchSck, LOW);
    delayMicroseconds(1);
    digitalWrite(kTouchSck, HIGH);
    delayMicroseconds(1);
    value = static_cast<uint16_t>((value << 1) | (digitalRead(kTouchMiso) ? 1 : 0));
  }
  digitalWrite(kTouchSck, LOW);
  digitalWrite(kTouchCs, HIGH);
  return static_cast<uint16_t>((value >> 3) & 0x0FFF);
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
  uint16_t rawX = 0;
  uint16_t rawY = 0;
  for (uint8_t i = 0; i < 3; ++i) {
    rawY += readRaw(0xD0);
    rawX += readRaw(0x90);
  }
  rawX /= 3;
  rawY /= 3;
  point.pressed = true;
  point.x = clampMap(rawX, kRawMinX, kRawMaxX, screenWidth_ - 1, false);
  point.y = clampMap(rawY, kRawMinY, kRawMaxY, screenHeight_ - 1, true);
  return point;
}
