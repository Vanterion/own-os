#include "system_manager.h"

void SystemManager::begin() {
  Serial.println();
  Serial.println("================================");
  Serial.println("        VANTERION OS");
  Serial.println("================================");
  Serial.println("[SYSTEM] Core starting...");
  printRuntimeStatus();
}

void SystemManager::update() {
  const unsigned long now = millis();

  // Print a lightweight status line every 5 seconds.
  if (now - lastStatusPrintMs_ >= 5000UL) {
    lastStatusPrintMs_ = now;
    printRuntimeStatus();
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
