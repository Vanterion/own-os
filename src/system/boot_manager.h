#pragma once

#include <Arduino.h>

class BootManager {
 public:
  void begin();
  bool isReady() const;

 private:
  bool ready_ = false;
};
