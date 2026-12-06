#pragma once

#include "../display/display_manager.h"
#include "../input/touch_driver.h"

class Screen {
 public:
  virtual ~Screen() = default;
  virtual void onEnter(DisplayManager& display) { (void)display; }
  virtual void onUpdate(DisplayManager& display) { (void)display; }
  virtual void onDraw(DisplayManager& display) = 0;
  virtual void onTouch(DisplayManager& display, const TouchPoint& point) {
    (void)display; (void)point;
  }
  virtual void onExit(DisplayManager& display) { (void)display; }
};
