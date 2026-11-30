#pragma once
#include <Arduino.h>

struct SystemInfo {
  const char* name;
  const char* version;
  const char* platform;
  uint32_t uptimeSeconds;
  uint32_t freeHeapBytes;
  uint32_t minimumFreeHeapBytes;
  uint32_t chipFrequencyMHz;
  uint8_t cpuCores;
};
