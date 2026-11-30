#include "screen_manager.h"

ScreenManager::ScreenManager(DisplayManager& display)
    : display_(&display) {}

bool ScreenManager::setScreen(Screen& screen) {
  if (display_ == nullptr || !display_->isReady()) {
    return false;
  }

  if (current_ == &screen) {
    render();
    return true;
  }

  if (current_ != nullptr) {
    current_->onExit(*display_);
  }

  current_ = &screen;
  current_->onEnter(*display_);
  render();
  return true;
}

void ScreenManager::update() {
  if (display_ != nullptr && display_->isReady() && current_ != nullptr) {
    current_->onUpdate(*display_);
  }
}

void ScreenManager::render() {
  if (display_ != nullptr && display_->isReady() && current_ != nullptr) {
    current_->onDraw(*display_);
  }
}

void ScreenManager::clear() {
  if (display_ != nullptr && display_->isReady()) {
    display_->clear(0x0000);
  }
}

bool ScreenManager::hasScreen() const {
  return current_ != nullptr;
}

Screen* ScreenManager::currentScreen() const {
  return current_;
}
