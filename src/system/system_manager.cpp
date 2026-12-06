#include "system_manager.h"

namespace {
constexpr char kSystemName[] = "VANTERION OS";
constexpr char kSystemVersion[] = "0.2.0-dev";
}

bool SystemManager::begin() {
  state_ = SystemState::Starting;
  lastError_ = SystemError::None;

  Serial.println();
  Serial.println("================================");
  Serial.println("        VANTERION OS");
  Serial.println("================================");
  Serial.print("[SYSTEM] Version: ");
  Serial.println(kSystemVersion);

  bootManager_.begin();
  const bool storageReady = storageManager_.begin();

  if (!storageReady) {
    state_ = SystemState::Degraded;
    lastError_ = SystemError::StorageUnavailable;
    Serial.println("[SYSTEM] Started with limited services.");
  } else if (bootManager_.isReady()) {
    state_ = SystemState::Ready;
    Serial.println("[SYSTEM] Core ready.");
  } else {
    state_ = SystemState::Error;
    Serial.println("[SYSTEM] Boot service failed.");
  }

  lastStatusPrintMs_ = millis();
  printRuntimeStatus();
  return state_ == SystemState::Ready;
}

void SystemManager::update() {
  if (state_ == SystemState::Stopped || state_ == SystemState::Starting) return;

  processEvents();
  const uint32_t now = millis();
  if (now - lastStatusPrintMs_ >= kStatusIntervalMs) {
    lastStatusPrintMs_ = now;
    printRuntimeStatus();
  }
}

bool SystemManager::postEvent(uint8_t type, uint32_t value) {
  if (state_ == SystemState::Stopped || state_ == SystemState::Error) return false;
  const SystemEvent event = {type, value};
  return eventManager_.post(event);
}

SystemState SystemManager::state() const { return state_; }
SystemError SystemManager::lastError() const { return lastError_; }

SystemInfo SystemManager::info() const {
  SystemInfo result = {
    kSystemName,
    kSystemVersion,
    "ESP32",
    millis() / 1000UL,
    ESP.getFreeHeap(),
    ESP.getMinFreeHeap(),
    ESP.getCpuFreqMHz(),
    static_cast<uint8_t>(ESP.getChipCores())
  };
  return result;
}

StorageManager& SystemManager::storage() { return storageManager_; }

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
  const SystemInfo current = info();
  Serial.print("[SYSTEM] State: ");
  switch (state_) {
    case SystemState::Starting: Serial.print("STARTING"); break;
    case SystemState::Ready: Serial.print("READY"); break;
    case SystemState::Degraded: Serial.print("DEGRADED"); break;
    case SystemState::Error: Serial.print("ERROR"); break;
    case SystemState::Stopped: Serial.print("STOPPED"); break;
  }
  Serial.print(" | Uptime: "); Serial.print(current.uptimeSeconds);
  Serial.print(" s | CPU: "); Serial.print(current.chipFrequencyMHz);
  Serial.print(" MHz / "); Serial.print(current.cpuCores);
  Serial.print(" cores | Free heap: "); Serial.print(current.freeHeapBytes);
  Serial.print(" B | Min: "); Serial.print(current.minimumFreeHeapBytes);
  Serial.println(" B");
}
