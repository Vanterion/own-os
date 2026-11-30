#pragma once
#include <Arduino.h>

enum class SystemState : uint8_t {
  Starting = 0,
  Ready,
  Degraded,
  Error,
  Stopped
};

enum class SystemError : uint8_t {
  None = 0,
  StorageUnavailable
};
