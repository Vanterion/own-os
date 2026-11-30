#include "event_manager.h"

bool EventManager::post(const SystemEvent& event) {
  if (count_ >= kCapacity) {
    return false;
  }

  queue_[tail_] = event;
  tail_ = static_cast<uint8_t>((tail_ + 1) % kCapacity);
  ++count_;
  return true;
}

bool EventManager::poll(SystemEvent& event) {
  if (count_ == 0) {
    return false;
  }

  event = queue_[head_];
  head_ = static_cast<uint8_t>((head_ + 1) % kCapacity);
  --count_;
  return true;
}

uint8_t EventManager::pending() const {
  return count_;
}
