#pragma once

#include <Arduino.h>
#include <Preferences.h>

class StorageManager {
 public:
  bool begin();
  void end();
  bool isReady() const;

  bool putBool(const char* key, bool value);
  bool getBool(const char* key, bool defaultValue = false);
  bool putUInt(const char* key, uint32_t value);
  uint32_t getUInt(const char* key, uint32_t defaultValue = 0);
  bool putString(const char* key, const String& value);
  String getString(const char* key, const String& defaultValue = String());

 private:
  Preferences preferences_;
  bool ready_ = false;
};
