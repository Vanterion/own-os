#include "storage_manager.h"

bool StorageManager::begin() {
  ready_ = preferences_.begin("vanterion", false);
  if (!ready_) {
    Serial.println("[STORAGE] Failed to initialize Preferences.");
    return false;
  }

  Serial.println("[STORAGE] Preferences ready.");
  return true;
}

void StorageManager::end() {
  if (ready_) {
    preferences_.end();
    ready_ = false;
  }
}

bool StorageManager::putBool(const char* key, bool value) {
  return ready_ && preferences_.putBool(key, value) > 0;
}

bool StorageManager::getBool(const char* key, bool defaultValue) {
  return ready_ ? preferences_.getBool(key, defaultValue) : defaultValue;
}

bool StorageManager::putUInt(const char* key, uint32_t value) {
  return ready_ && preferences_.putUInt(key, value) > 0;
}

uint32_t StorageManager::getUInt(const char* key, uint32_t defaultValue) {
  return ready_ ? preferences_.getUInt(key, defaultValue) : defaultValue;
}
