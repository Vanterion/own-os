#include "calculator_screen.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
constexpr uint16_t BLACK=0x0000, WHITE=0xFFFF, MUTED=0x7BEF;
constexpr uint16_t ACCENT=0x07FF, PANEL=0x2104, OPERATOR=0x39E7, RED=0xF800;
const char* const keys[5][4] = {
  {"C","DEL","%","/"},
  {"7","8","9","*"},
  {"4","5","6","-"},
  {"1","2","3","+"},
  {"0",".","=",""}
};
}

void CalculatorScreen::onEnter(DisplayManager&) { updateDisplay(); }

void CalculatorScreen::reset() {
  strcpy(input_, "0");
  accumulator_ = 0;
  operation_ = 0;
  replaceInput_ = true;
  error_ = false;
  updateDisplay();
}

void CalculatorScreen::updateDisplay() {
  if (error_) { strcpy(displayValue_, "Error"); return; }
  snprintf(displayValue_, sizeof(displayValue_), "%s", input_);
}

void CalculatorScreen::pressKey(char key) {
  if (key == 'C') { reset(); return; }
  if (error_) reset();

  if (key == 'D') {
    if (!replaceInput_) {
      size_t n = strlen(input_);
      if (n > 1) input_[n - 1] = '\0';
      else strcpy(input_, "0");
    }
    updateDisplay(); return;
  }
  if (key == '%') {
    double v = atof(input_) / 100.0;
    dtostrf(v, 1, 6, input_);
    while (strchr(input_, '.') && input_[strlen(input_)-1] == '0') input_[strlen(input_)-1]='\0';
    if (input_[strlen(input_)-1] == '.') input_[strlen(input_)-1]='\0';
    replaceInput_ = true; updateDisplay(); return;
  }
  if (key >= '0' && key <= '9') {
    if (replaceInput_) { input_[0] = key; input_[1] = '\0'; replaceInput_ = false; }
    else if (strlen(input_) < sizeof(input_) - 2) {
      if (strcmp(input_, "0") == 0) input_[0] = key;
      else { size_t n=strlen(input_); input_[n]=key; input_[n+1]='\0'; }
    }
    updateDisplay(); return;
  }
  if (key == '.') {
    if (replaceInput_) { strcpy(input_, "0."); replaceInput_ = false; }
    else if (!strchr(input_, '.') && strlen(input_) < sizeof(input_) - 2) strcat(input_, ".");
    updateDisplay(); return;
  }

  if (key == '+' || key == '-' || key == '*' || key == '/') {
    double current = atof(input_);
    if (operation_ && !replaceInput_) {
      if (operation_ == '+') accumulator_ += current;
      else if (operation_ == '-') accumulator_ -= current;
      else if (operation_ == '*') accumulator_ *= current;
      else if (operation_ == '/') {
        if (current == 0.0) { error_ = true; updateDisplay(); return; }
        accumulator_ /= current;
      }
    } else accumulator_ = current;
    operation_ = key;
    replaceInput_ = true;
    dtostrf(accumulator_, 1, 6, input_);
    updateDisplay(); return;
  }
  if (key == '=') {
    if (!operation_) return;
    double current = atof(input_), result = accumulator_;
    if (operation_ == '+') result += current;
    else if (operation_ == '-') result -= current;
    else if (operation_ == '*') result *= current;
    else if (operation_ == '/') {
      if (current == 0.0) { error_ = true; updateDisplay(); return; }
      result /= current;
    }
    if (!isfinite(result)) { error_ = true; updateDisplay(); return; }
    dtostrf(result, 1, 6, input_);
    size_t n = strlen(input_);
    while (n && input_[n-1] == '0') input_[--n] = '\0';
    if (n && input_[n-1] == '.') input_[--n] = '\0';
    if (strcmp(input_, "-0") == 0 || !input_[0]) strcpy(input_, "0");
    operation_ = 0;
    replaceInput_ = true;
    updateDisplay();
  }
}

void CalculatorScreen::onDraw(DisplayManager& d) {
  if (!d.isReady()) return;
  d.clear(BLACK);
  d.drawText(10, 8, "CALCULATOR", ACCENT, BLACK, 2);
  d.drawText(10, 36, "BACK", MUTED, BLACK, 1);
  d.fillRect(10, 54, 300, 30, PANEL);
  d.drawRect(10, 54, 300, 30, OPERATOR);
  int16_t textX = 300 - static_cast<int16_t>(strlen(displayValue_) * 12);
  if (textX < 16) textX = 16;
  d.drawText(textX, 63, displayValue_, error_ ? RED : WHITE, PANEL, 2);

  const int16_t startX=10, startY=91, cellW=72, cellH=27, gap=4;
  for (uint8_t row=0; row<5; ++row) {
    for (uint8_t col=0; col<4; ++col) {
      const char* label=keys[row][col];
      if (!label[0]) continue;
      int16_t x=startX+col*(cellW+gap), y=startY+row*(cellH+gap);
      uint16_t fill=(col==3 || strcmp(label,"=")==0) ? OPERATOR : PANEL;
      d.fillRect(x,y,cellW,cellH,fill);
      d.drawRect(x,y,cellW,cellH,ACCENT);
      d.drawText(x+((strlen(label)>2)?14:28),y+9,label,WHITE,fill,1);
    }
  }
}

void CalculatorScreen::onTouch(DisplayManager&, const TouchPoint& p) {
  if (p.y < 52 && p.x < 70) { strcpy(input_,"0"); operation_=0; replaceInput_=true; error_=false; updateDisplay(); return; }
  const int16_t startX=10, startY=91, cellW=72, cellH=27, gap=4;
  if (p.x < startX || p.y < startY) return;
  int col=(p.x-startX)/(cellW+gap), row=(p.y-startY)/(cellH+gap);
  if (col<0 || col>=4 || row<0 || row>=5) return;
  int localX=(p.x-startX)%(cellW+gap), localY=(p.y-startY)%(cellH+gap);
  if (localX>=cellW || localY>=cellH) return;
  const char* label=keys[row][col];
  if (!label[0]) return;
  if (strcmp(label,"DEL")==0) pressKey('D');
  else if (strcmp(label,"C")==0) pressKey('C');
  else if (strcmp(label,"=")==0) pressKey('=');
  else pressKey(label[0]);
}
