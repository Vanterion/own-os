#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include "../system/storage_manager.h"

// Local-only setup portal with authenticated firmware upload.
class WebConfigService {
 public:
  explicit WebConfigService(StorageManager& storage);
  bool begin();
  void update();
  String accessPointName() const;
  String accessPointPassword() const;

 private:
  StorageManager& storage_;
  WebServer server_;
  String apName_;
  String apPassword_;
  bool updateStarted_ = false;
  bool updateSucceeded_ = false;
  size_t uploadedBytes_ = 0;

  bool authenticate();
  void configureRoutes();
  void handleRoot();
  void handleStatus();
  void handleAudioSetting();
  void handleFirmwareUpload();
  void handleFirmwareUploadData();
};
