#pragma once

#include "screen.h"

class BootScreen : public Screen {
 public:
  explicit BootScreen(const char* version = "0.1.0-dev");

  void onDraw(DisplayManager& display) override;

 private:
  const char* version_;
};
