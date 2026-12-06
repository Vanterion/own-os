#include "home_screen.h"

namespace {
constexpr uint16_t BLACK=0x0000, WHITE=0xFFFF, MUTED=0x7BEF;
constexpr uint16_t ACCENT=0x07FF, PANEL=0x2104, BORDER=0x4208;
}

void HomeScreen::onDraw(DisplayManager& d) {
  if (!d.isReady()) return;
  d.clear(BLACK);
  d.drawText(14, 12, "VANTERION OS", WHITE, BLACK, 2);
  d.drawText(14, 39, "Home", ACCENT, BLACK, 1);
  d.drawText(14, 62, "Applications", MUTED, BLACK, 1);

  d.fillRect(12, 84, 142, 62, PANEL);
  d.drawRect(12, 84, 142, 62, BORDER);
  d.drawText(25, 98, "CALCULATOR", WHITE, PANEL, 1);
  d.drawText(25, 119, "Open app", ACCENT, PANEL, 1);

  d.fillRect(166, 84, 142, 62, PANEL);
  d.drawRect(166, 84, 142, 62, BORDER);
  d.drawText(180, 98, "SETTINGS", WHITE, PANEL, 1);
  d.drawText(180, 119, "Coming soon", MUTED, PANEL, 1);

  d.drawText(14, 198, "Tap an app to open", MUTED, BLACK, 1);
  d.drawText(14, 220, "0.3.0-dev", MUTED, BLACK, 1);
}

void HomeScreen::onTouch(DisplayManager&, const TouchPoint& p) {
  if (p.x >= 12 && p.x <= 154 && p.y >= 84 && p.y <= 146) openCalculator_ = true;
}
