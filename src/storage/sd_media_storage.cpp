#include "sd_media_storage.h"

namespace {
String uint64String(uint64_t value) {
  char buffer[24];
  snprintf(buffer, sizeof(buffer), "%llu", static_cast<unsigned long long>(value));
  return String(buffer);
}
}

SDMediaStorage::SDMediaStorage() : spi_(VSPI) {}

bool SDMediaStorage::begin() {
  if (ready_) return true;
  pinMode(kSdCs, OUTPUT);
  digitalWrite(kSdCs, HIGH);
  spi_.begin(kSdSck, kSdMiso, kSdMosi, kSdCs);

  if (!SD.begin(kSdCs, spi_, kSdFrequency)) {
    Serial.println("[MEDIA] microSD mount failed.");
    return false;
  }
  if (SD.cardType() == CARD_NONE) {
    Serial.println("[MEDIA] No microSD card detected.");
    SD.end();
    return false;
  }
  if (!ensureDirectories()) {
    Serial.println("[MEDIA] Could not create media directories.");
    SD.end();
    return false;
  }

  ready_ = true;
  Serial.printf("[MEDIA] microSD ready: %llu MB\n",
                static_cast<unsigned long long>(SD.totalBytes() / (1024ULL * 1024ULL)));
  return true;
}

bool SDMediaStorage::isReady() const { return ready_; }

bool SDMediaStorage::ensureDirectories() {
  if (!SD.exists("/VANTERION")) SD.mkdir("/VANTERION");
  if (!SD.exists("/VANTERION/MEDIA")) SD.mkdir("/VANTERION/MEDIA");
  if (!SD.exists("/VANTERION/MEDIA/IMAGES")) SD.mkdir("/VANTERION/MEDIA/IMAGES");
  if (!SD.exists("/VANTERION/MEDIA/VIDEOS")) SD.mkdir("/VANTERION/MEDIA/VIDEOS");
  return SD.exists("/VANTERION/MEDIA/IMAGES") &&
         SD.exists("/VANTERION/MEDIA/VIDEOS");
}

String SDMediaStorage::sanitizeFilename(const String& input) const {
  String source = input;
  const int slash = source.lastIndexOf('/');
  const int backslash = source.lastIndexOf('\\');
  const int cut = slash > backslash ? slash : backslash;
  if (cut >= 0) source = source.substring(cut + 1);

  String safe;
  safe.reserve(64);
  for (size_t i = 0; i < source.length() && safe.length() < 64; ++i) {
    const char c = source[i];
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.') {
      safe += c;
    } else if (c == ' ' || c == '(' || c == ')') {
      safe += '_';
    }
  }
  while (safe.startsWith(".")) safe.remove(0, 1);
  if (safe.length() == 0 || safe == "." || safe == "..") return String();
  return safe;
}

bool SDMediaStorage::isAllowedMediaFilename(const String& filename) const {
  const int dot = filename.lastIndexOf('.');
  if (dot < 1 || dot == static_cast<int>(filename.length()) - 1) return false;
  String ext = filename.substring(dot + 1);
  ext.toLowerCase();
  return ext == "jpg" || ext == "jpeg" || ext == "png" || ext == "bmp" ||
         ext == "gif" || ext == "mp4" || ext == "mov" || ext == "m4v";
}

String SDMediaStorage::mediaDirectoryFor(const String& filename) const {
  const int dot = filename.lastIndexOf('.');
  String ext = dot >= 0 ? filename.substring(dot + 1) : String();
  ext.toLowerCase();
  if (ext == "jpg" || ext == "jpeg" || ext == "png" ||
      ext == "bmp" || ext == "gif") {
    return "/VANTERION/MEDIA/IMAGES";
  }
  return "/VANTERION/MEDIA/VIDEOS";
}

bool SDMediaStorage::beginUpload(const String& clientFilename, String& storedPath) {
  storedPath = "";
  if (!ready_ || uploadOpen_) return false;
  const String filename = sanitizeFilename(clientFilename);
  if (!isAllowedMediaFilename(filename)) return false;

  const String directory = mediaDirectoryFor(filename);
  String stem = filename;
  String extension;
  const int dot = filename.lastIndexOf('.');
  if (dot >= 0) {
    stem = filename.substring(0, dot);
    extension = filename.substring(dot);
  }

  String candidate = filename;
  String path = directory + "/" + candidate;
  for (uint8_t suffix = 1; SD.exists(path) && suffix < 100; ++suffix) {
    candidate = stem + "_" + String(suffix) + extension;
    path = directory + "/" + candidate;
  }
  if (SD.exists(path)) return false;

  uploadFile_ = SD.open(path, FILE_WRITE);
  if (!uploadFile_) return false;
  uploadPath_ = path;
  uploadOpen_ = true;
  storedPath = path;
  return true;
}

bool SDMediaStorage::writeUploadChunk(const uint8_t* data, size_t length) {
  if (!ready_ || !uploadOpen_ || !uploadFile_ || data == nullptr) return false;
  const uint64_t total = SD.totalBytes();
  const uint64_t used = SD.usedBytes();
  const uint64_t freeBytes = total > used ? total - used : 0;
  if (freeBytes < static_cast<uint64_t>(length) + kReserveBytes) return false;
  return uploadFile_.write(data, length) == length;
}

bool SDMediaStorage::finishUpload() {
  if (!uploadOpen_ || !uploadFile_) return false;
  uploadFile_.flush();
  const size_t written = uploadFile_.size();
  uploadFile_.close();
  uploadOpen_ = false;
  if (written == 0) {
    SD.remove(uploadPath_);
    uploadPath_ = "";
    return false;
  }
  uploadPath_ = "";
  return true;
}

void SDMediaStorage::abortUpload() {
  if (uploadFile_) uploadFile_.close();
  if (ready_ && uploadPath_.length()) SD.remove(uploadPath_);
  uploadOpen_ = false;
  uploadPath_ = "";
}

String SDMediaStorage::statusJson() const {
  if (!ready_) return "{\"ready\":false,\"totalBytes\":0,\"usedBytes\":0,\"freeBytes\":0}";
  const uint64_t total = SD.totalBytes();
  const uint64_t used = SD.usedBytes();
  const uint64_t freeBytes = total > used ? total - used : 0;
  return String("{\"ready\":true,\"totalBytes\":") + uint64String(total) +
         ",\"usedBytes\":" + uint64String(used) +
         ",\"freeBytes\":" + uint64String(freeBytes) + "}";
}

String SDMediaStorage::listJson() const {
  if (!ready_) return "{\"ready\":false,\"files\":[]}";
  String json = "{\"ready\":true,\"files\":[";
  const char* directories[] = {
    "/VANTERION/MEDIA/IMAGES",
    "/VANTERION/MEDIA/VIDEOS"
  };
  uint8_t count = 0;
  for (uint8_t d = 0; d < 2 && count < 40; ++d) {
    File directory = SD.open(directories[d]);
    if (!directory || !directory.isDirectory()) continue;
    File entry = directory.openNextFile();
    while (entry && count < 40) {
      if (!entry.isDirectory()) {
        String name = String(entry.name());
        const int lastSlash = name.lastIndexOf('/');
        if (lastSlash >= 0) name = name.substring(lastSlash + 1);
        if (isAllowedMediaFilename(name)) {
          if (count) json += ",";
          const String path = String(directories[d]) + "/" + name;
          json += "{\"name\":\"" + name + "\",\"path\":\"" + path +
                  "\",\"size\":" + uint64String(entry.size()) +
                  ",\"kind\":\"" + (d == 0 ? "image" : "video") + "\"}";
          ++count;
        }
      }
      entry.close();
      entry = directory.openNextFile();
    }
    directory.close();
  }
  json += "]}";
  return json;
}

bool SDMediaStorage::deleteFile(const String& requestedPath) {
  if (!ready_ || requestedPath.length() > 120) return false;
  const bool inImages = requestedPath.startsWith("/VANTERION/MEDIA/IMAGES/");
  const bool inVideos = requestedPath.startsWith("/VANTERION/MEDIA/VIDEOS/");
  if (!inImages && !inVideos) return false;

  const int slash = requestedPath.lastIndexOf('/');
  if (slash < 0 || slash == static_cast<int>(requestedPath.length()) - 1) return false;
  const String filename = requestedPath.substring(slash + 1);
  if (sanitizeFilename(filename) != filename || !isAllowedMediaFilename(filename)) return false;

  const String expected = String(inImages ? "/VANTERION/MEDIA/IMAGES/" :
                                           "/VANTERION/MEDIA/VIDEOS/") + filename;
  if (requestedPath != expected || !SD.exists(expected)) return false;
  return SD.remove(expected);
}
