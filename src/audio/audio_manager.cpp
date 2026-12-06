#include "audio_manager.h"

#include <WiFi.h>
#include <math.h>
#include "AudioFileSourceHTTPStream.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputInternalDAC.h"

class VanterionAudioOutput final : public AudioOutputInternalDAC {
 public:
  explicit VanterionAudioOutput(uint16_t bufferSize) : AudioOutputInternalDAC(bufferSize) {
    channels = 2;
    hertz = 44100;
    gainF2P6 = 64;
  }

  bool SetChannels(int channels) override {
    inputChannels_ = channels == 1 ? 1 : 2;
    return AudioOutputInternalDAC::SetChannels(2);
  }

  bool ConsumeSample(int16_t samples[2]) override {
    int16_t stereo[2];
    stereo[0] = Amplify(samples[0]);
    stereo[1] = Amplify(inputChannels_ == 1 ? samples[0] : samples[1]);
    return AudioOutputInternalDAC::ConsumeSample(stereo);
  }

  uint16_t ConsumeSamples(int16_t* samples, uint16_t count) override {
    for (uint16_t i = 0; i < count; ++i) {
      int16_t pair[2] = {samples[i * 2], samples[i * 2 + 1]};
      if (!ConsumeSample(pair)) return i;
    }
    return count;
  }

 private:
  uint8_t inputChannels_ = 2;
};

namespace {
constexpr char kAudioEnabledKey[] = "audio_on";
constexpr char kAudioVolumeKey[] = "audio_vol";
constexpr uint32_t kToneSampleRate = 22050;
}

AudioManager::AudioManager(StorageManager& storage) : storage_(storage) {}

AudioManager::~AudioManager() {
  stopPlayback();
  delete output_;
  output_ = nullptr;
}

bool AudioManager::begin() {
  volume_ = static_cast<uint8_t>(constrain(
      storage_.getUInt(kAudioVolumeKey, 70), 0U, 100U));
  enabled_ = storage_.getBool(kAudioEnabledKey, true);

  // Keep both internal DAC channels enabled; the board amplifier receives
  // the GPIO26 channel. No external I2S DAC or extra GPIO wiring is used.
  output_ = new VanterionAudioOutput(512);
  if (output_ == nullptr) {
    playerState_ = "AUDIO OUT OF MEMORY";
    return false;
  }
  output_->SetGain(enabled_ ? static_cast<float>(volume_) / 100.0f : 0.0f);
  ready_ = output_->begin();
  if (!ready_) {
    playerState_ = "AUDIO INIT FAILED";
    return false;
  }

  Serial.printf("[AUDIO] Internal DAC ready, volume=%u%%, enabled=%s\n",
                volume_, enabled_ ? "yes" : "no");
  playerState_ = "IDLE";
  return true;
}

uint8_t AudioManager::volume() const { return volume_; }
bool AudioManager::isEnabled() const { return enabled_; }
bool AudioManager::isReady() const { return ready_; }
bool AudioManager::isPlaying() const {
  return decoder_ != nullptr && decoder_->isRunning();
}
const char* AudioManager::playerState() const { return playerState_.c_str(); }

bool AudioManager::setVolume(uint8_t percent) {
  volume_ = percent > 100 ? 100 : percent;
  if (output_) {
    output_->SetGain(enabled_ ? static_cast<float>(volume_) / 100.0f : 0.0f);
  }
  return storage_.putUInt(kAudioVolumeKey, volume_);
}

bool AudioManager::setEnabled(bool enabled) {
  enabled_ = enabled;
  if (output_) {
    output_->SetGain(enabled_ ? static_cast<float>(volume_) / 100.0f : 0.0f);
  }
  if (!enabled_) stopPlayback();
  return storage_.putBool(kAudioEnabledKey, enabled_);
}

bool AudioManager::startHttpMp3(const String& url) {
  if (!ready_ || !enabled_) {
    playerState_ = "AUDIO DISABLED";
    return false;
  }
  if (WiFi.status() != WL_CONNECTED) {
    playerState_ = "WI-FI NOT CONNECTED";
    return false;
  }
  if (url.length() < 12 || url.length() > 256 ||
      !url.startsWith("http://")) {
    playerState_ = "USE HTTP MP3 URL";
    return false;
  }
  for (size_t i = 0; i < url.length(); ++i) {
    const uint8_t c = static_cast<uint8_t>(url[i]);
    if (c <= 0x20 || c == 0x7F) {
      playerState_ = "INVALID URL";
      return false;
    }
  }

  stopPlayback();
  lastUrl_ = url;
  source_ = new AudioFileSourceHTTPStream(url.c_str());
  decoder_ = new AudioGeneratorMP3();
  if (source_ == nullptr || decoder_ == nullptr ||
      !decoder_->begin(source_, output_)) {
    stopPlayback();
    playerState_ = "STREAM START FAILED";
    return false;
  }

  playerState_ = "PLAYING";
  Serial.println("[MEDIA] HTTP MP3 stream started.");
  return true;
}

bool AudioManager::replayLastStream() {
  if (lastUrl_.isEmpty()) { playerState_ = "NO STREAM URL"; return false; }
  return startHttpMp3(lastUrl_);
}

void AudioManager::stopPlayback() {
  if (decoder_) {
    if (decoder_->isRunning()) decoder_->stop();
    delete decoder_;
    decoder_ = nullptr;
  }
  if (source_) {
    source_->close();
    delete source_;
    source_ = nullptr;
  }
  if (playerState_ == "PLAYING") playerState_ = "STOPPED";
}

void AudioManager::update() {
  if (decoder_ && decoder_->isRunning()) {
    if (!decoder_->loop()) {
      decoder_->stop();
      delete decoder_;
      decoder_ = nullptr;
      if (source_) {
        source_->close();
        delete source_;
        source_ = nullptr;
      }
      playerState_ = "STREAM ENDED";
    }
  }
}

bool AudioManager::writePcm16(const int16_t* samples, size_t sampleCount) {
  if (!ready_ || !enabled_ || output_ == nullptr ||
      samples == nullptr || isPlaying()) return false;
  int16_t stereo[2];
  for (size_t i = 0; i < sampleCount; ++i) {
    stereo[0] = samples[i];
    stereo[1] = samples[i];
    if (!output_->ConsumeSample(stereo)) return false;
    if ((i & 0x7F) == 0) yield();
  }
  return true;
}

bool AudioManager::playTestTone(uint16_t frequencyHz, uint16_t durationMs) {
  if (!ready_ || !enabled_ || frequencyHz == 0 || durationMs == 0 ||
      isPlaying()) return false;

  output_->SetRate(kToneSampleRate);
  const size_t totalSamples =
      (static_cast<size_t>(kToneSampleRate) * durationMs) / 1000U;
  int16_t samples[128];
  size_t generated = 0;
  while (generated < totalSamples) {
    const size_t count = (totalSamples - generated) < 128
        ? totalSamples - generated : 128;
    for (size_t i = 0; i < count; ++i) {
      const float phase = 2.0f * PI * frequencyHz *
          static_cast<float>(generated + i) / static_cast<float>(kToneSampleRate);
      samples[i] = static_cast<int16_t>(sinf(phase) * 10000.0f);
    }
    if (!writePcm16(samples, count)) return false;
    generated += count;
  }
  return true;
}
