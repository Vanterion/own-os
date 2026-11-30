#pragma once

#include "screen.h"

class ScreenManager {
 public:
  explicit ScreenManager(DisplayManager& display);

  bool setScreen(Screen& screen);
  void update();
  void render();
  void clear();

  bool hasScreen() const;
  Screen* currentScreen() const;

 private:
  DisplayManager* display_ = nullptr;
  Screen* current_ = nullptr;
};
