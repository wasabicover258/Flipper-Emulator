# Emulator drivers

Kernel modules the Flipper Emulator adds to the emulated Flipper OS, built for one exact
Flipper OS kernel each (`drivers/<kernel release>/`):

- `mac80211_hwsim.ko` - simulated Wi-Fi (the Wi-Fi of the PC in the Flipper's settings)
- `virtio_snd.ko` - driver for QEMU's sound card (sound on the PC speakers)
- `flipper_emu.ko` (since 18.3, optional) - the emulated battery and charger of the Flipper One
  (`bq28z620-0`, `bq257xx-charger`), so Flipper OS shows a battery and the power flow; the
  simulated hardware in the emulator sets the values. Its source is in `build.sh`; it only
  loads in the emulator (QEMU "virt" machine), never on a real Flipper
- `veth.ko` (since 18.3, optional) - virtual network cables (not in the Flipper OS kernel); used
  for the laptop on ETH1 and the uplink of the Wi-Fi networks around the Flipper

They are compiled from Flipper Devices' own kernel source (github.com/flipperdevices/flipper-linux-kernel)
at the commit and with the configuration of that Flipper OS build, by
`tools/emulator-drivers/build.sh` (the same script the emulator runs on a PC when there are no
ready-made drivers); `tools/emulator-drivers/update.sh` does this for the newest Flipper OS
builds and is run by hand, the result is committed like any other change. Flipper Emulator 16.8
and newer download them, check each file
against `SHA256SUMS` and that it was built for the kernel of the image, and only build them
on the PC if there are none here.

Since Flipper Emulator 18.2 the Windows version downloads them with Windows itself (the
Linux environment of the emulator is only used to read which kernel the image has), and
`index.json` lists which Flipper OS build has which kernel here. A new install prefers the
newest Flipper OS build that is listed there, so Wi-Fi and the speakers can be switched on
right at the first start. `update.sh` keeps `index.json` up to date.

| Flipper OS build | Kernel | Tested |
|---|---|---|
| 2529 | 7.4.0-rc6-g008639948085 | on Windows (16.8 - 18.1) |
| 2533 | 7.4.0-gd88effda3bf8 | loaded into the original 2533 kernel in QEMU: both drivers load, 2 Wi-Fi radios, sound card with playback and capture; flipper_emu and veth (18.3): load, battery and charger appear in /sys/class/power_supply, veth pairs work |

For 2529 there are no `flipper_emu.ko`/`veth.ko`: with that build the emulator has the cables
and networks only partly (no battery in Flipper OS).
