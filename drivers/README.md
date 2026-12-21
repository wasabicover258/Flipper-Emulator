# Emulator drivers

Kernel modules the Flipper Emulator adds to the emulated Flipper OS, built for one exact
Flipper OS kernel each (`drivers/<kernel release>/`):

- `mac80211_hwsim.ko` - simulated Wi-Fi (the Wi-Fi of the PC in the Flipper's settings)
- `virtio_snd.ko` - driver for QEMU's sound card (sound on the PC speakers)

They are compiled from Flipper Devices' own kernel source (github.com/flipperdevices/flipper-linux-kernel)
at the commit and with the configuration of that Flipper OS build, by
`tools/emulator-drivers/build.sh` (the same script the emulator runs on a PC when there are no
ready-made drivers); `tools/emulator-drivers/update.sh` does this for the newest Flipper OS
builds and is run by hand, the result is committed like any other change. Flipper Emulator 16.8
and newer download them, check each file
against `SHA256SUMS` and that it was built for the kernel of the image, and only build them
on the PC if there are none here.
