#pragma once

#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include <SPI.h>

// Local media storage for the common ESP32-2432S028 CYD microSD slot.
// Pin mapping must be verified against the exact PCB revision before hardware use.
class SDMediaStorage {
 public:
  SDMediaStorage();

  bool begin();
  bool isReady() const;
  String statusJson() const;
  String listJson() const;

  bool beginUpload(const String& clientFilename, String& storedPath);
  bool writeUploadChunk(const uint8_t* data, size_t length);
  bool finishUpload();
  void abortUpload();
  bool deleteFile(const String& requestedPath);

 private:
  static constexpr int8_t kSdCs = 5;
  static constexpr int8_t kSdSck = 18;
  static constexpr int8_t kSdMiso = 19;
  static constexpr int8_t kSdMosi = 23;
  static constexpr uint32_t kSdFrequency = 10000000;
  static constexpr uint32_t kReserveBytes = 32768;

  SPIClass spi_;
  File uploadFile_;
  String uploadPath_;
  bool ready_ = false;
  bool uploadOpen_ = false;

  bool ensureDirectories();
  String sanitizeFilename(const String& input) const;
  bool isAllowedMediaFilename(const String& filename) const;
  String mediaDirectoryFor(const String& filename) const;
};
