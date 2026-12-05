#include "web_config_service.h"

#include <WiFi.h>
#include <Update.h>

namespace {
constexpr uint16_t kWebPort = 80;

const char kIndexHtml[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>VANTERION OS Config</title>
<style>
:root{color-scheme:dark;font-family:Arial,sans-serif;background:#09090d;color:#f5f5f7}
body{max-width:620px;margin:0 auto;padding:28px 18px}
header{margin:12px 0 28px}h1{font-size:24px;letter-spacing:1px;margin-bottom:6px}
p,.muted{color:#9b9ba8}.card{background:#15151d;border:1px solid #292936;border-radius:16px;padding:18px;margin:14px 0}
.row{display:flex;align-items:center;justify-content:space-between;gap:12px}
button,input{font:inherit;border-radius:10px;padding:12px}
button{border:0;background:#7357ff;color:white;font-weight:700}
input[type=file]{max-width:100%;background:#22222c}
input[type=range]{width:100%;padding:10px 0;accent-color:#8b75ff}
small{color:#9b9ba8}#status{white-space:pre-wrap}
</style>
</head>
<body>
<header><h1>VANTERION OS</h1><div class="muted">LOCAL DEVICE CONFIGURATION</div></header>
<section class="card"><div class="row"><strong>Device status</strong><small id="version">Loading…</small></div><p id="status">Reading device information…</p></section>
<section class="card">
  <div class="row"><strong>System audio</strong><button id="audio" type="button">Loading…</button></div>
  <div class="row"><strong>Volume</strong><strong id="volumeValue">70%</strong></div>
  <input id="volume" type="range" min="0" max="100" step="1" value="70">
  <p class="muted">Volume is applied in software to PCM audio before output to the onboard amplifier.</p>
  <button id="testSound" type="button">Play test sound</button>
</section>
<section class="card"><strong>Firmware update</strong><p class="muted">Select a compiled ESP32 firmware .bin file. Keep the device powered during installation.</p>
<form id="upload"><input name="firmware" type="file" accept=".bin" required><p><button type="submit">Upload &amp; Install</button></p></form><p id="result" class="muted"></p></section>
<script>
let audioEnabled=true;
let currentVolume=70;
async function refresh(){
  try{
    const r=await fetch('/api/status');
    if(!r.ok)throw Error('Request failed');
    const d=await r.json();
    audioEnabled=d.audioEnabled;
    currentVolume=d.volume;
    document.querySelector('#audio').textContent=audioEnabled?'Sound ON':'Sound OFF';
    document.querySelector('#volume').value=currentVolume;
    document.querySelector('#volumeValue').textContent=currentVolume+'%';
    document.querySelector('#version').textContent=d.version;
    document.querySelector('#status').textContent='Uptime: '+d.uptime+' s\nFree heap: '+d.freeHeap+' bytes\nWi-Fi: Setup access point';
  }catch(e){document.querySelector('#status').textContent='Unable to read device status.'}
}
document.querySelector('#audio').onclick=async()=>{
  const r=await fetch('/api/audio?enabled='+(audioEnabled?'0':'1'),{method:'POST'});
  if(r.ok)refresh();
};
document.querySelector('#testSound').onclick=async()=>{
  const b=document.querySelector('#testSound');b.textContent='Playing…';
  const r=await fetch('/api/audio/test',{method:'POST'});
  b.textContent=r.ok?'Play test sound':await r.text();
};
document.querySelector('#volume').onchange=async e=>{
  const value=Number(e.target.value);
  const r=await fetch('/api/audio?volume='+value,{method:'POST'});
  if(r.ok){currentVolume=value;document.querySelector('#volumeValue').textContent=value+'%';}
};
document.querySelector('#upload').onsubmit=async e=>{
  e.preventDefault();
  const f=e.target.querySelector('input[type=file]').files[0];
  if(!f)return;
  const b=document.querySelector('#result');b.textContent='Uploading…';
  const data=new FormData();data.append('firmware',f);
  try{const r=await fetch('/update',{method:'POST',body:data});b.textContent=await r.text();}
  catch(err){b.textContent='Connection lost. The device may be restarting.'}
};
refresh();
</script>
</body></html>
)HTML";
}

WebConfigService::WebConfigService(StorageManager& storage, AudioManager& audio)
    : storage_(storage), audio_(audio), server_(kWebPort) {}

bool WebConfigService::begin() {
  WiFi.mode(WIFI_AP);
  const uint64_t mac = ESP.getEfuseMac();
  char suffix[7];
  snprintf(suffix, sizeof(suffix), "%06llX",
           static_cast<unsigned long long>(mac & 0xFFFFFFULL));
  apName_ = String("VANTERION-SETUP-") + suffix;
  apPassword_ = storage_.getString("web_pass", String());
  if (apPassword_.length() < 16) {
    static const char alphabet[] = "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz23456789";
    apPassword_ = "";
    for (uint8_t i = 0; i < 20; ++i) {
      apPassword_ += alphabet[esp_random() % (sizeof(alphabet) - 1)];
    }
    if (!storage_.putString("web_pass", apPassword_)) {
      Serial.println("[WEB] Could not persist portal password.");
      return false;
    }
  }

  if (!WiFi.softAP(apName_.c_str(), apPassword_.c_str())) {
    Serial.println("[WEB] Failed to start setup access point.");
    return false;
  }

  configureRoutes();
  server_.begin();
  Serial.println("[WEB] Setup portal ready.");
  Serial.print("[WEB] Wi-Fi: "); Serial.println(apName_);
  Serial.print("[WEB] Password: "); Serial.println(apPassword_);
  Serial.print("[WEB] Open: http://"); Serial.println(WiFi.softAPIP());
  return true;
}

void WebConfigService::update() { server_.handleClient(); }
String WebConfigService::accessPointName() const { return apName_; }
String WebConfigService::accessPointPassword() const { return apPassword_; }

bool WebConfigService::authenticate() {
  if (server_.authenticate("admin", apPassword_.c_str())) return true;
  server_.requestAuthentication();
  return false;
}

void WebConfigService::configureRoutes() {
  server_.on("/", HTTP_GET, [this]() { handleRoot(); });
  server_.on("/api/status", HTTP_GET, [this]() { handleStatus(); });
  server_.on("/api/audio", HTTP_POST, [this]() { handleAudioSetting(); });
  server_.on("/api/audio/test", HTTP_POST, [this]() { handleAudioTest(); });
  server_.on("/update", HTTP_POST,
    [this]() { handleFirmwareUpload(); },
    [this]() { handleFirmwareUploadData(); });
  server_.onNotFound([this]() {
    if (!authenticate()) return;
    server_.send(404, "text/plain", "Not found");
  });
}

void WebConfigService::handleRoot() {
  if (!authenticate()) return;
  server_.send_P(200, "text/html; charset=utf-8", kIndexHtml);
}

void WebConfigService::handleStatus() {
  if (!authenticate()) return;
  const String json = String("{\"version\":\"0.1.0-dev\",\"uptime\":") +
      String(millis() / 1000UL) + ",\"freeHeap\":" +
      String(ESP.getFreeHeap()) + ",\"audioEnabled\":" +
      (audio_.isEnabled() ? "true" : "false") + ",\"volume\":" +
      String(audio_.volume()) + "}";
  server_.send(200, "application/json", json);
}

void WebConfigService::handleAudioSetting() {
  if (!authenticate()) return;

  if (!server_.hasArg("enabled") && !server_.hasArg("volume")) {
    server_.send(400, "text/plain", "Missing audio setting");
    return;
  }

  if (server_.hasArg("enabled")) {
    const String value = server_.arg("enabled");
    if (value != "0" && value != "1") {
      server_.send(400, "text/plain", "enabled must be 0 or 1");
      return;
    }
    if (!audio_.setEnabled(value == "1")) {
      server_.send(500, "text/plain", "Unable to save audio state");
      return;
    }
  }

  if (server_.hasArg("volume")) {
    const String value = server_.arg("volume");
    if (value.length() == 0 || value.length() > 3) {
      server_.send(400, "text/plain", "volume must be between 0 and 100");
      return;
    }
    const long parsed = value.toInt();
    if (parsed < 0 || parsed > 100 || String(parsed) != value) {
      server_.send(400, "text/plain", "volume must be between 0 and 100");
      return;
    }
    if (!audio_.setVolume(static_cast<uint8_t>(parsed))) {
      server_.send(500, "text/plain", "Unable to save volume");
      return;
    }
  }

  const String json = String("{\"audioEnabled\":") +
      (audio_.isEnabled() ? "true" : "false") + ",\"volume\":" +
      String(audio_.volume()) + "}";
  server_.send(200, "application/json", json);
}

void WebConfigService::handleAudioTest() {
  if (!authenticate()) return;
  if (!audio_.isReady()) {
    server_.send(503, "text/plain", "Audio output is not ready");
    return;
  }
  if (!audio_.isEnabled()) {
    server_.send(409, "text/plain", "Turn sound on before testing");
    return;
  }
  if (!audio_.playTestTone()) {
    server_.send(500, "text/plain", "Unable to play test sound");
    return;
  }
  server_.send(200, "text/plain", "Test sound played");
}

void WebConfigService::handleFirmwareUpload() {
  if (!authenticate()) return;
  if (Update.hasError() || !updateSucceeded_) {
    server_.send(500, "text/plain",
                 "Firmware update failed. Check the selected partition scheme and .bin file.");
    return;
  }
  server_.send(200, "text/plain", "Firmware installed. Restarting device…");
  delay(500);
  ESP.restart();
}

void WebConfigService::handleFirmwareUploadData() {
  if (!authenticate()) return;
  HTTPUpload& upload = server_.upload();

  if (upload.status == UPLOAD_FILE_START) {
    updateStarted_ = false;
    updateSucceeded_ = false;
    uploadedBytes_ = 0;
    if (!upload.filename.endsWith(".bin")) {
      Serial.println("[OTA] Rejected non-BIN upload.");
      return;
    }
    updateStarted_ = Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH);
    if (!updateStarted_) Update.printError(Serial);
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (updateStarted_) {
      const size_t written = Update.write(upload.buf, upload.currentSize);
      uploadedBytes_ += written;
      if (written != upload.currentSize) Update.printError(Serial);
    }
  } else if (upload.status == UPLOAD_FILE_END) {
    if (updateStarted_) {
      updateSucceeded_ = Update.end(true) && !Update.hasError();
      if (updateSucceeded_) {
        Serial.print("[OTA] Firmware received: ");
        Serial.print(uploadedBytes_);
        Serial.println(" bytes.");
      } else {
        Update.printError(Serial);
      }
    }
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    if (updateStarted_) Update.abort();
    updateStarted_ = false;
    updateSucceeded_ = false;
    Serial.println("[OTA] Upload aborted.");
  }
}
