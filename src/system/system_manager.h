#pragma once

#include <Arduino.h>
#include "boot_manager.h"
#include "storage_manager.h"
#include "event_manager.h"
#include "system_state.h"
#include "system_info.h"

class SystemManager {
 public:
  bool begin();
  void update();
  bool postEvent(uint8_t type, uint32_t value = 0);

  SystemState state() const;
  SystemError lastError() const;
  SystemInfo info() const;
  StorageManager& storage();

 private:
  static constexpr uint32_t kStatusIntervalMs = 5000UL;

  unsigned long lastStatusPrintMs_ = 0;
  SystemState state_ = SystemState::Starting;
  SystemError lastError_ = SystemError::None;
  BootManager bootManager_;
  StorageManager storageManager_;
  EventManager eventManager_;

  void printRuntimeStatus();
  void processEvents();
};
