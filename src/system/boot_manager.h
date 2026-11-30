#pragma once

#include <Arduino.h>

class BootManager {
 public:
  void begin();
  bool isReady() const;
  uint32_t startedAtMs() const;

 private:
  bool ready_ = false;
  uint32_t startedAtMs_ = 0;
};
