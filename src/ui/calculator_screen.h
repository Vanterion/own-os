#pragma once

#include "screen.h"

class CalculatorScreen : public Screen {
 public:
  void onEnter(DisplayManager& display) override;
  void onDraw(DisplayManager& display) override;
  void onTouch(DisplayManager& display, const TouchPoint& point) override;
  bool backRequested() const { return backRequested_; }
  void clearBackRequest() { backRequested_ = false; }
 private:
  char input_[24] = "0";
  char displayValue_[32] = "0";
  double accumulator_ = 0.0;
  char operation_ = 0;
  bool replaceInput_ = true;
  bool error_ = false;
  bool backRequested_ = false;
  void pressKey(char key);
  void updateDisplay();
  void reset();
};
