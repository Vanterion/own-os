#pragma once

#include <Arduino.h>

class SystemManager {
 public:
  void begin();
  void update();

 private:
  unsigned long lastStatusPrintMs_ = 0;
  void printRuntimeStatus();
};
