#include "web_config_service.h"

#include <WiFi.h>
#include <ESPmDNS.h>
#include <Update.h>

namespace {
constexpr uint16_t kWebPort = 80;

const char kIndexHtml[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#09090d">
<title>VANTERION OS</title>
<style>
:root{color-scheme:dark;font-family:Arial,sans-serif;background:#09090d;color:#f5f5f7}
*{box-sizing:border-box}body{max-width:720px;margin:0 auto;padding:24px 16px}
header{margin:10px 0 24px}h1{font-size:24px;letter-spacing:1px;margin:0 0 6px}
p,.muted,small{color:#9b9ba8}.card{background:#15151d;border:1px solid #292936;border-radius:16px;padding:17px;margin:13px 0}
.row{display:flex;align-items:center;justify-content:space-between;gap:12px}
button,input{font:inherit;border-radius:10px;padding:11px}
button{border:0;background:#7357ff;color:white;font-weight:700;cursor:pointer}
button.secondary{background:#292936;color:#eee}button.danger{background:#7c303b}
input[type=text],input[type=password]{width:100%;background:#22222c;border:1px solid #3a3a49;color:#fff;margin:7px 0}
input[type=file]{max-width:100%;width:100%;background:#22222c;border:1px solid #3a3a49}
input[type=range]{width:100%;padding:10px 0;accent-color:#8b75ff}
progress{width:100%;height:12px;accent-color:#8b75ff}
.file{display:flex;align-items:center;gap:10px;padding:11px 0;border-top:1px solid #292936}
.file .meta{flex:1;min-width:0}.file .name{overflow-wrap:anywhere}.file small{display:block;margin-top:4px}
#status{white-space:pre-wrap}.hint{font-size:12px;line-height:1.5}
</style>
</head>
<body>
<header><h1>VANTERION OS</h1><div class="muted">LOCAL DEVICE PORTAL</div></header>

<section class="card">
 <div class="row"><strong>Device status</strong><small id="version">Loading…</small></div>
 <p id="status">Reading device information…</p>
</section>

<section class="card">
 <strong>iPhone Hotspot</strong>
 <p class="hint">Connect the ESP32 to your iPhone Personal Hotspot. The hotspot must support 2.4 GHz. Save the hotspot name and password here while connected to the VANTERION setup Wi-Fi.</p>
 <form id="networkForm">
  <label for="ssid">Hotspot name (SSID)</label>
  <input id="ssid" name="ssid" type="text" maxlength="32" autocomplete="off" required>
  <label for="wifiPassword">Hotspot password</label>
  <input id="wifiPassword" name="password" type="password" minlength="8" maxlength="63" autocomplete="new-password" required>
  <button type="submit">Save Wi-Fi &amp; connect</button>
 </form>
 <p id="networkResult" class="hint">After saving, turn on Personal Hotspot and open http://vanterion.local from Safari.</p>
</section>

<section class="card">
 <div class="row"><strong>System audio</strong><button id="audio" type="button">Loading…</button></div>
 <div class="row"><strong>Volume</strong><strong id="volumeValue">70%</strong></div>
 <input id="volume" type="range" min="0" max="100" step="1" value="70">
 <p class="muted hint">Volume is applied in software to PCM audio before output to the onboard amplifier.</p>
 <button id="testSound" type="button">Play test sound</button>
</section>

<section class="card">
 <div class="row"><strong>Media storage</strong><small id="sdState">Checking…</small></div>
 <p id="sdSummary" class="muted">Checking microSD card…</p>
 <form id="mediaUpload">
  <input id="mediaFile" type="file" accept="image/jpeg,image/png,image/bmp,image/gif,video/mp4,video/quicktime,video/x-m4v" required>
  <p><button id="uploadButton" type="submit">Upload to microSD</button></p>
 </form>
 <progress id="progress" value="0" max="100" hidden></progress>
 <p id="uploadResult" class="hint" aria-live="polite"></p>
 <div class="row"><strong>Saved files</strong><button class="secondary" id="refreshFiles" type="button">Refresh</button></div>
 <div id="files" class="hint">No files loaded.</div>
</section>

<section class="card">
 <strong>Firmware update</strong>
 <p class="muted hint">Select a compiled ESP32 firmware .bin file. Keep the device powered during installation.</p>
 <form id="firmwareUpload"><input name="firmware" type="file" accept=".bin" required><p><button type="submit">Upload &amp; Install</button></p></form>
 <p id="firmwareResult" class="muted hint"></p>
</section>

<script>
let audioEnabled=true;
function formatBytes(n){if(n<1024)return n+' B';if(n<1048576)return (n/1024).toFixed(1)+' KB';if(n<1073741824)return (n/1048576).toFixed(1)+' MB';return (n/1073741824).toFixed(2)+' GB';}
async function refresh(){
 try{
  const r=await fetch('/api/status');if(!r.ok)throw Error('Request failed');const d=await r.json();
  audioEnabled=d.audioEnabled;document.querySelector('#audio').textContent=audioEnabled?'Sound ON':'Sound OFF';
  document.querySelector('#volume').value=d.volume;document.querySelector('#volumeValue').textContent=d.volume+'%';
  document.querySelector('#version').textContent=d.version;
  document.querySelector('#status').textContent='Uptime: '+d.uptime+' s\nFree heap: '+d.freeHeap+' bytes\nWi-Fi STA: '+(d.staConnected?'Connected':'Not connected')+'\nDevice address: '+(d.staConnected?d.staIP:'vanterion.local');
  const s=d.sd;document.querySelector('#sdState').textContent=s.ready?'READY':'NOT READY';
  document.querySelector('#sdSummary').textContent=s.ready?'Used '+formatBytes(s.usedBytes)+' · Free '+formatBytes(s.freeBytes)+' · Total '+formatBytes(s.totalBytes):'Insert a microSD card and restart the device.';
 }catch(e){document.querySelector('#status').textContent='Unable to read device status.'}
}
document.querySelector('#audio').onclick=async()=>{const r=await fetch('/api/audio?enabled='+(audioEnabled?'0':'1'),{method:'POST'});if(r.ok)refresh();};
document.querySelector('#testSound').onclick=async()=>{const b=document.querySelector('#testSound');b.textContent='Playing…';const r=await fetch('/api/audio/test',{method:'POST'});b.textContent=r.ok?'Play test sound':await r.text();};
document.querySelector('#volume').onchange=async e=>{const value=Number(e.target.value);const r=await fetch('/api/audio?volume='+value,{method:'POST'});if(r.ok)document.querySelector('#volumeValue').textContent=value+'%';};
document.querySelector('#networkForm').onsubmit=async e=>{
 e.preventDefault();const b=document.querySelector('#networkResult');b.textContent='Saving Wi-Fi settings…';
 const body=new URLSearchParams({ssid:document.querySelector('#ssid').value.trim(),password:document.querySelector('#wifiPassword').value});
 try{const r=await fetch('/api/network',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});
 b.textContent=r.ok?'Saved. Turn on iPhone Personal Hotspot. Wait for the device to connect, then open http://vanterion.local.':await r.text();}
 catch(err){b.textContent='Could not save Wi-Fi settings.'}
};
async function refreshFiles(){
 const box=document.querySelector('#files');box.textContent='Loading…';
 try{
  const r=await fetch('/api/media/list');if(!r.ok)throw Error(await r.text());const d=await r.json();
  if(!d.ready){box.textContent='microSD is not ready.';return;}
  box.innerHTML='';
  if(!d.files.length){box.textContent='No media files yet.';return;}
  d.files.forEach(f=>{
   const row=document.createElement('div');row.className='file';
   const icon=document.createElement('span');icon.textContent=f.kind==='video'?'▶':'▧';
   const meta=document.createElement('div');meta.className='meta';
   const name=document.createElement('div');name.className='name';name.textContent=f.name;
   const size=document.createElement('small');size.textContent=f.kind.toUpperCase()+' · '+formatBytes(f.size);
   meta.append(name,size);
   const del=document.createElement('button');del.className='danger';del.textContent='Delete';
   del.onclick=async()=>{if(!confirm('Delete '+f.name+'?'))return;const body=new URLSearchParams({path:f.path});const response=await fetch('/api/media/delete',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});if(response.ok)refreshFiles();else alert(await response.text());};
   row.append(icon,meta,del);box.append(row);
  });
 }catch(e){box.textContent='Unable to load files.'}
}
document.querySelector('#refreshFiles').onclick=refreshFiles;
document.querySelector('#mediaUpload').onsubmit=e=>{
 e.preventDefault();const file=document.querySelector('#mediaFile').files[0];if(!file)return;
 const progress=document.querySelector('#progress'),result=document.querySelector('#uploadResult'),button=document.querySelector('#uploadButton');
 const data=new FormData();data.append('media',file,file.name);const xhr=new XMLHttpRequest();
 button.disabled=true;progress.hidden=false;progress.value=0;result.textContent='Uploading '+file.name+'…';
 xhr.upload.onprogress=event=>{if(event.lengthComputable)progress.value=Math.round(event.loaded/event.total*100);};
 xhr.onload=()=>{button.disabled=false;try{const d=JSON.parse(xhr.responseText);if(xhr.status>=200&&xhr.status<300){result.textContent='Saved: '+d.path;progress.value=100;document.querySelector('#mediaFile').value='';refresh();}else result.textContent=d.error||xhr.responseText;}catch(e){result.textContent=xhr.responseText||'Upload failed.';}};
 xhr.onerror=()=>{button.disabled=false;result.textContent='Network error. Check the connection and the SD card.';};
 xhr.onabort=()=>{button.disabled=false;result.textContent='Upload cancelled.';};
 xhr.open('POST','/api/media/upload');xhr.send(data);
};
document.querySelector('#firmwareUpload').onsubmit=async e=>{
 e.preventDefault();const f=e.target.querySelector('input[type=file]').files[0];if(!f)return;
 const b=document.querySelector('#firmwareResult');b.textContent='Uploading…';const data=new FormData();data.append('firmware',f);
 try{const r=await fetch('/update',{method:'POST',body:data});b.textContent=await r.text();}
 catch(err){b.textContent='Connection lost. The device may be restarting.'}
};
refresh();refreshFiles();
</script>
</body></html>
)HTML";
}

WebConfigService::WebConfigService(StorageManager& storage, AudioManager& audio)
    : storage_(storage), audio_(audio), mediaStorage_(), server_(kWebPort) {}

bool WebConfigService::begin() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.setAutoReconnect(true);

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

  const String savedSsid = storage_.getString("wifi_ssid", String());
  const String savedPassword = storage_.getString("wifi_pass", String());
  if (savedSsid.length()) {
    WiFi.begin(savedSsid.c_str(), savedPassword.c_str());
    Serial.printf("[NET] Connecting to saved Wi-Fi: %s\n", savedSsid.c_str());
  }

  configureRoutes();
  server_.begin();

  if (!mediaStorage_.begin()) {
    Serial.println("[MEDIA] Local media storage unavailable; web portal will still start.");
  }

  Serial.println("[WEB] Setup portal ready.");
  Serial.print("[WEB] Setup Wi-Fi: "); Serial.println(apName_);
  Serial.print("[WEB] Setup password: "); Serial.println(apPassword_);
  Serial.print("[WEB] Setup URL: http://"); Serial.println(WiFi.softAPIP());
  Serial.println("[NET] After Wi-Fi setup, use http://vanterion.local");
  return true;
}

void WebConfigService::update() {
  server_.handleClient();
  const bool connected = WiFi.status() == WL_CONNECTED;
  if (connected && !mdnsStarted_) {
    mdnsStarted_ = MDNS.begin("vanterion");
    Serial.print("[NET] Wi-Fi connected. Device IP: ");
    Serial.println(WiFi.localIP());
    if (mdnsStarted_) Serial.println("[NET] mDNS: http://vanterion.local");
  } else if (!connected && mdnsStarted_) {
    MDNS.end();
    mdnsStarted_ = false;
  }
  previousStaConnected_ = connected;
}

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
  server_.on("/api/network", HTTP_POST, [this]() { handleNetworkSetting(); });
  server_.on("/api/media/status", HTTP_GET, [this]() { handleMediaStatus(); });
  server_.on("/api/media/list", HTTP_GET, [this]() { handleMediaList(); });
  server_.on("/api/media/delete", HTTP_POST, [this]() { handleMediaDelete(); });
  server_.on("/api/media/upload", HTTP_POST,
    [this]() { handleMediaUpload(); },
    [this]() { handleMediaUploadData(); });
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
  const String json = String("{\"version\":\"0.2.0-dev\",\"uptime\":") +
      String(millis() / 1000UL) + ",\"freeHeap\":" +
      String(ESP.getFreeHeap()) + ",\"audioEnabled\":" +
      (audio_.isEnabled() ? "true" : "false") + ",\"volume\":" +
      String(audio_.volume()) + ",\"staConnected\":" +
      (WiFi.status() == WL_CONNECTED ? "true" : "false") +
      ",\"staIP\":\"" + WiFi.localIP().toString() + "\",\"sd\":" +
      mediaStorage_.statusJson() + "}";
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

void WebConfigService::handleNetworkSetting() {
  if (!authenticate()) return;
  const String ssid = server_.arg("ssid");
  const String password = server_.arg("password");
  if (ssid.length() == 0 || ssid.length() > 32 ||
      password.length() < 8 || password.length() > 63) {
    server_.send(400, "text/plain", "SSID must be 1-32 characters and password 8-63 characters.");
    return;
  }
  if (!storage_.putString("wifi_ssid", ssid) ||
      !storage_.putString("wifi_pass", password)) {
    server_.send(500, "text/plain", "Could not save Wi-Fi credentials.");
    return;
  }
  WiFi.disconnect(false, false);
  WiFi.begin(ssid.c_str(), password.c_str());
  server_.send(200, "application/json", "{\"saved\":true,\"connecting\":true}");
  Serial.printf("[NET] Saved Wi-Fi profile: %s (password hidden)\n", ssid.c_str());
}

void WebConfigService::handleMediaStatus() {
  if (!authenticate()) return;
  server_.send(200, "application/json", mediaStorage_.statusJson());
}

void WebConfigService::handleMediaList() {
  if (!authenticate()) return;
  server_.send(200, "application/json", mediaStorage_.listJson());
}

void WebConfigService::handleMediaDelete() {
  if (!authenticate()) return;
  const String path = server_.arg("path");
  if (!mediaStorage_.deleteFile(path)) {
    server_.send(400, "application/json", "{\"error\":\"Unable to delete file. Check the SD card and path.\"}");
    return;
  }
  server_.send(200, "application/json", "{\"deleted\":true}");
}

void WebConfigService::handleMediaUpload() {
  if (!authenticate()) return;
  if (mediaUploadFailed_ || !mediaUploadSucceeded_) {
    const int status = mediaUploadError_ == "SD card is full or write failed." ? 507 : 400;
    const String message = String("{\"error\":\"") + mediaUploadError_ + "\"}";
    server_.send(status, "application/json", message);
    return;
  }
  server_.send(200, "application/json",
               String("{\"saved\":true,\"path\":\"") + mediaUploadPath_ + "\"}");
}

void WebConfigService::handleMediaUploadData() {
  if (!authenticate()) return;
  HTTPUpload& upload = server_.upload();

  if (upload.status == UPLOAD_FILE_START) {
    mediaUploadFailed_ = false;
    mediaUploadSucceeded_ = false;
    mediaUploadError_ = "";
    mediaUploadPath_ = "";
    if (!mediaStorage_.isReady()) {
      mediaUploadFailed_ = true;
      mediaUploadError_ = "microSD is not ready.";
      return;
    }
    if (!mediaStorage_.beginUpload(upload.filename, mediaUploadPath_)) {
      mediaUploadFailed_ = true;
      mediaUploadError_ = "Unsupported file type, duplicate name limit, or unable to create file.";
      return;
    }
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (!mediaUploadFailed_ &&
        !mediaStorage_.writeUploadChunk(upload.buf, upload.currentSize)) {
      mediaUploadFailed_ = true;
      mediaUploadError_ = "SD card is full or write failed.";
      mediaStorage_.abortUpload();
    }
  } else if (upload.status == UPLOAD_FILE_END) {
    if (!mediaUploadFailed_) {
      mediaUploadSucceeded_ = mediaStorage_.finishUpload();
      if (!mediaUploadSucceeded_) {
        mediaUploadFailed_ = true;
        mediaUploadError_ = "Upload did not finish correctly.";
      }
    }
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    mediaStorage_.abortUpload();
    mediaUploadFailed_ = true;
    mediaUploadSucceeded_ = false;
    mediaUploadError_ = "Upload cancelled.";
  }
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
    if (!upload.filename.endsWith(".bin")) return;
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
        Serial.printf("[OTA] Firmware received: %u bytes.\n",
                      static_cast<unsigned int>(uploadedBytes_));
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
