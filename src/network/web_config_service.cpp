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
 <strong>Web Media Player</strong>
 <p class="hint">Stream an HTTP MP3 URL over Wi-Fi. Audio is decoded on the ESP32 and sent to the onboard speaker; the device does not save the stream.</p>
 <form id="playerForm">
  <label for="streamUrl">MP3 stream URL (HTTP)</label>
  <input id="streamUrl" name="url" type="url" maxlength="256" placeholder="http://example.com/audio.mp3" autocomplete="off" required>
  <div class="row"><button type="submit">Play</button><button class="secondary" id="stopPlayer" type="button">Stop</button></div>
 </form>
 <p id="playerStatus" class="hint" aria-live="polite">Player idle</p>
</section>

<section class="card">
 <div class="row"><strong>Media storage</strong><small id="sdState">Checking…</small></div>
 <p id="sdSummary" class="muted">Checking microSD card…</p>
 <form id="mediaUpload">
  <input id="mediaFile" type="file" accept="image/jpeg,image/png,image/bmp,image/gif,video/mp4,video/quicktime,video/x-m4v" required>
  <p><button id="uploadButton" type="submit">Upload to microSD</button></p>
 </form>
 <progress id="progress" value="0" max="100" hidden></progress><button class="secondary" id="cancelUpload" type="button" hidden>Cancel upload</button>
 <p id="uploadResult" class="hint" aria-live="polite"></p>
 <div class="row"><strong>Saved files</strong><button class="secondary" id="refreshFiles" type="button">Refresh</button></div>
 <div id="files" class="hint">No files loaded.</div><p><button class="secondary" id="loadMore" type="button" hidden>Load more files</button></p>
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
  document.querySelector('#status').textContent='Uptime: '+d.uptime+' s\nFree heap: '+d.freeHeap+' bytes\nWi-Fi STA: '+(d.staConnected?'Connected':'Not connected')+'\nSTA address: '+(d.staConnected?('http://'+d.staIP):'Not connected')+'\nSetup AP: http://192.168.4.1';
  const s=d.sd;document.querySelector('#sdState').textContent=s.state|| (s.ready?'FOUND':'CHECKING');
  document.querySelector('#sdSummary').textContent=s.ready
   ?'Read/write test passed · SPI '+(s.frequency/1000000).toFixed(1)+' MHz · Used '+formatBytes(s.usedBytes)+' · Free '+formatBytes(s.freeBytes)
   :(s.detail||'Checking microSD…')+' · Automatic retry every 5 seconds.';
 }catch(e){document.querySelector('#status').textContent='Unable to read device status.'}
}

async function refreshPlayerStatus(){
 try{
  const r=await fetch('/api/player/status');if(!r.ok)return;
  const d=await r.json();
  document.querySelector('#playerStatus').textContent='Player: '+d.state;
 }catch(e){}
}
document.querySelector('#audio').onclick=async()=>{const r=await fetch('/api/audio?enabled='+(audioEnabled?'0':'1'),{method:'POST'});if(r.ok)refresh();};
document.querySelector('#testSound').onclick=async()=>{const b=document.querySelector('#testSound');b.textContent='Playing…';const r=await fetch('/api/audio/test',{method:'POST'});b.textContent=r.ok?'Play test sound':await r.text();};
document.querySelector('#playerForm').onsubmit=async e=>{
 e.preventDefault();const status=document.querySelector('#playerStatus');status.textContent='Connecting to MP3 stream…';
 const body=new URLSearchParams({url:document.querySelector('#streamUrl').value.trim()});
 try{const r=await fetch('/api/player/play',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});
 status.textContent=r.ok?'Playing through VANTERION speaker':await r.text();}
 catch(err){status.textContent='Could not reach the device.'}
};
document.querySelector('#stopPlayer').onclick=async()=>{
 const status=document.querySelector('#playerStatus');
 try{const r=await fetch('/api/player/stop',{method:'POST'});status.textContent=r.ok?'Playback stopped':await r.text();}
 catch(err){status.textContent='Could not reach the device.'}
};
document.querySelector('#volume').onchange=async e=>{const value=Number(e.target.value);const r=await fetch('/api/audio?volume='+value,{method:'POST'});if(r.ok)document.querySelector('#volumeValue').textContent=value+'%';};
document.querySelector('#networkForm').onsubmit=async e=>{
 e.preventDefault();const b=document.querySelector('#networkResult');b.textContent='Saving Wi-Fi settings…';
 const body=new URLSearchParams({ssid:document.querySelector('#ssid').value.trim(),password:document.querySelector('#wifiPassword').value});
 try{const r=await fetch('/api/network',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});
 b.textContent=r.ok?'Saved. Enable iPhone Personal Hotspot. The device IP will appear above; use it if vanterion.local does not open.':await r.text();}
 catch(err){b.textContent='Could not save Wi-Fi settings.'}
};
let fileOffset=0,fileTotal=0;
async function refreshFiles(reset=true){
 const box=document.querySelector('#files'),more=document.querySelector('#loadMore');
 if(reset){fileOffset=0;box.textContent='Loading…';}
 try{
  const r=await fetch('/api/media/list?offset='+fileOffset+'&limit=40');
  if(!r.ok)throw Error(await r.text());const d=await r.json();
  if(!d.ready){box.textContent='microSD is not ready.';more.hidden=true;return;}
  if(reset)box.innerHTML='';
  fileTotal=d.total;
  if(reset&&!d.files.length){box.textContent='No media files yet.';more.hidden=true;return;}
  d.files.forEach(f=>{
   const row=document.createElement('div');row.className='file';
   const icon=document.createElement('span');icon.textContent=f.kind==='video'?'▶':'▧';
   const meta=document.createElement('div');meta.className='meta';
   const name=document.createElement('div');name.className='name';name.textContent=f.name;
   const size=document.createElement('small');size.textContent=f.kind.toUpperCase()+' · '+formatBytes(f.size);
   meta.append(name,size);
   const actions=document.createElement('div');actions.style.display='flex';actions.style.gap='5px';
   const open=document.createElement('a');open.textContent='Open';open.href='/api/media/download?path='+encodeURIComponent(f.path);open.target='_blank';open.rel='noopener';open.style.color='#b9aaff';
   const download=document.createElement('a');download.textContent='Save';download.href='/api/media/download?download=1&path='+encodeURIComponent(f.path);download.style.color='#b9aaff';
   const del=document.createElement('button');del.className='danger';del.textContent='Delete';
   del.onclick=async()=>{if(!confirm('Delete '+f.name+'?'))return;const body=new URLSearchParams({path:f.path});const response=await fetch('/api/media/delete',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});if(response.ok)refreshFiles(true);else alert(await response.text());};
   actions.append(open,download,del);row.append(icon,meta,actions);box.append(row);
  });
  fileOffset+=d.files.length;
  more.hidden=fileOffset>=fileTotal;
 }catch(e){box.textContent='Unable to load files.';more.hidden=true;}
}
document.querySelector('#refreshFiles').onclick=()=>refreshFiles(true);
document.querySelector('#loadMore').onclick=()=>refreshFiles(false);
document.querySelector('#mediaUpload').onsubmit=e=>{
 e.preventDefault();const file=document.querySelector('#mediaFile').files[0];if(!file)return;
 const progress=document.querySelector('#progress'),result=document.querySelector('#uploadResult'),button=document.querySelector('#uploadButton');
 const data=new FormData();data.append('media',file,file.name);const xhr=new XMLHttpRequest();window.activeUpload=xhr;
 button.disabled=true;document.querySelector('#cancelUpload').hidden=false;progress.hidden=false;progress.value=0;result.textContent='Uploading '+file.name+'…';
 xhr.upload.onprogress=event=>{if(event.lengthComputable)progress.value=Math.round(event.loaded/event.total*100);};
 xhr.onload=()=>{button.disabled=false;document.querySelector('#cancelUpload').hidden=true;try{const d=JSON.parse(xhr.responseText);if(xhr.status>=200&&xhr.status<300){result.textContent='Saved: '+d.path;progress.value=100;document.querySelector('#mediaFile').value='';refreshFiles(true);refresh();}else result.textContent=d.error||xhr.responseText;}catch(e){result.textContent=xhr.responseText||'Upload failed.';}};
 xhr.onerror=()=>{button.disabled=false;document.querySelector('#cancelUpload').hidden=true;result.textContent='Network error. Check the connection and the SD card.';};
 xhr.onabort=()=>{button.disabled=false;document.querySelector('#cancelUpload').hidden=true;result.textContent='Upload cancelled. Incomplete data will be removed.';};
 xhr.open('POST','/api/media/upload');xhr.send(data);
};
document.querySelector('#firmwareUpload').onsubmit=async e=>{
 e.preventDefault();const f=e.target.querySelector('input[type=file]').files[0];if(!f)return;
 const b=document.querySelector('#firmwareResult');b.textContent='Uploading…';const data=new FormData();data.append('firmware',f);
 try{const r=await fetch('/update',{method:'POST',body:data});b.textContent=await r.text();}
 catch(err){b.textContent='Connection lost. The device may be restarting.'}
};
document.querySelector('#cancelUpload').onclick=()=>{if(window.activeUpload)window.activeUpload.abort();};
refresh();refreshFiles(true);refreshPlayerStatus();setInterval(refresh,5000);setInterval(refreshPlayerStatus,3000);
</script>
</body></html>
)HTML";
}

WebConfigService::WebConfigService(StorageManager& storage, AudioManager& audio)
    : storage_(storage), audio_(audio), mediaStorage_(), server_(kWebPort) {}

bool WebConfigService::begin() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);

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
  const char* collectedHeaders[] = {"Range"};
  server_.collectHeaders(collectedHeaders, 1);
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
  if (connected && !previousStaConnected_) {
    mdnsStarted_ = MDNS.begin("vanterion");
    Serial.print("[NET] Wi-Fi connected. Device IP: ");
    Serial.println(WiFi.localIP());
    if (mdnsStarted_) Serial.println("[NET] mDNS: http://vanterion.local");
  } else if (!connected && previousStaConnected_) {
    if (mdnsStarted_) MDNS.end();
    mdnsStarted_ = false;
    Serial.println("[NET] Wi-Fi station disconnected; setup AP remains available.");
  }
  previousStaConnected_ = connected;

  if (!mediaStorage_.isReady() && millis() - lastSdRetryMs_ >= 5000UL) {
    lastSdRetryMs_ = millis();
    mediaStorage_.begin();
  }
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
  server_.on("/api/player/play", HTTP_POST, [this]() { handlePlayerPlay(); });
  server_.on("/api/player/stop", HTTP_POST, [this]() { handlePlayerStop(); });
  server_.on("/api/player/status", HTTP_GET, [this]() { handlePlayerStatus(); });
  server_.on("/api/network", HTTP_POST, [this]() { handleNetworkSetting(); });
  server_.on("/api/media/status", HTTP_GET, [this]() { handleMediaStatus(); });
  server_.on("/api/media/list", HTTP_GET, [this]() { handleMediaList(); });
  server_.on("/api/media/delete", HTTP_POST, [this]() { handleMediaDelete(); });
  server_.on("/api/media/download", HTTP_GET, [this]() { handleMediaDownload(); });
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

void WebConfigService::handlePlayerPlay() {
  if (!authenticate()) return;
  if (!server_.hasArg("url")) {
    server_.send(400, "text/plain", "Missing MP3 URL");
    return;
  }
  if (!audio_.startHttpMp3(server_.arg("url"))) {
    server_.send(400, "text/plain", audio_.playerState());
    return;
  }
  server_.send(200, "text/plain", "MP3 stream started");
}

void WebConfigService::handlePlayerStop() {
  if (!authenticate()) return;
  audio_.stopPlayback();
  server_.send(200, "text/plain", "Playback stopped");
}

void WebConfigService::handlePlayerStatus() {
  if (!authenticate()) return;
  const String json = String("{\"playing\":") +
      (audio_.isPlaying() ? "true" : "false") +
      ",\"state\":\"" + audio_.playerState() + "\"}";
  server_.send(200, "application/json", json);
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
  if (!mediaStorage_.isReady()) {
    server_.send(503, "application/json", mediaStorage_.statusJson());
    return;
  }
  uint16_t offset = 0;
  uint8_t limit = 40;
  if (server_.hasArg("offset")) {
    const String value = server_.arg("offset");
    if (value.length() == 0 || value.length() > 5) {
      server_.send(400, "application/json", "{\"error\":\"Invalid offset.\"}");
      return;
    }
    for (size_t i = 0; i < value.length(); ++i) {
      if (value[i] < '0' || value[i] > '9') {
        server_.send(400, "application/json", "{\"error\":\"Invalid offset.\"}");
        return;
      }
    }
    const uint32_t parsed = static_cast<uint32_t>(value.toInt());
    if (parsed > 65535UL) {
      server_.send(400, "application/json", "{\"error\":\"Offset is too large.\"}");
      return;
    }
    offset = static_cast<uint16_t>(parsed);
  }
  if (server_.hasArg("limit")) {
    const int parsed = server_.arg("limit").toInt();
    if (parsed < 1 || parsed > 40) {
      server_.send(400, "application/json", "{\"error\":\"Limit must be 1-40.\"}");
      return;
    }
    limit = static_cast<uint8_t>(parsed);
  }
  server_.send(200, "application/json", mediaStorage_.listJson(offset, limit));
}

void WebConfigService::handleMediaDownload() {
  if (!authenticate()) return;
  if (!mediaStorage_.isReady()) {
    server_.send(503, "text/plain", "microSD is not ready.");
    return;
  }
  const String path = server_.arg("path");
  File file = mediaStorage_.openRead(path);
  if (!file) {
    server_.send(404, "text/plain", "Media file not found.");
    return;
  }

  const uint64_t fileSize = file.size();
  if (fileSize == 0 || fileSize > 0xFFFFFFFFULL) {
    file.close();
    server_.send(416, "text/plain", "Unsupported media file size.");
    return;
  }

  uint64_t rangeStart = 0;
  uint64_t rangeEnd = fileSize - 1;
  bool partial = false;
  const String range = server_.header("Range");
  if (range.length()) {
    if (!range.startsWith("bytes=") || range.indexOf(',') >= 0) {
      file.close();
      server_.sendHeader("Content-Range", "bytes */" + String(static_cast<uint32_t>(fileSize)));
      server_.send(416, "text/plain", "Invalid byte range.");
      return;
    }
    const String spec = range.substring(6);
    const int dash = spec.indexOf('-');
    if (dash < 0) {
      file.close();
      server_.sendHeader("Content-Range", "bytes */" + String(static_cast<uint32_t>(fileSize)));
      server_.send(416, "text/plain", "Invalid byte range.");
      return;
    }
    const String first = spec.substring(0, dash);
    const String last = spec.substring(dash + 1);
    auto parseNumber = [](const String& value, uint64_t& output) -> bool {
      if (value.length() == 0) return false;
      output = 0;
      for (size_t i = 0; i < value.length(); ++i) {
        if (value[i] < '0' || value[i] > '9') return false;
        const uint8_t digit = static_cast<uint8_t>(value[i] - '0');
        if (output > (0xFFFFFFFFULL - digit) / 10ULL) return false;
        output = output * 10ULL + digit;
      }
      return true;
    };
    if (first.length() == 0) {
      uint64_t suffixLength = 0;
      if (!parseNumber(last, suffixLength) || suffixLength == 0) {
        file.close();
        server_.sendHeader("Content-Range", "bytes */" + String(static_cast<uint32_t>(fileSize)));
        server_.send(416, "text/plain", "Invalid byte range.");
        return;
      }
      rangeStart = suffixLength >= fileSize ? 0 : fileSize - suffixLength;
    } else {
      if (!parseNumber(first, rangeStart)) {
        file.close();
        server_.sendHeader("Content-Range", "bytes */" + String(static_cast<uint32_t>(fileSize)));
        server_.send(416, "text/plain", "Invalid byte range.");
        return;
      }
      if (last.length() && !parseNumber(last, rangeEnd)) {
        file.close();
        server_.sendHeader("Content-Range", "bytes */" + String(static_cast<uint32_t>(fileSize)));
        server_.send(416, "text/plain", "Invalid byte range.");
        return;
      }
    }
    if (rangeStart >= fileSize || rangeEnd < rangeStart) {
      file.close();
      server_.sendHeader("Content-Range", "bytes */" + String(static_cast<uint32_t>(fileSize)));
      server_.send(416, "text/plain", "Requested range is not satisfiable.");
      return;
    }
    if (rangeEnd >= fileSize) rangeEnd = fileSize - 1;
    partial = true;
  }

  if (!file.seek(static_cast<uint32_t>(rangeStart))) {
    file.close();
    server_.send(500, "text/plain", "Could not seek media file.");
    return;
  }

  const String filename = path.substring(path.lastIndexOf('/') + 1);
  const bool download = server_.hasArg("download") && server_.arg("download") == "1";
  server_.sendHeader("Accept-Ranges", "bytes");
  server_.sendHeader("Cache-Control", "no-store");
  server_.sendHeader("Content-Disposition",
      String(download ? "attachment" : "inline") + "; filename=\"" + filename + "\"");
  const uint64_t contentLength = rangeEnd - rangeStart + 1;
  if (partial) {
    server_.sendHeader("Content-Range",
        "bytes " + String(static_cast<uint32_t>(rangeStart)) + "-" +
        String(static_cast<uint32_t>(rangeEnd)) + "/" +
        String(static_cast<uint32_t>(fileSize)));
  }
  server_.setContentLength(static_cast<size_t>(contentLength));
  server_.send(partial ? 206 : 200, mediaStorage_.contentTypeFor(path), "");

  WiFiClient client = server_.client();
  uint8_t buffer[1024];
  uint64_t remaining = contentLength;
  while (remaining && client.connected()) {
    const size_t wanted = remaining > sizeof(buffer)
        ? sizeof(buffer) : static_cast<size_t>(remaining);
    const size_t received = file.read(buffer, wanted);
    if (received == 0) break;
    const size_t sent = client.write(buffer, received);
    if (sent != received) break;
    remaining -= sent;
    yield();
  }
  file.close();
}

void WebConfigService::handleMediaDelete() {
  if (!authenticate()) return;
  if (!mediaStorage_.isReady()) {
    server_.send(503, "application/json", "{\"error\":\"microSD is not ready.\"}");
    return;
  }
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
    const int status = mediaUploadError_ == "SD card is full or write failed." ? 507
        : (mediaUploadError_ == "microSD is not ready." ? 503 : 400);
    const String error = mediaUploadError_.length()
        ? mediaUploadError_ : String("No file was received.");
    const String message = String("{\"error\":\"") + error + "\"}";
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
  if (!updateSucceeded_ || Update.hasError()) {
    const String message = updateError_.length()
        ? updateError_
        : String("Firmware update failed. Check the .bin file and OTA partition size.");
    server_.send(400, "text/plain", message);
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
    updateError_ = "";
    uploadedBytes_ = 0;
    String filename = upload.filename;
    filename.toLowerCase();
    if (!filename.endsWith(".bin")) {
      updateError_ = "Only .bin firmware files are accepted.";
      return;
    }
    updateStarted_ = Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH);
    if (!updateStarted_) {
      updateError_ = "Unable to start OTA. Firmware may exceed the available OTA partition.";
      Update.printError(Serial);
    }
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (updateStarted_ && !updateError_.length()) {
      const size_t written = Update.write(upload.buf, upload.currentSize);
      uploadedBytes_ += written;
      if (written != upload.currentSize) {
        updateError_ = "Firmware write failed. The incomplete update was aborted.";
        Update.printError(Serial);
        Update.abort();
        updateStarted_ = false;
      }
    }
  } else if (upload.status == UPLOAD_FILE_END) {
    if (updateStarted_ && !updateError_.length()) {
      if (uploadedBytes_ == 0) {
        updateError_ = "The firmware file is empty.";
        Update.abort();
      } else {
        updateSucceeded_ = Update.end(true) && !Update.hasError();
        if (updateSucceeded_) {
          Serial.printf("[OTA] Firmware received: %u bytes.\n",
                        static_cast<unsigned int>(uploadedBytes_));
        } else {
          updateError_ = "Firmware finalization failed. The current firmware was not activated.";
          Update.printError(Serial);
        }
      }
      updateStarted_ = false;
    }
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    if (updateStarted_) Update.abort();
    updateStarted_ = false;
    updateSucceeded_ = false;
    updateError_ = "Firmware upload cancelled.";
    Serial.println("[OTA] Upload aborted.");
  }
}

String WebConfigService::mediaStatusJson() const { return mediaStorage_.statusJson(); }
String WebConfigService::mediaListJson(uint16_t offset, uint8_t limit) const { return mediaStorage_.listJson(offset, limit); }
