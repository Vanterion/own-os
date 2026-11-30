#include "boot_manager.h"

void BootManager::begin() {
  ready_ = false;
  startedAtMs_ = millis();
  Serial.println("[BOOT] Starting VANTERION OS...");
  ready_ = true;
  Serial.println("[BOOT] Basic startup complete.");
}

bool BootManager::isReady() const { return ready_; }
uint32_t BootManager::startedAtMs() const { return startedAtMs_; }
