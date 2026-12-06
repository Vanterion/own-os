#include "sd_media_storage.h"

namespace {
String uint64String(uint64_t value) {
  char buffer[24];
  snprintf(buffer, sizeof(buffer), "%llu",
           static_cast<unsigned long long>(value));
  return String(buffer);
}
}

SDMediaStorage::SDMediaStorage() : spi_(VSPI) {}

bool SDMediaStorage::begin() {
  if (ready_ && SD.cardType() != CARD_NONE) return true;
  ready_ = false;

  const uint32_t frequencies[] = {4000000UL, 1000000UL, 400000UL};
  bool cardResponded = false;
  for (uint8_t attempt = 0; attempt < 3; ++attempt) {
    SD.end();
    spi_.end();
    pinMode(kSdCs, OUTPUT);
    digitalWrite(kSdCs, HIGH);
    spi_.begin(kSdSck, kSdMiso, kSdMosi, kSdCs);

    Serial.printf("[MEDIA] SD probe %u/3 at %lu Hz\n",
                  static_cast<unsigned int>(attempt + 1),
                  static_cast<unsigned long>(frequencies[attempt]));
    if (!SD.begin(kSdCs, spi_, frequencies[attempt])) {
      const bool noCard = SD.cardType() == CARD_NONE;
      SD.end();
      state_ = noCard ? "NOT FOUND" : "MOUNT ERROR";
      detail_ = noCard ? "No card response" : "Filesystem mount failed";
      continue;
    }
    if (SD.cardType() == CARD_NONE) {
      SD.end();
      state_ = "NOT FOUND";
      detail_ = "Card not detected";
      continue;
    }

    cardResponded = true;
    activeFrequency_ = frequencies[attempt];
    if (!ensureDirectories()) {
      state_ = "MOUNT ERROR";
      detail_ = "Cannot create VANTERION media folders";
      SD.end();
      continue;
    }
    if (!runReadWriteTest()) {
      state_ = "MOUNT ERROR";
      detail_ = "Read/write self-test failed";
      SD.end();
      continue;
    }

    ready_ = true;
    state_ = "FOUND";
    detail_ = "Card mounted and read/write test passed";
    Serial.printf("[MEDIA] microSD FOUND at %lu Hz: %llu MB\n",
                  static_cast<unsigned long>(activeFrequency_),
                  static_cast<unsigned long long>(SD.totalBytes() / (1024ULL * 1024ULL)));
    return true;
  }

  if (!cardResponded && state_ != "MOUNT ERROR") {
    state_ = "NOT FOUND";
    detail_ = "No microSD card detected on configured SPI pins";
  }
  Serial.printf("[MEDIA] %s: %s; retry in 5 seconds.\n",
                state_.c_str(), detail_.c_str());
  return false;
}

bool SDMediaStorage::runReadWriteTest() {
  static const char testPath[] = "/VANTERION/.sd_diagnostic.tmp";
  static const uint8_t testData[] = {0x56, 0x41, 0x4E, 0x54, 0x45, 0x52, 0x49, 0x4F, 0x4E};
  if (SD.exists(testPath) && !SD.remove(testPath)) return false;

  File output = SD.open(testPath, FILE_WRITE);
  if (!output) return false;
  const size_t written = output.write(testData, sizeof(testData));
  output.flush();
  output.close();
  if (written != sizeof(testData)) {
    SD.remove(testPath);
    return false;
  }

  File input = SD.open(testPath, FILE_READ);
  if (!input) {
    SD.remove(testPath);
    return false;
  }
  bool matches = input.size() == sizeof(testData);
  for (size_t i = 0; matches && i < sizeof(testData); ++i) {
    if (input.read() != testData[i]) matches = false;
  }
  input.close();
  const bool removed = SD.remove(testPath);
  return matches && removed;
}

bool SDMediaStorage::isReady() const {
  return ready_ && SD.cardType() != CARD_NONE;
}

bool SDMediaStorage::ensureDirectories() {
  if (!SD.exists("/VANTERION") && !SD.mkdir("/VANTERION")) return false;
  if (!SD.exists("/VANTERION/MEDIA") && !SD.mkdir("/VANTERION/MEDIA")) return false;
  if (!SD.exists("/VANTERION/MEDIA/IMAGES") &&
      !SD.mkdir("/VANTERION/MEDIA/IMAGES")) return false;
  if (!SD.exists("/VANTERION/MEDIA/VIDEOS") &&
      !SD.mkdir("/VANTERION/MEDIA/VIDEOS")) return false;
  const bool directoriesReady = SD.exists("/VANTERION/MEDIA/IMAGES") &&
                                SD.exists("/VANTERION/MEDIA/VIDEOS");
  if (directoriesReady) {
    cleanupTemporaryFiles("/VANTERION/MEDIA/IMAGES");
    cleanupTemporaryFiles("/VANTERION/MEDIA/VIDEOS");
  }
  return directoriesReady;
}

void SDMediaStorage::cleanupTemporaryFiles(const char* directoryPath) {
  File directory = SD.open(directoryPath);
  if (!directory || !directory.isDirectory()) return;
  File entry = directory.openNextFile();
  while (entry) {
    bool removeTemporary = false;
    String name = String(entry.name());
    const int slash = name.lastIndexOf('/');
    if (slash >= 0) name = name.substring(slash + 1);
    if (!entry.isDirectory() && name.endsWith(".part")) removeTemporary = true;
    const String fullPath = String(directoryPath) + "/" + name;
    entry.close();
    if (removeTemporary) SD.remove(fullPath);
    entry = directory.openNextFile();
  }
  directory.close();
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

bool SDMediaStorage::isImageFilename(const String& filename) const {
  const int dot = filename.lastIndexOf('.');
  if (dot < 1 || dot == static_cast<int>(filename.length()) - 1) return false;
  String ext = filename.substring(dot + 1);
  ext.toLowerCase();
  return ext == "jpg" || ext == "jpeg" || ext == "png" ||
         ext == "bmp" || ext == "gif";
}

bool SDMediaStorage::isAllowedMediaFilename(const String& filename) const {
  if (isImageFilename(filename)) return true;
  const int dot = filename.lastIndexOf('.');
  if (dot < 1 || dot == static_cast<int>(filename.length()) - 1) return false;
  String ext = filename.substring(dot + 1);
  ext.toLowerCase();
  return ext == "mp4" || ext == "mov" || ext == "m4v";
}

String SDMediaStorage::mediaDirectoryFor(const String& filename) const {
  return isImageFilename(filename) ? "/VANTERION/MEDIA/IMAGES"
                                   : "/VANTERION/MEDIA/VIDEOS";
}

bool SDMediaStorage::isValidMediaPath(const String& path) const {
  if (path.length() < 2 || path.length() > 120) return false;
  const bool imagePath = path.startsWith("/VANTERION/MEDIA/IMAGES/");
  const bool videoPath = path.startsWith("/VANTERION/MEDIA/VIDEOS/");
  if (!imagePath && !videoPath) return false;

  const int slash = path.lastIndexOf('/');
  if (slash < 0 || slash == static_cast<int>(path.length()) - 1) return false;
  const String filename = path.substring(slash + 1);
  if (sanitizeFilename(filename) != filename || !isAllowedMediaFilename(filename)) return false;
  return (imagePath && isImageFilename(filename)) ||
         (videoPath && !isImageFilename(filename));
}

bool SDMediaStorage::beginUpload(const String& clientFilename, String& storedPath) {
  storedPath = "";
  if (!isReady() || uploadOpen_) return false;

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
  for (uint16_t suffix = 1; SD.exists(path) && suffix <= 999; ++suffix) {
    candidate = stem + "_" + String(suffix) + extension;
    path = directory + "/" + candidate;
  }
  if (SD.exists(path)) return false;

  const uint64_t total = SD.totalBytes();
  const uint64_t used = SD.usedBytes();
  if (total <= used || total - used <= kReserveBytes) return false;

  uploadPath_ = path;
  uploadTempPath_ = path + ".part";
  if (SD.exists(uploadTempPath_) && !SD.remove(uploadTempPath_)) {
    uploadPath_ = "";
    uploadTempPath_ = "";
    return false;
  }
  uploadFile_ = SD.open(uploadTempPath_, FILE_WRITE);
  if (!uploadFile_) {
    uploadPath_ = "";
    uploadTempPath_ = "";
    return false;
  }
  uploadOpen_ = true;
  storedPath = path;
  return true;
}

bool SDMediaStorage::writeUploadChunk(const uint8_t* data, size_t length) {
  if (!isReady() || !uploadOpen_ || !uploadFile_ || data == nullptr || length == 0) {
    return length == 0 && uploadOpen_;
  }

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

  // Confirm the temporary file is present and has the expected length
  // before making it visible under its final filename.
  File verification = isReady() ? SD.open(uploadTempPath_, FILE_READ) : File();
  const bool verified = verification && verification.size() == written;
  if (verification) verification.close();

  if (written == 0 || !verified || !isReady() || SD.exists(uploadPath_) ||
      !SD.rename(uploadTempPath_, uploadPath_)) {
    if (isReady() && uploadTempPath_.length()) SD.remove(uploadTempPath_);
    uploadPath_ = "";
    uploadTempPath_ = "";
    return false;
  }

  uploadPath_ = "";
  uploadTempPath_ = "";
  return true;
}

void SDMediaStorage::abortUpload() {
  if (uploadFile_) uploadFile_.close();
  if (isReady() && uploadTempPath_.length()) SD.remove(uploadTempPath_);
  uploadOpen_ = false;
  uploadPath_ = "";
  uploadTempPath_ = "";
}

String SDMediaStorage::statusJson() const {
  if (!isReady()) {
    return String("{\"ready\":false,\"state\":\"") + state_ +
           "\",\"detail\":\"" + detail_ +
           "\",\"frequency\":" + String(activeFrequency_) +
           ",\"totalBytes\":0,\"usedBytes\":0,\"freeBytes\":0}";
  }
  const uint64_t total = SD.totalBytes();
  const uint64_t used = SD.usedBytes();
  const uint64_t freeBytes = total > used ? total - used : 0;
  return String("{\"ready\":true,\"state\":\"FOUND\",\"detail\":\"") +
         detail_ + "\",\"frequency\":" + String(activeFrequency_) +
         ",\"totalBytes\":" + uint64String(total) +
         ",\"usedBytes\":" + uint64String(used) +
         ",\"freeBytes\":" + uint64String(freeBytes) + "}";
}

String SDMediaStorage::listJson(uint16_t offset, uint8_t limit) const {
  if (!isReady()) return "{\"ready\":false,\"total\":0,\"files\":[]}";
  if (limit == 0 || limit > kMaxListPageSize) limit = kMaxListPageSize;

  String json = "{\"ready\":true,\"offset\":" + String(offset) +
                ",\"limit\":" + String(limit) + ",\"total\":";
  const char* directories[] = {
    "/VANTERION/MEDIA/IMAGES",
    "/VANTERION/MEDIA/VIDEOS"
  };
  uint32_t totalCount = 0;
  uint32_t emitted = 0;
  String fileItems;

  for (uint8_t d = 0; d < 2; ++d) {
    File directory = SD.open(directories[d]);
    if (!directory || !directory.isDirectory()) continue;
    File entry = directory.openNextFile();
    while (entry) {
      if (!entry.isDirectory()) {
        String name = String(entry.name());
        const int lastSlash = name.lastIndexOf('/');
        if (lastSlash >= 0) name = name.substring(lastSlash + 1);
        if (isAllowedMediaFilename(name)) {
          if (totalCount >= offset && emitted < limit) {
            if (emitted) fileItems += ",";
            const String path = String(directories[d]) + "/" + name;
            fileItems += "{\"name\":\"" + name + "\",\"path\":\"" + path +
                         "\",\"size\":" + uint64String(entry.size()) +
                         ",\"kind\":\"" + (d == 0 ? "image" : "video") + "\"}";
            ++emitted;
          }
          ++totalCount;
        }
      }
      entry.close();
      entry = directory.openNextFile();
    }
    directory.close();
  }

  json += String(totalCount) + ",\"files\":[" + fileItems + "]}";
  return json;
}

bool SDMediaStorage::deleteFile(const String& requestedPath) {
  if (!isReady() || !isValidMediaPath(requestedPath)) return false;
  if (!SD.exists(requestedPath)) return false;
  return SD.remove(requestedPath);
}

File SDMediaStorage::openRead(const String& requestedPath) const {
  if (!isReady() || !isValidMediaPath(requestedPath) ||
      !SD.exists(requestedPath)) return File();
  File file = SD.open(requestedPath, FILE_READ);
  if (!file || file.isDirectory()) {
    if (file) file.close();
    return File();
  }
  return file;
}

String SDMediaStorage::contentTypeFor(const String& requestedPath) const {
  const int dot = requestedPath.lastIndexOf('.');
  if (dot < 0) return "application/octet-stream";
  String ext = requestedPath.substring(dot + 1);
  ext.toLowerCase();
  if (ext == "jpg" || ext == "jpeg") return "image/jpeg";
  if (ext == "png") return "image/png";
  if (ext == "bmp") return "image/bmp";
  if (ext == "gif") return "image/gif";
  if (ext == "mp4" || ext == "m4v") return "video/mp4";
  if (ext == "mov") return "video/quicktime";
  return "application/octet-stream";
}
