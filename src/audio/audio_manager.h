#pragma once

#include <Arduino.h>
#include "../system/storage_manager.h"

class AudioFileSourceHTTPStream;
class AudioGeneratorMP3;
class VanterionAudioOutput;

// Audio output for the ESP32-2432S028 onboard SC8002B amplifier.
// The internal DAC output includes GPIO26, routed to the board amplifier.
class AudioManager {
 public:
  explicit AudioManager(StorageManager& storage);
  ~AudioManager();

  bool begin();
  void update();
  uint8_t volume() const;
  bool isEnabled() const;
  bool isReady() const;
  bool isPlaying() const;
  const char* playerState() const;

  bool setVolume(uint8_t percent);
  bool setEnabled(bool enabled);
  bool startHttpMp3(const String& url);
  bool replayLastStream();
  void stopPlayback();

  bool writePcm16(const int16_t* samples, size_t sampleCount);
  bool playTestTone(uint16_t frequencyHz = 440, uint16_t durationMs = 250);

 private:
  StorageManager& storage_;
  VanterionAudioOutput* output_ = nullptr;
  AudioFileSourceHTTPStream* source_ = nullptr;
  AudioGeneratorMP3* decoder_ = nullptr;
  uint8_t volume_ = 70;
  bool enabled_ = true;
  bool ready_ = false;
  String playerState_ = "IDLE";
  String playerError_;
  String lastUrl_;
};
