# VANTERION Media Transfer

Status: atomic-upload and media-transfer source passed GitHub Actions compilation; physical validation is still required.

## Goal and data path

Upload image and video files from an iPhone browser to the microSD card installed in the ESP32-2432S028 CYD. Files are stored locally. No Cloudflare R2, Worker, remote media library, or second ESP32 board is required.

```text
iPhone Safari
  | HTTP over local Wi-Fi
  v
ESP32-2432S028 (VANTERION OS)
  | authenticated WebConfigService
  | multipart upload chunks / streamed HTTP reads
  v
microSD card
```

The ESP32 never buffers an entire video in RAM. Upload and download data move in bounded chunks.

## Network setup

- The device keeps its password-protected setup access point available and can also join a saved 2.4 GHz Wi-Fi network such as an iPhone Personal Hotspot.
- Configure the hotspot SSID/password from the authenticated setup portal at `http://192.168.4.1`.
- The portal status panel refreshes periodically and displays the STA IP when connected. Use that numeric IP if iOS does not resolve `http://vanterion.local`.
- mDNS hostname: `vanterion.local` when the network supports multicast DNS.
- If the hotspot route is unavailable, reconnect the iPhone directly to the VANTERION setup AP and use `http://192.168.4.1`. Local uploads do not require internet access.
- ESP32 Wi-Fi is 2.4 GHz only. On iPhone, enable Personal Hotspot and, if needed, Maximize Compatibility.

## SD hardware

Common ESP32-2432S028 CYD microSD SPI mapping:
- CS: GPIO5
- SCK: GPIO18
- MISO: GPIO19
- MOSI: GPIO23

The SD card uses hardware VSPI. XPT2046 touch uses software SPI on GPIO25/32/39/33/36 so it does not claim the VSPI peripheral. The TFT remains on HSPI (GPIO14/12/13/15).

**Important:** CYD clones and PCB revisions exist. Confirm the exact PCB revision and SD pin mapping before relying on these defaults. Never auto-format a card when mounting fails.

## Filesystem and formats

```text
/VANTERION/MEDIA/IMAGES/
/VANTERION/MEDIA/VIDEOS/
```

Allowed extensions:
- Images: JPG, JPEG, PNG, BMP, GIF
- Videos: MP4, MOV, M4V

The firmware stores files; it does not decode video on the ESP32. Video playback is provided by the phone/browser through the authenticated HTTP download route where the browser supports the codec.

## Web API

- `GET /api/media/status`: card readiness and capacity.
- `GET /api/media/list?offset=0&limit=40`: paginated listing; page size is bounded to 40.
- `POST /api/media/upload`: multipart upload; progress and cancel controls in the browser.
- `GET /api/media/download?path=...`: inline stream; supports one HTTP byte range for seeking.
- `GET /api/media/download?download=1&path=...`: attachment download.
- `POST /api/media/delete`: delete one validated media path.
- Existing audio settings, Wi-Fi settings and firmware update routes remain in the same authenticated portal.

## Reliability and security

- HTTP Basic Authentication is required for portal/API routes.
- Uploads are streamed in WebServer multipart chunks; no full-file RAM allocation.
- Data is written to a hidden `.part` temporary file and renamed to the final media name only after a successful flush; temporary leftovers are cleaned when the card mounts.
- Downloads are streamed in 1 KiB blocks and support a single byte range. Multiple ranges are rejected.
- Upload can be cancelled; aborted or failed partial files are removed.
- A 32 KiB free-space reserve is retained; the card is never intentionally filled completely.
- File names are reduced to a safe ASCII subset; read/delete paths are restricted to the two media folders and extension allowlist.
- Duplicate file names get a numeric suffix.
- File list is paginated to keep response size bounded.
- If the card is absent at boot, portal startup continues and the firmware retries mounting periodically.
- Only one upload is active at a time because the Arduino WebServer processes requests synchronously.

## Known constraints / not yet verified

- The exact physical PCB revision and SD pin mapping still need confirmation.
- FAT32 file-size limits apply; actual capacity depends on the card and filesystem.
- Sustained write speed depends on the microSD card, bus, Wi-Fi signal, and power stability.
- iPhone Personal Hotspot routing and mDNS behavior vary; numeric STA IP or the direct setup AP is the fallback.
- Atomic upload recovery and version-aligned firmware source compiled and published in Actions run `47511902899` (build 9). The release-tag provenance fix passed in run `47512026682` (build 10); tag `build-10` points to the exact build source commit.
- No physical test yet confirms SD mount, long uploads, range seeking, touch behavior, or iPhone browser compatibility.
