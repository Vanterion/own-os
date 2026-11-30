#pragma once

#include <Arduino.h>
#include "../display/display_manager.h"

class BootScreen {
 public:
  static void draw(DisplayManager& display, const char* version);
};
