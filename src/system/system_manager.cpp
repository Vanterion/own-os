#include "system_manager.h"

void SystemManager::begin() {
  Serial.println();
  Serial.println("================================");
  Serial.println("        VANTERION OS");
  Serial.println("================================");

  bootManager_.begin();
  storageManager_.begin();

  if (bootManager_.isReady()) {
    Serial.println("[SYSTEM] Core ready.");
  }

  printRuntimeStatus();
}

void SystemManager::update() {
  processEvents();

  const unsigned long now = millis();
  if (now - lastStatusPrintMs_ >= 5000UL) {
    lastStatusPrintMs_ = now;
    printRuntimeStatus();
  }
}

bool SystemManager::postEvent(uint8_t type, uint32_t value) {
  const SystemEvent event = {type, value};
  return eventManager_.post(event);
}

void SystemManager::processEvents() {
  SystemEvent event;
  while (eventManager_.poll(event)) {
    Serial.print("[EVENT] Type: ");
    Serial.print(event.type);
    Serial.print(" | Value: ");
    Serial.println(event.value);
  }
}

void SystemManager::printRuntimeStatus() {
  Serial.print("[SYSTEM] Uptime: ");
  Serial.print(millis() / 1000UL);
  Serial.print(" s | Free heap: ");
  Serial.print(ESP.getFreeHeap());
  Serial.print(" bytes | Minimum free heap: ");
  Serial.print(ESP.getMinFreeHeap());
  Serial.println(" bytes");
}
