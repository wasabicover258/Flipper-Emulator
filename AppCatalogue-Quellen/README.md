# Sources of the apps in AppCatalogue

Apps for the Flipper One in the Flipper Emulator, offered in the **Apps** tab of the File Manager.

| App | File | Source |
|---|---|---|
| MP4 Player 1.1 | `AppCatalogue/MP4-Player-1.1-aarch64.AppImage` | `mp4-player/` |
| Bluetooth 1.0 | `AppCatalogue/Bluetooth-1.0-aarch64.AppImage` | `bluetooth/` |

Both are small C programs (MIT license) that draw on the panel (256x144) through the SDL2 of
Flipper OS, loaded at run time, so they carry no graphics library (`common/ui.h`; the font is
the public-domain X11 "6x10" font).

- **MP4 Player** plays videos (MP4, MKV, WebM, MOV, AVI, MP3 ...) from the home folder with
  sound, plus a sample video that tests the left and right speaker. It decodes with a small
  FFmpeg 7.1.1 (LGPL 2.1, decoders only) linked into the program; see `mp4-player/NOTICE.txt`.
- **Bluetooth** finds, pairs, connects and forgets Bluetooth devices with the PC's adapter that
  the emulator hands over (File Manager > Hardware > Bluetooth). It uses `bluetoothctl` (BlueZ)
  of Flipper OS.

Build (Linux, on any PC; aarch64 cross compiler, squashfs-tools, SDL2 headers):

    ./build-ffmpeg.sh <FFmpeg source, tag n7.1.1> ff-a64 aarch64
    ./build-apps.sh ff-a64 <AppImage type 2 runtime for aarch64> out

For a test on the PC, the same sources build natively (`gcc ... -ldl`) and run with
`SDL_VIDEODRIVER=dummy APP_SHOT=frame.ppm` (writes the screen to a picture).
