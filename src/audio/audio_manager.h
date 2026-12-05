#pragma once

#include <Arduino.h>
#include "../system/storage_manager.h"

// Audio output for the ESP32-2432S028 onboard SC8002B amplifier.
// The amplifier input is driven by the ESP32 internal DAC on GPIO26.
class AudioManager {
 public:
  explicit AudioManager(StorageManager& storage);

  bool begin();
  uint8_t volume() const;
  bool isEnabled() const;
  bool isReady() const;

  bool setVolume(uint8_t percent);
  bool setEnabled(bool enabled);

  // Writes signed mono PCM16 samples to the onboard DAC.
  // Volume and mute are applied in software before the samples reach GPIO26.
  bool writePcm16(const int16_t* samples, size_t sampleCount);
  bool playTestTone(uint16_t frequencyHz = 440, uint16_t durationMs = 250);

 private:
  StorageManager& storage_;
  uint8_t volume_ = 70;
  bool enabled_ = true;
  bool ready_ = false;
};
