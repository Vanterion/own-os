# VANTERION OS Media Center

Status: design specification only. No Media Center firmware, SD driver, LittleFS integration, API routes, or web app has been implemented or hardware-tested yet.

## Goals

- Browse and view photos from a phone or computer using the device's authenticated local web portal.
- Play supported video in the requesting browser; the ESP32 serves bytes and does not decode video.
- Use both LittleFS and microSD through one storage abstraction.
- Keep memory bounded: never read an entire media file into RAM.
- Reuse the existing WebConfigService access point and authentication model in the first implementation.

## Storage responsibilities

- **NVS / Preferences** remains for small settings and credentials only.
- **LittleFS** stores small local assets, Media Center metadata, thumbnails/cache, and optionally small images.
- **microSD** is the primary location for bulk photos and videos.
- Both stores are exposed through a common media storage interface. Each API request explicitly selects `store=littlefs` or `store=sd`; do not silently move or duplicate files between stores.
- If SD is absent or fails to mount, LittleFS media remains accessible. Report SD as unavailable rather than blocking startup.
- Do not format either filesystem automatically on mount failure. Preserve user data and report an error.

Suggested layout:

```text
LittleFS/
  /media/
    /Photos/
  /system/
    /media-index.json
    /thumbnails/

microSD/
  /Photos/
  /Videos/
  /Music/
```

The exact mount points, SD chip-select pin, SPI bus, and partition sizes must be verified against the actual ESP32-2432S028 PCB revision and selected flash partition table before implementation. Do not assume the common CYD SD pin map without checking the board.

## HTTP API

All routes require the existing portal authentication. Return JSON with UTF-8 content type for API responses. Use stable error objects such as `{"error":"sd_unavailable"}`.

| Method | Path | Purpose |
|---|---|---|
| GET | `/media` | Media Center web application |
| GET | `/api/media/status` | Filesystem availability, total/used/free bytes, and supported features |
| GET | `/api/media/list?store=sd&path=/Videos&page=0&limit=20` | Paginated directory listing |
| GET | `/api/media/file?store=sd&path=/Videos/clip.mp4` | Read a media file; support HTTP byte ranges |
| POST | `/api/media/upload?store=sd&path=/Photos` | Stream an upload to the selected filesystem |
| DELETE | `/api/media/file?store=sd&path=/Photos/old.jpg` | Delete a file |
| POST | `/api/media/mkdir?store=sd&path=/Photos/New` | Create a directory |

### Response contracts

- `status`: `{"littlefs":{"ready":true,"total":0,"used":0,"free":0},"sd":{"ready":false,"total":0,"used":0,"free":0},"range":true,"maxConcurrentStreams":1}`. Byte values are unsigned integers; values shown as zero in this example are placeholders.
- `list`: `{"store":"sd","path":"/Videos","page":0,"limit":20,"total":1,"items":[{"name":"clip.mp4","path":"/Videos/clip.mp4","type":"video","size":123456,"modified":0}]}`. Numeric values are illustrative. Avoid returning unbounded directory contents.
- Errors: `{"error":"invalid_path"}`, `{"error":"sd_unavailable"}`, `{"error":"unsupported_type"}`, `{"error":"not_found"}`, `{"error":"busy"}`, `{"error":"storage_full"}`.

### File transfer rules

- For media reads, advertise `Accept-Ranges: bytes` only when range support is implemented.
- Parse one valid `Range: bytes=start-end` request initially. Respond `206 Partial Content` with `Content-Range`, `Content-Length`, and `Content-Type`; respond `416` for an unsatisfiable range. A normal full read responds `200`.
- Read from the file in a fixed small buffer (initial target 1024–2048 bytes) and write each chunk to the connected client. Check disconnects and yield to the ESP32 scheduler between chunks.
- Do not call a helper that materializes the whole file into a String or byte array.
- Use the actual file size for content length. Keep one concurrent media stream initially to avoid exhausting heap, sockets, or SD bandwidth.
- Uploads must also be streamed chunk-by-chunk from the HTTP upload callback directly to the destination file. Enforce a configurable maximum upload size and reject unsupported extensions before writing.
- Close files and release resources on success, error, client disconnect, or aborted upload.

## Path and file safety

- Accept only `store=littlefs` or `store=sd`.
- Normalize paths and reject traversal segments (`..`), backslashes, control characters, empty filenames, and paths outside the media root.
- Never concatenate an unchecked client path into a filesystem path.
- Use an allowlist of media extensions. Initial image types: JPG/JPEG, PNG, WebP. Initial video type: MP4. Browser codec support still varies; do not promise every file will play.
- Derive MIME types from the allowlist, not from an untrusted client-supplied content type.
- Require authentication for listing, reading, upload, delete, and mkdir—not just the HTML page.
- Prevent overwriting an existing file by default; add an explicit overwrite policy later if needed.
- Do not expose system configuration, NVS credentials, firmware binaries, or arbitrary filesystem paths through Media API.

## Web application

A compact, responsive, dark UI served from firmware flash (PROGMEM) in the first version:

1. Storage selector: LittleFS / microSD, with unavailable state.
2. Breadcrumb navigation and paginated file grid/list.
3. Photo viewer using a normal browser image element.
4. Video player using the browser's native video controls and the file API URL.
5. Upload progress and clear error messages.
6. Delete confirmation; no destructive action on a single accidental tap.
7. Display file name, size, type, and storage location.

Use lazy-loaded thumbnails where available. Do not generate large thumbnails on the ESP32 in the first release; thumbnail generation can consume substantial CPU/RAM. For files without thumbnails, show a generic file tile. The web UI must remain usable on mobile screens.

## ESP32 implementation modules

Proposed modules (names may be adjusted to match the existing repository conventions):

- `src/storage/media_storage.h`: common storage interface.
- `src/storage/littlefs_media_storage.h/.cpp`: LittleFS implementation.
- `src/storage/sd_media_storage.h/.cpp`: SD implementation after board pin verification.
- `src/media/media_manager.h/.cpp`: store selection, path validation, listing, MIME allowlist, and transfer coordination.
- `src/network/media_routes.h/.cpp`: HTTP route handlers integrated with the existing authenticated web server.
- `src/media/media_web.h`: PROGMEM web application.

Prefer sharing the existing `WebServer` instance and authentication function rather than starting a second server on port 80. The current WebConfigService owns the server, so route registration should be added there or exposed through a carefully designed registration interface.

## Resource limits and reliability

- Never load an entire image or video into RAM. Images should be served as files; the browser decodes them.
- Use fixed-size transfer buffers and bounded JSON pages.
- Keep directory listing limits small (initial default 20, maximum 50 entries per page).
- Limit media streaming to one client initially; return `503 busy` or a structured busy error to competing stream requests.
- Do not scan the entire SD card on every page request. Enumerate only the requested directory and paginate; add an index/cache only if measured performance requires it.
- Avoid background thumbnail generation in the first version.
- Keep Media Center optional: failure to mount SD must not prevent boot or local setup access.
- Report free heap and storage usage in diagnostics. Measure on physical hardware before increasing buffers or concurrency.

## Implementation stages

1. Verify board SD slot wiring, SD card format, flash size, and partition table.
2. Add LittleFS mount support without changing existing Preferences/NVS behavior.
3. Add SD mount support with graceful unavailable state.
4. Implement common storage interface and path validation.
5. Add authenticated paginated list/status APIs.
6. Add file serving with tested byte-range support.
7. Add streamed upload, delete, and mkdir.
8. Add the responsive web app and browser photo/video testing.
9. Update README, architecture, hardware notes, and project handoff with actual test results.

## Current status

This document is a design plan. The repository currently implements Preferences/NVS only. LittleFS, SD support, Media Center routes, Range streaming, uploads, and the web app are not implemented. No compile or physical-device test has validated this design yet.
