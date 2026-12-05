#include "audio_manager.h"

#include <driver/i2s.h>
#include <math.h>

namespace {
constexpr char kAudioEnabledKey[] = "audio_on";
constexpr char kAudioVolumeKey[] = "audio_vol";
constexpr uint32_t kSampleRate = 22050;
constexpr size_t kDacChunkSamples = 128;
}

AudioManager::AudioManager(StorageManager& storage) : storage_(storage) {}

bool AudioManager::begin() {
  volume_ = static_cast<uint8_t>(constrain(
      storage_.getUInt(kAudioVolumeKey, 70), 0U, 100U));
  enabled_ = storage_.getBool(kAudioEnabledKey, true);

  i2s_config_t config = {};
  config.mode = static_cast<i2s_mode_t>(
      I2S_MODE_MASTER | I2S_MODE_TX | I2S_MODE_DAC_BUILT_IN);
  config.sample_rate = kSampleRate;
  config.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  config.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
  config.communication_format = I2S_COMM_FORMAT_STAND_MSB;
  config.intr_alloc_flags = 0;
  config.dma_buf_count = 8;
  config.dma_buf_len = 256;
  config.use_apll = false;
  config.tx_desc_auto_clear = true;
  config.fixed_mclk = 0;

  if (i2s_driver_install(I2S_NUM_0, &config, 0, nullptr) != ESP_OK) {
    Serial.println("[AUDIO] I2S driver install failed.");
    return false;
  }

  // On the original ESP32, I2S DAC LEFT maps to DAC2 / GPIO26.
  if (i2s_set_dac_mode(I2S_DAC_CHANNEL_LEFT_EN) != ESP_OK) {
    i2s_driver_uninstall(I2S_NUM_0);
    Serial.println("[AUDIO] Internal DAC setup failed.");
    return false;
  }

  ready_ = true;
  Serial.printf("[AUDIO] Ready: GPIO26, volume=%u%%, enabled=%s\n",
                volume_, enabled_ ? "yes" : "no");
  return true;
}

uint8_t AudioManager::volume() const { return volume_; }
bool AudioManager::isEnabled() const { return enabled_; }
bool AudioManager::isReady() const { return ready_; }

bool AudioManager::setVolume(uint8_t percent) {
  volume_ = percent > 100 ? 100 : percent;
  return storage_.putUInt(kAudioVolumeKey, volume_);
}

bool AudioManager::setEnabled(bool enabled) {
  enabled_ = enabled;
  return storage_.putBool(kAudioEnabledKey, enabled_);
}

bool AudioManager::writePcm16(const int16_t* samples, size_t sampleCount) {
  if (!ready_ || samples == nullptr) return false;

  uint16_t output[kDacChunkSamples];
  size_t offset = 0;

  while (offset < sampleCount) {
    const size_t count = (sampleCount - offset) < kDacChunkSamples
        ? sampleCount - offset : kDacChunkSamples;

    for (size_t i = 0; i < count; ++i) {
      int32_t sample = enabled_
          ? (static_cast<int32_t>(samples[offset + i]) * volume_) / 100
          : 0;
      int32_t dacValue = (sample >> 8) + 128;
      if (dacValue < 0) dacValue = 0;
      if (dacValue > 255) dacValue = 255;
      output[i] = static_cast<uint16_t>(dacValue << 8);
    }

    size_t bytesWritten = 0;
    const esp_err_t result = i2s_write(
        I2S_NUM_0, output, count * sizeof(uint16_t),
        &bytesWritten, portMAX_DELAY);
    if (result != ESP_OK || bytesWritten != count * sizeof(uint16_t)) {
      return false;
    }
    offset += count;
  }

  return true;
}

bool AudioManager::playTestTone(uint16_t frequencyHz, uint16_t durationMs) {
  if (!ready_ || !enabled_ || frequencyHz == 0 || durationMs == 0) {
    return false;
  }

  const size_t totalSamples =
      (static_cast<size_t>(kSampleRate) * durationMs) / 1000U;
  int16_t samples[kDacChunkSamples];
  size_t generated = 0;

  while (generated < totalSamples) {
    const size_t count = (totalSamples - generated) < kDacChunkSamples
        ? totalSamples - generated : kDacChunkSamples;

    for (size_t i = 0; i < count; ++i) {
      const float phase = 2.0f * PI * frequencyHz *
          static_cast<float>(generated + i) / static_cast<float>(kSampleRate);
      samples[i] = static_cast<int16_t>(sinf(phase) * 12000.0f);
    }

    if (!writePcm16(samples, count)) return false;
    generated += count;
  }

  return true;
}
