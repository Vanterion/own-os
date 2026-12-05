#include "src/system/system_manager.h"
#include "src/display/display_manager.h"
#include "src/display/ili9341_driver.h"
#include "src/input/xpt2046_driver.h"
#include "src/ui/boot_screen.h"
#include "src/ui/home_screen.h"
#include "src/ui/screen_manager.h"
#include "src/network/web_config_service.h"
#include "src/audio/audio_manager.h"

namespace {
constexpr uint32_t kBootScreenDurationMs = 1800;

SystemManager systemManager;
ILI9341Driver displayDriver;
XPT2046Driver touchDriver;
DisplayManager displayManager;
ScreenManager screenManager(displayManager);
AudioManager audioManager(systemManager.storage());
WebConfigService webConfigService(systemManager.storage(), audioManager);

BootScreen bootScreen("0.1.0-dev");
HomeScreen homeScreen;

uint32_t bootScreenStartedAt = 0;
bool displayReady = false;
bool touchReady = false;
bool previousTouchPressed = false;
}

void setup() {
  Serial.begin(115200);
  delay(200);

  const bool coreReady = systemManager.begin();
  if (!audioManager.begin()) {\n    Serial.println("[AUDIO] Audio output unavailable.");\n  }\n  if (!webConfigService.begin()) {
    Serial.println("[WEB] Configuration portal unavailable.");
  }
  if (!coreReady) {
    Serial.println("[SYSTEM] Warning: one or more services are unavailable.");
  }

  if (!displayManager.attach(displayDriver)) {
    Serial.println("[DISPLAY] Failed to attach display driver.");
    return;
  }

  displayReady = displayManager.begin(1);
  if (!displayReady) {
    Serial.println("[DISPLAY] Initialization failed.");
    return;
  }

  Serial.printf(
    "[DISPLAY] Ready: %u x %u\n",
    displayManager.width(),
    displayManager.height()
  );

  touchReady = touchDriver.begin(displayManager.width(), displayManager.height());
  Serial.println(touchReady ? "[INPUT] Touch controller initialized." : "[INPUT] Touch controller unavailable.");

  if (screenManager.setScreen(bootScreen)) {
    bootScreenStartedAt = millis();
  }
}

void loop() {
  systemManager.update();
  webConfigService.update();

  if (displayReady) {
    screenManager.update();

    if (touchReady) {
      const TouchPoint touch = touchDriver.read();
      if (touch.pressed && !previousTouchPressed) {
        Serial.printf("[INPUT] Touch: x=%u y=%u\\n", touch.x, touch.y);
      }
      previousTouchPressed = touch.pressed;
    }

    if (screenManager.currentScreen() == &bootScreen &&
        millis() - bootScreenStartedAt >= kBootScreenDurationMs) {
      screenManager.setScreen(homeScreen);
      Serial.println("[UI] Home screen shown.");
    }
  }

  delay(1);
}
