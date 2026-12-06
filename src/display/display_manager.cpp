#include "display_manager.h"

bool DisplayManager::attach(DisplayDriver& driver) {
  if (status_ == DisplayStatus::Initializing || status_ == DisplayStatus::Ready) return false;
  driver_ = &driver;
  status_ = DisplayStatus::Detached;
  return true;
}

bool DisplayManager::begin(uint8_t rotation) {
  if (driver_ == nullptr) { status_ = DisplayStatus::Detached; return false; }
  status_ = DisplayStatus::Initializing;
  rotation_ = rotation % 4;
  if (!driver_->begin()) { status_ = DisplayStatus::Failed; return false; }
  driver_->setRotation(rotation_);
  status_ = DisplayStatus::Ready;
  return true;
}

void DisplayManager::clear(uint16_t color) { if (isReady()) driver_->fillScreen(color); }
void DisplayManager::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  if (isReady() && w > 0 && h > 0) driver_->fillRect(x, y, w, h, color);
}
void DisplayManager::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  if (isReady() && w > 0 && h > 0) driver_->drawRect(x, y, w, h, color);
}
void DisplayManager::drawText(int16_t x, int16_t y, const char* text,
                              uint16_t color, uint16_t background, uint8_t scale) {
  if (isReady() && text != nullptr) driver_->drawText(x, y, text, color, background, scale);
}
DisplayStatus DisplayManager::status() const { return status_; }
bool DisplayManager::isReady() const { return status_ == DisplayStatus::Ready && driver_ != nullptr; }
uint16_t DisplayManager::width() const { return isReady() ? driver_->width() : 0; }
uint16_t DisplayManager::height() const { return isReady() ? driver_->height() : 0; }
