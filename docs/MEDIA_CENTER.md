# VANTERION OS Media Center

Status: architecture/design specification only. No Cloudflare Worker, R2 bucket, device pairing, LittleFS integration, SD driver, Media API, or web app has been deployed or hardware-tested.

## Decision

The user selected **Cloudflare R2 as the primary remote media storage** because microSD is not ready. The design must remain storage-provider agnostic so microSD can be added later without changing the public Media API or web application.

## Architecture

```text
Phone / PC browser
  | HTTPS
  v
Cloudflare Worker (Media Web App + Media API)
  | private R2 binding / short-lived signed URLs
  v
Private Cloudflare R2 bucket
  ^ HTTPS (device API / optional device upload)
  |
ESP32-2432S028 VANTERION OS
  |-- NVS: Wi-Fi credentials + device token
  |-- LittleFS: settings, small cache, thumbnails (bounded)
  |-- microSD: future local bulk storage and sync source
```

### Cloud components

- **Cloudflare Worker** serves the Media Center web application and authenticated API.
- **Cloudflare R2** stores original photos and videos in a private bucket. Do not enable public bucket access for personal media.
- Use an R2 bucket binding for Worker-side object operations and listing.
- For browser/device direct transfers, the Worker can issue short-lived presigned URLs using an S3-compatible signer such as `aws4fetch`. R2 Workers bindings do not themselves generate presigned URLs; S3 credentials and signing secrets belong in Worker secrets, never in browser code or ESP32 firmware.
- Do not add D1 for the first version unless searchable tags, albums, user accounts, or richer metadata require a database. R2 object keys and metadata are enough for the initial single-user library.

## Storage roles

- **R2 (primary):** original image and video objects.
- **LittleFS (local):** small configuration, bounded thumbnail/cache files, and offline UI assets. Do not cache full video files.
- **NVS / Preferences:** Wi-Fi credentials, device pairing token, and small settings. Never store R2 S3 access keys here.
- **microSD (future):** optional local media library, import/export, and synchronization. Add it as another storage adapter without changing Worker API contracts.

Suggested R2 object key layout:

```text
media/
  photos/YYYY/MM/<opaque-file-id>.<ext>
  videos/YYYY/MM/<opaque-file-id>.<ext>
  thumbnails/<opaque-file-id>.webp
```

Use generated opaque IDs for object keys; retain the user-visible filename in object metadata or a future index. Do not trust client-supplied paths as raw object keys.

## Authentication and device pairing

- Keep the R2 bucket private.
- Browser users authenticate to the Worker application. Use a secure session (HttpOnly, Secure, SameSite cookie) or another explicit app-auth mechanism.
- Device authentication is separate from browser authentication.
- Pairing flow: an authenticated user requests a short-lived, single-use pairing code; the ESP32 submits it to the Worker over HTTPS; the Worker returns a device-specific token; the ESP32 stores that token in NVS. The Worker stores only a verifier/hash where practical.
- Revoke and rotate device tokens. Scope a device token to the single VANTERION device and only the required media operations.
- Never embed R2 access key ID, secret access key, or a long-lived general-purpose Cloudflare API token in firmware.
- Presigned URLs are bearer credentials. Keep their lifetime short (initial target 5–15 minutes), restrict each URL to one object and one method, and do not log or persist them.
- Authorize the requested object key and operation before issuing a presigned URL; a valid-looking key alone is not authorization.

## Network requirements on ESP32

The current firmware starts a local SoftAP only. That mode does not give the ESP32 internet access by itself.

To connect VANTERION OS to Cloudflare, add Wi-Fi Station (STA) provisioning and preferably AP+STA operation so the local setup portal remains available while the board joins a home Wi-Fi network. Store Wi-Fi credentials in NVS, connect using HTTPS/TLS, and handle time synchronization/certificate validation. Do not disable TLS certificate checks.

The Media Center website itself can be opened by a phone or PC independently of the ESP32. Device pairing, cloud status, and device-initiated uploads require the ESP32 to have internet connectivity.

## Worker API contract

All API routes require browser session authentication or device-token authentication as appropriate. Return JSON errors with stable codes.

| Method | Endpoint | Purpose |
|---|---|---|
| GET | `/api/v1/media/status` | R2 availability and library summary |
| GET | `/api/v1/media/list?prefix=media/photos/&cursor=...` | Paginated object listing |
| POST | `/api/v1/media/upload-url` | Authorize an upload and return a short-lived PUT URL |
| POST | `/api/v1/media/download-url` | Authorize a read and return a short-lived GET URL |
| DELETE | `/api/v1/media/object` | Authorize and delete an object |
| POST | `/api/v1/device/pair` | Exchange a one-time pairing code for a device token |
| POST | `/api/v1/device/heartbeat` | Report device online status and firmware version |
| POST | `/api/v1/device/upload-url` | Device-authenticated upload authorization |

The Worker must validate content type, file size, allowed media type, object ownership, and quota/policy before issuing an upload URL. Listing must follow R2 pagination cursors and preserve the selected prefix.

## Upload and playback data path

### Browser upload

1. Browser sends filename, declared size, and MIME type to the authenticated Worker.
2. Worker validates the request and creates a random object key.
3. Worker returns a short-lived presigned PUT URL.
4. Browser uploads bytes directly to R2; media bytes do not pass through ESP32.
5. Browser confirms completion to the Worker so metadata/listing can refresh.

For large files, use R2 multipart upload with a Worker-managed create/sign/complete/abort flow rather than assuming one PUT is resumable. Cloudflare documents single PUT for smaller uploads and multipart for large or resumable uploads.

### Image viewing and video playback

1. Browser asks Worker for a download URL for an authorized object.
2. Browser loads the image or uses the native HTML video element.
3. Browser requests byte ranges as needed; the presigned GET URL allows the browser to fetch the object directly from R2.
4. The ESP32 is not in the media byte path and does not decode video.

Test browser seeking and range behavior with the chosen signed URL and bucket CORS policy. Expose the necessary response headers (for example Content-Range, Accept-Ranges, Content-Length, and ETag) when browser JavaScript needs them. Use correct content types and safe content disposition.

### ESP32 device upload

If firmware later imports media from LittleFS or microSD, it requests a short-lived upload URL using its device token and streams the local file to R2 over HTTPS in bounded chunks. Do not buffer an entire media file in heap. Large files should use multipart upload with resumable state. The first release can omit device-side media upload and use browser uploads only.

## CORS and private delivery

- Configure R2 bucket CORS for the exact Worker-hosted Media Center origin.
- Allow only required methods (initially GET, HEAD, PUT; DELETE only if direct signed delete is deliberately used).
- Allow only required request headers such as Content-Type and any checksum headers used.
- Expose response headers needed by the browser, including ETag and range-related headers.
- Do not enable public bucket access just to make the HTML video element work. Use short-lived signed URLs.
- Presigned URLs use the R2 S3 API endpoint; do not assume they work through a custom domain.
- Keep private media responses out of shared public caches.

## Web application

A responsive dark Media Center served by the Worker:

1. Gallery with Photos / Videos filters.
2. Paginated listing and lazy-loaded thumbnails.
3. Image viewer and native browser video player.
4. Upload queue with progress, retry, and multipart support for large files.
5. File details, rename/display filename metadata, delete confirmation.
6. Storage status and clear authentication/permission errors.
7. Device status panel showing paired/offline/online and firmware version.

The browser handles image decoding and video playback. ESP32 is not a media decoder.

## Future microSD support

Define a firmware-side storage abstraction with providers such as `LittleFSStorage`, `CloudR2Storage` (remote API client), and future `SDStorage`. The Worker API and object-key contract remain stable. When SD is added, the user can choose local-only, cloud-only, or sync/import behavior. Do not silently delete or move originals during synchronization; define conflict and deletion rules first.

## Resource and reliability limits

- No full-file buffering on ESP32. Use fixed-size buffers and streaming HTTP clients.
- Keep LittleFS cache bounded and evictable; R2 remains the authoritative copy.
- Use pagination for object listings; never request an unbounded library listing.
- Use short-lived, single-object presigned URLs and refresh them when expired.
- Retry transient network failures with bounded backoff; do not retry authorization errors indefinitely.
- Store upload state only as needed; clean up abandoned multipart uploads with lifecycle/abort handling.
- If Cloudflare is unreachable, local OS boot and local setup must still work. Show cloud storage as offline rather than blocking startup.
- Enforce file size and type limits at the Worker; exact quotas and limits must be checked against the active R2 plan before launch.

## Implementation stages

1. Create the private R2 bucket and Worker binding (only after account/bucket naming and access are confirmed).
2. Implement Worker app/API, browser authentication, R2 object listing, and short-lived signed URL issuance.
3. Configure and test bucket CORS; verify private objects cannot be fetched without authorization or a valid presigned URL.
4. Build browser Gallery, image viewer, video player, and upload flow; test Range seeking.
5. Add ESP32 STA/AP+STA provisioning, TLS connectivity, pairing, heartbeat, and cloud status.
6. Add optional ESP32-to-R2 upload from local files using bounded streaming.
7. Add LittleFS cache and later the microSD adapter/synchronization.
8. Update docs with deployed resource names and real test results.

## Current implementation status

The repository currently has Preferences/NVS and a local SoftAP configuration portal. It does not yet have LittleFS, SD, Wi-Fi STA provisioning, Cloudflare Worker, R2 bucket binding, pairing, cloud authentication, Media API, or Media Center web app. This file is a design plan only; no Cloudflare resources have been created and no build or device test has been performed.
