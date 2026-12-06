#pragma once

#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include <SPI.h>

// Local media storage for the common ESP32-2432S028 CYD microSD slot.
// Confirm the exact PCB revision before relying on the default pin map.
class SDMediaStorage {
 public:
  SDMediaStorage();

  bool begin();
  bool isReady() const;
  String statusJson() const;
  String listJson(uint16_t offset = 0, uint8_t limit = 40) const;

  bool beginUpload(const String& clientFilename, String& storedPath);
  bool writeUploadChunk(const uint8_t* data, size_t length);
  bool finishUpload();
  void abortUpload();
  bool deleteFile(const String& requestedPath);
  File openRead(const String& requestedPath) const;
  String contentTypeFor(const String& requestedPath) const;

 private:
  static constexpr int8_t kSdCs = 5;
  static constexpr int8_t kSdSck = 18;
  static constexpr int8_t kSdMiso = 19;
  static constexpr int8_t kSdMosi = 23;
  static constexpr uint32_t kSdFrequency = 4000000;
  static constexpr uint32_t kReserveBytes = 32768;
  static constexpr uint8_t kMaxListPageSize = 40;

  SPIClass spi_;
  File uploadFile_;
  String uploadPath_;
  String uploadTempPath_;
  bool ready_ = false;
  bool uploadOpen_ = false;
  String state_ = "NOT FOUND";
  String detail_ = "Waiting for microSD";
  uint32_t activeFrequency_ = 0;

  bool runReadWriteTest();

  bool ensureDirectories();
  void cleanupTemporaryFiles(const char* directoryPath);
  String sanitizeFilename(const String& input) const;
  bool isAllowedMediaFilename(const String& filename) const;
  bool isImageFilename(const String& filename) const;
  bool isValidMediaPath(const String& path) const;
  String mediaDirectoryFor(const String& filename) const;
};
