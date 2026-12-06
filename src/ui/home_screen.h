#pragma once

#include "screen.h"

class HomeScreen : public Screen {
 public:
  void onDraw(DisplayManager& display) override;
  void onTouch(DisplayManager& display, const TouchPoint& point) override;
  bool calculatorRequested() const { return openCalculator_; }
  void clearCalculatorRequest() { openCalculator_ = false; }
 private:
  bool openCalculator_ = false;
};
