#pragma once

#include "../display/display_manager.h"

// Base lifecycle for every UI screen.
class Screen {
 public:
  virtual ~Screen() = default;

  virtual void onEnter(DisplayManager& display) {
    (void)display;
  }

  virtual void onUpdate(DisplayManager& display) {
    (void)display;
  }

  virtual void onDraw(DisplayManager& display) = 0;

  virtual void onExit(DisplayManager& display) {
    (void)display;
  }
};
