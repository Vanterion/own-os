#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include "../system/storage_manager.h"
#include "../audio/audio_manager.h"

// Local-only setup portal with authenticated firmware upload.
class WebConfigService {
 public:
  WebConfigService(StorageManager& storage, AudioManager& audio);
  bool begin();
  void update();
  String accessPointName() const;
  String accessPointPassword() const;

 private:
  StorageManager& storage_;
  AudioManager& audio_;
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
  void handleAudioTest();
  void handleFirmwareUpload();
  void handleFirmwareUploadData();
};
