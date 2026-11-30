#include "storage_manager.h"

bool StorageManager::begin() {
  if (ready_) return true;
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

bool StorageManager::isReady() const { return ready_; }

bool StorageManager::putBool(const char* key, bool value) {
  if (!ready_ || key == nullptr) return false;
  preferences_.putBool(key, value);
  return preferences_.getBool(key, !value) == value;
}

bool StorageManager::getBool(const char* key, bool defaultValue) {
  return (ready_ && key != nullptr) ? preferences_.getBool(key, defaultValue) : defaultValue;
}

bool StorageManager::putUInt(const char* key, uint32_t value) {
  if (!ready_ || key == nullptr) return false;
  preferences_.putUInt(key, value);
  return preferences_.getUInt(key, ~value) == value;
}

uint32_t StorageManager::getUInt(const char* key, uint32_t defaultValue) {
  return (ready_ && key != nullptr) ? preferences_.getUInt(key, defaultValue) : defaultValue;
}

bool StorageManager::putString(const char* key, const String& value) {
  if (!ready_ || key == nullptr) return false;
  preferences_.putString(key, value);
  return preferences_.getString(key, String()) == value;
}

String StorageManager::getString(const char* key, const String& defaultValue) {
  return (ready_ && key != nullptr) ? preferences_.getString(key, defaultValue) : defaultValue;
}
