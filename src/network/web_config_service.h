#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include "../system/storage_manager.h"
#include "../audio/audio_manager.h"
#include "../storage/sd_media_storage.h"

class WebConfigService {
 public:
  WebConfigService(StorageManager& storage, AudioManager& audio);
  bool begin();
  void update();
  String accessPointName() const;
  String accessPointPassword() const;
  String mediaStatusJson() const;
  String mediaListJson(uint16_t offset = 0, uint8_t limit = 5) const;

 private:
  StorageManager& storage_;
  AudioManager& audio_;
  SDMediaStorage mediaStorage_;
  WebServer server_;
  String apName_;
  String apPassword_;
  bool updateStarted_ = false;
  bool updateSucceeded_ = false;
  String updateError_;
  size_t uploadedBytes_ = 0;
  bool mediaUploadFailed_ = false;
  bool mediaUploadSucceeded_ = false;
  String mediaUploadError_;
  String mediaUploadPath_;
  bool mdnsStarted_ = false;
  bool previousStaConnected_ = false;
  uint32_t lastSdRetryMs_ = 0;

  bool authenticate();
  void configureRoutes();
  void handleRoot();
  void handleStatus();
  void handleAudioSetting();
  void handleAudioTest();
  void handlePlayerPlay();
  void handlePlayerStop();
  void handlePlayerStatus();
  void handleNetworkSetting();
  void handleMediaStatus();
  void handleMediaList();
  void handleMediaDelete();
  void handleMediaDownload();
  void handleMediaUpload();
  void handleMediaUploadData();
  void handleFirmwareUpload();
  void handleFirmwareUploadData();
};
