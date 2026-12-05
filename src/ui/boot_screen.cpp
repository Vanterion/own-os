#include "boot_screen.h"

namespace {
constexpr uint16_t kBlack = 0x0000;
constexpr uint16_t kWhite = 0xFFFF;
constexpr uint16_t kMuted = 0x7BEF;
constexpr uint16_t kAccent = 0x07FF;
}

BootScreen::BootScreen(const char* version)
    : version_(version != nullptr ? version : "0.2.0-dev") {}

void BootScreen::onDraw(DisplayManager& display) {
  if (!display.isReady()) {
    return;
  }

  const int16_t centerX = static_cast<int16_t>(display.width() / 2);
  const int16_t centerY = static_cast<int16_t>(display.height() / 2);

  display.clear(kBlack);
  display.drawText(centerX - 66, centerY - 24, "VANTERION", kWhite, kBlack, 2);
  display.drawText(centerX - 42, centerY + 2, "OS", kAccent, kBlack, 2);
  display.drawText(centerX - 48, centerY + 34, version_, kMuted, kBlack, 1);
}
