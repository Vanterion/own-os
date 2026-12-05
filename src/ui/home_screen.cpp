#include "home_screen.h"

namespace {
constexpr uint16_t kBlack = 0x0000;
constexpr uint16_t kWhite = 0xFFFF;
constexpr uint16_t kMuted = 0x7BEF;
constexpr uint16_t kAccent = 0x07FF;
}

void HomeScreen::onDraw(DisplayManager& display) {
  if (!display.isReady()) {
    return;
  }

  display.clear(kBlack);
  display.drawText(16, 16, "VANTERION OS", kWhite, kBlack, 2);
  display.drawText(16, 48, "Home", kAccent, kBlack, 2);
  display.drawText(16, 92, "System interface ready", kWhite, kBlack, 1);
  display.drawText(16, 132, "Applications", kMuted, kBlack, 1);
  display.drawText(16, 158, "Settings", kMuted, kBlack, 1);
  display.drawText(16, 218, "0.2.0-dev", kMuted, kBlack, 1);
}
