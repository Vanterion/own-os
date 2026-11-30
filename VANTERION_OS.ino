#include "src/system/system_manager.h"

SystemManager systemManager;

void setup() {
  Serial.begin(115200);
  delay(200);
  systemManager.begin();
}

void loop() {
  systemManager.update();
}
