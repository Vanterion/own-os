#include "boot_manager.h"

void BootManager::begin() {
  Serial.println("[BOOT] Starting VANTERION OS...");
  ready_ = true;
  Serial.println("[BOOT] Basic startup complete.");
}

bool BootManager::isReady() const {
  return ready_;
}
