#include "ili9341_driver.h"

ILI9341Driver::ILI9341Driver() : spi_(HSPI), tft_(&spi_, kTftDc, kTftCs, kTftReset) {}

bool ILI9341Driver::begin() {
  pinMode(kBacklight, OUTPUT);
  digitalWrite(kBacklight, LOW);
  spi_.begin(kTftSck, kTftMiso, kTftMosi, kTftCs);
  tft_.begin(40000000);
  tft_.setRotation(1);
  digitalWrite(kBacklight, HIGH);
  return true;
}
void ILI9341Driver::setRotation(uint8_t rotation) { tft_.setRotation(rotation % 4); }
uint16_t ILI9341Driver::width() const { return static_cast<uint16_t>(tft_.width()); }
uint16_t ILI9341Driver::height() const { return static_cast<uint16_t>(tft_.height()); }
void ILI9341Driver::fillScreen(uint16_t color) { tft_.fillScreen(color); }
void ILI9341Driver::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  tft_.fillRect(x, y, w, h, color);
}
void ILI9341Driver::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  tft_.drawRect(x, y, w, h, color);
}
void ILI9341Driver::drawText(int16_t x, int16_t y, const char* text,
                             uint16_t color, uint16_t background, uint8_t scale) {
  if (!text) return;
  tft_.setTextWrap(false);
  tft_.setTextSize(scale == 0 ? 1 : scale);
  tft_.setTextColor(color, background);
  tft_.setCursor(x, y);
  tft_.print(text);
}
