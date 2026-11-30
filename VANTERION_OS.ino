#include "src/system/system_manager.h"

SystemManager systemManager;

void setup() {
  Serial.begin(115200);
  delay(200);

  const bool coreReady = systemManager.begin();
  if (!coreReady) {
    Serial.println("[SYSTEM] Warning: one or more services are unavailable.");
  }
}

void loop() {
  systemManager.update();
  delay(1);
}
