# Sources of the apps in AppCatalogue

Apps for the Flipper One in the Flipper Emulator, offered in the **Apps** tab of the File Manager.

| App | File | Source |
|---|---|---|
| MP4 Player 1.2 | `AppCatalogue/MP4-Player-1.2-aarch64.AppImage` | `mp4-player/` |
| Bluetooth 1.1 | `AppCatalogue/Bluetooth-1.1-aarch64.AppImage` | `bluetooth/` |
| YouTube 1.1 | `AppCatalogue/YouTube-1.1-aarch64.AppImage` | `youtube/` |

All are small C programs (MIT license) that draw on the panel (256x144) through the SDL2 of
Flipper OS, loaded at run time, so they carry no graphics library (`common/ui.h`; the font is
the public-domain X11 "6x10" font).

- **MP4 Player** plays videos (MP4, MKV, WebM, MOV, AVI, MP3 ...) from the home folder with
  sound, plus a sample video that tests the left and right speaker. It decodes with a small
  FFmpeg 7.1.1 (LGPL 2.1, decoders only) linked into the program; see `mp4-player/NOTICE.txt`.
- **Bluetooth** finds, pairs, connects and forgets Bluetooth devices with the PC's adapter that
  the emulator hands over (File Manager > Hardware > Bluetooth). It uses `bluetoothctl` (BlueZ)
  of Flipper OS. Since 1.1 the devices are tiles with a drawn picture of what they are
  (keyboard, mouse, headphones, speaker, TV, phone, computer, game controller, watch ...;
  `common/icons.h`), taken from the device class BlueZ reports and, if there is none, the name.
- **YouTube** is a TV-style front end: rows of videos with pictures, a search with an
  on-screen keyboard, playback with sound by the MP4 Player code built in. The videos are found
  by yt-dlp (Unlicense; 2026.12.22 nightly inside the app), run by the Python 3 of Flipper OS
  (`youtube/yt-helper.py`). Since 1.1 the app updates yt-dlp by itself when YouTube changes
  something: once a day, and right away when a video does not load (newest nightly build of
  yt-dlp, checked against its SHA2-256SUMS, kept in `~/.cache/flipper-youtube`).
  YouTube gives the picture (144p H.264) and the sound (AAC) as two files without any
  JavaScript; they are loaded side by side and played while they load. If that fails, QuickJS-ng
  0.18.0 (MIT, inside the app) solves YouTube's JavaScript, first for the two files, then for the
  combined format 18 (which YouTube is phasing out) - that takes up to two minutes in the emulator. See `youtube/NOTICE.txt`.

Build (Linux, on any PC; aarch64 cross compiler, squashfs-tools, SDL2 headers):

    ./build-ffmpeg.sh <FFmpeg source, tag n7.1.1> ff-a64 aarch64
    YT_PYLIB=<folder with yt_dlp and yt_dlp_ejs> YT_QJS=<qjs for aarch64> \
    ./build-apps.sh ff-a64 <AppImage type 2 runtime for aarch64> out

(How to get `YT_PYLIB` and `YT_QJS` is at the top of `build-apps.sh`; without them the YouTube
app is skipped.)

For a test on the PC, the same sources build natively (`gcc ... -ldl`) and run with
`SDL_VIDEODRIVER=dummy APP_SHOT=frame.ppm` (writes the screen to a picture).
