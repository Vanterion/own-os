# VANTERION Media Transfer

Status: first implementation pass committed to source; hardware validation is still required.

## Goal

Upload image and video files from an iPhone browser to the microSD card installed in the ESP32-2432S028 CYD. Files are stored locally on the board. No Cloudflare R2, Worker, remote media library, or second ESP32 board is part of this feature.

## Data path

```text
iPhone Safari
  | HTTP over local Wi-Fi
  v
ESP32-2432S028 (VANTERION OS)
  | existing authenticated WebConfigService
  | streamed HTTPUpload chunks
  v
microSD card
```

The ESP32 receives the WebServer upload callback in small chunks and writes each chunk directly to the card. It does not allocate a buffer for the entire video.

## Network setup

- The ESP32 runs its existing password-protected setup access point and also supports Wi-Fi Station mode.
- The setup page accepts the iPhone Personal Hotspot SSID and password. Credentials are stored in NVS/Preferences.
- The ESP32 attempts to join the saved 2.4 GHz Wi-Fi network while retaining its setup AP.
- After the iPhone hotspot is enabled and the ESP32 joins it, use `http://vanterion.local` where iOS mDNS resolution permits. The STA IP is printed to Serial Monitor.
- ESP32 Wi-Fi is 2.4 GHz only. On iPhone, enable Personal Hotspot and, if needed, Maximize Compatibility.
- Initial credential setup requires the phone to connect to the VANTERION setup AP first. Then save the hotspot credentials, switch the iPhone to Personal Hotspot, and open the device through its local hotspot network.

## SD hardware

Common ESP32-2432S028 CYD microSD SPI mapping:
- CS: GPIO5
- SCK: GPIO18
- MISO: GPIO19
- MOSI: GPIO23

The SD card uses VSPI. The XPT2046 touch driver has been changed to software SPI on GPIO25/32/39/33 so the hardware VSPI peripheral can be assigned to microSD. The display remains on HSPI (GPIO14/12/13/15).

**Important:** CYD clones and PCB revisions exist. Confirm the exact board revision and SD pin mapping before relying on these defaults. Do not format the card automatically if mount fails.

## Filesystem layout

```text
/VANTERION/MEDIA/IMAGES/
/VANTERION/MEDIA/VIDEOS/
```

Supported upload extensions in this first pass:
- Images: JPG, JPEG, PNG, BMP, GIF
- Videos: MP4, MOV, M4V

The firmware stores files only. Video decoding/playback on the ESP32 is a separate feature and is not included here.

## Web functions

- Storage status (total, used, free bytes)
- Upload with browser progress
- File list (first 40 files)
- Delete a saved file
- Existing audio settings and firmware upload remain in the same portal

The web portal remains protected by HTTP Basic Authentication. The portal password is generated once, saved in NVS, and printed to Serial Monitor. Do not expose the portal on an untrusted network.

## Reliability and safety

- No full-file buffering in ESP32 RAM.
- Writes are streamed in WebServer upload chunks.
- A partial file is removed after an upload abort or write failure.
- A 32 KiB reserve is retained to reduce the chance of filling the filesystem completely.
- File names are reduced to a safe ASCII subset; directories are selected by extension and client paths are never used directly.
- Only one upload can be active at a time.
- The SD card is not auto-formatted.
- Use a reputable, FAT32-formatted microSD card for the initial test. Safely stop uploads before removing the card.

## Not yet verified

- Exact physical PCB revision and onboard SD pin mapping.
- microSD mount and sustained write speed on the user's board/card.
- iPhone Personal Hotspot local access and mDNS behavior.
- Uploads of large real-world video files.
- Firmware compilation and physical device operation.
