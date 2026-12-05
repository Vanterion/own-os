# Media Center — Superseded

This document described an earlier Cloudflare R2 Media Center proposal. The user later chose a simpler local-only design.

The current feature is **VANTERION Media Transfer**:
- iPhone browser uploads supported image/video files through the existing authenticated ESP32 web portal.
- ESP32 writes incoming chunks directly to the onboard microSD card.
- No Cloudflare Worker, R2 bucket, remote media library, or second ESP32 board is used.
- Video storage is implemented separately from any future on-device video playback.

See [MEDIA_TRANSFER.md](MEDIA_TRANSFER.md) for the current design and implementation status.
