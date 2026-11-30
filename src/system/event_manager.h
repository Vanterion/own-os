#pragma once

#include <Arduino.h>

struct SystemEvent {
  uint8_t type;
  uint32_t value;
};

class EventManager {
 public:
  static constexpr uint8_t kCapacity = 8;

  bool post(const SystemEvent& event);
  bool poll(SystemEvent& event);
  uint8_t pending() const;

 private:
  SystemEvent queue_[kCapacity] = {};
  uint8_t head_ = 0;
  uint8_t tail_ = 0;
  uint8_t count_ = 0;
};
