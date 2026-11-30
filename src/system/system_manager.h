#pragma once

#include <Arduino.h>
#include "boot_manager.h"
#include "storage_manager.h"
#include "event_manager.h"

class SystemManager {
 public:
  void begin();
  void update();
  bool postEvent(uint8_t type, uint32_t value = 0);

 private:
  unsigned long lastStatusPrintMs_ = 0;
  BootManager bootManager_;
  StorageManager storageManager_;
  EventManager eventManager_;

  void printRuntimeStatus();
  void processEvents();
};
