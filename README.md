# Flipper Emulator for Windows, Linux and macOS

![Platform](https://img.shields.io/badge/platform-Windows%2010%20%2F%2011-0078D6)
![Linux](https://img.shields.io/badge/platform-Linux%20(x86__64%20%2F%20ARM64)-FCC624)
![macOS](https://img.shields.io/badge/platform-macOS%2014%2B%20(experimental)-999999)
![Requires](https://img.shields.io/badge/requires-WSL%202-blue)
![Status](https://img.shields.io/badge/status-unofficial-orange)
![Version](https://img.shields.io/badge/public_release-18.4-brightgreen)

Try the **Flipper One** user interface and emulate the **Flipper Zero** on any Windows PC - no device, no extra hardware, no manual setup.

On Windows, download `FlipperEmulator 18.4.exe` (folder `Public Releases/FlipperEmulator 18.4`), double-click it and (if you like) let it install itself like a normal program: it gets its own icon on the desktop and in the Start menu. The app then downloads everything it needs, sets up an isolated Linux environment and opens a window in which you choose between three Flipper One modes and a separate **Flipper Zero emulator**:

- **FlipCTL preview** - the fast, stable test UI from the Flipper One image. Hardware features are simulated.
- **Real Flipper OS** - the actual Flipper OS kernel and initramfs, booted in QEMU (aarch64) on your PC. Experimental.
- **Flipper OS window** (since 18.0) - the real Flipper OS opens in its own window: the Flipper One with its live screen, clickable keys and a working **touchpad** on the left, **Files**, **Apps** and **Hardware** on the right. Upload files from Windows, install your own Flipper app bundles and launch them under **Apps**.
- **Flipper Zero emulator** - runs the real Flipper Zero firmware (STM32WB55) in Renode and shows it in a window that looks and works like the qFlipper desktop app: live screen with D-pad and keys, device information and a **file manager for the emulated SD card** (upload, download, rename, delete, new folders, backup and restore). It runs at real Flipper Zero speed, so a normal click is a short press and only a held key is a long press.

**New in 14.x: macOS (experimental).** Download `FlipperEmulator-18.4.pkg`, double-click it and the installer puts Flipper Emulator into *Applications* with an icon on your desktop - same window, same buttons, same functions. See [macOS](#macos).

**New in 13.x: Linux (experimental).** The same app now also runs on Linux (tested on Kali; Debian, Ubuntu, Arch and others, x86_64 and ARM64): same window, same buttons, same functions. Download the `.AppImage` for your PC and double-click it, and from then on it opens from its desktop icon like on Windows. See [Linux](#linux).

New in 10.x and 11.x: choose the **colorway** of your Flipper One (Stock, Snow, Desert, EVA-01, Moss), install the app as a **real program** with an icon, let the **Check for updates** button fetch new versions from GitHub, and use the **Community & Feedback** button to report bugs, share ideas, ask questions or show what you built.

> **Current release: 18.4.** All files are in `Public Releases/FlipperEmulator 18.4` (Windows `.exe`/`.bat`, Linux `.AppImage`/`.sh`, macOS `.pkg`, with `SHA256SUMS.txt`). Since 17.2 it brings the **Flipper window** (Flipper One with live screen, keys and touchpad, Files, Apps and Hardware in one window), the **official app catalogue** of Flipper OS in the Apps tab, **Wi-Fi and sound at the first start**, and the **simulated hardware**: a battery that Flipper OS shows, USB-C1 chargers, cables on ETH0 and ETH1 (with a laptop), the power meter and LEDs on the device for every colorway, and test Wi-Fi networks on request. Also **YouTube 1.1** and *Update* for older app versions. Details in the version sections below, starting with [Version 18.4](#version-184-development-build-colorways-test-networks-only-on-request). The real-OS mode itself remains experimental because QEMU emulates hardware the image was not built for.

> **Development build 18.4:** the LEDs, the power meter and the cables now sit exactly right on **every colorway** (Snow, Desert, EVA-01 and Moss are another picture than the stock one), there are **no test Wi-Fi networks unless you add them** in the Hardware tab (with three examples on one click), the **laptop on ETH1 always gets its address**, and the **Apps** tab offers **Update** when an older version of an app is installed (for example YouTube 1.0 -> 1.1). See [Version 18.4](#version-184-development-build-colorways-test-networks-only-on-request).

> **Development build 18.3:** the **Hardware** tab now sets up the Flipper's hardware like a real desk: a **battery** that Flipper OS shows (level, charging, power flow; set the level, let time run faster, plug a charger, a power bank, a laptop or a phone into **USB-C1**), **cables** drawn on the Flipper (network on ETH0, a **laptop on ETH1** with its own command line), the **power meter** and the **LEDs** on the device as on the real one, and **Wi-Fi networks around the Flipper** (three test networks, your own up to four, and a phone that rejoins so a capture always has a handshake). Click the ports on the Flipper picture to plug in and out. Also the **YouTube** app 1.1, which updates its YouTube part by itself when videos stop playing. See [Version 18.3](#version-183-development-build-battery-cables-and-networks).

> **Development build 18.2:** **Wi-Fi and the speakers work at the first start** of the real Flipper OS, with nothing to build: the ready-made drivers are now downloaded by Windows itself (a blocked network inside the Linux environment no longer stops them), there are drivers for the new Flipper OS build 2533, and a new install picks the newest Flipper OS build that has ready-made drivers. If something still fails, the Hardware tab says exactly why. See [Version 18.2](#version-182-development-build-wi-fi-and-sound-at-the-first-start).

> **Development build 18.1:** the **Apps** tab is one page: the **official app catalogue of Flipper OS** (Doom, Browser, Internet radio, Screen Recorder, SDR and USB tools, ...) and the community apps of this project in one list, with the filters *All / Official / Community / Installed*, **Open** and **Remove** for installed apps, and download progress. The whole window now looks like **qFlipper**: black, orange lines, pixel type. See [Version 18.1](#version-181-development-build-official-app-catalogue-qflipper-look).

> **Development build 18.0:** the real Flipper OS is now **one window** instead of two browser tabs: the Flipper on the left (live screen, every key clickable, keyboard shortcuts) and Files, Apps and Hardware on the right, in a cleaner dark-and-orange look. The **touchpad works**: swipe to move like the D-pad, tap for OK, or switch it to *Native* and Flipper OS gets a real touchpad input device (on-screen keyboard, apps that read the touchpad). See [Version 18.0](#version-180-development-build-one-window-working-touchpad).

> **Release 17.2:** Bluetooth works again with the PC's own adapter (like 16.7 to 17.0, a USB stick is preferred if one is plugged in), but every way back to Windows - *Give back to Windows*, *Stop All*, Start menu, uninstall - first turns Bluetooth off in the Flipper so it lets go of the adapter properly, then checks that Windows can start it. A wrong click can no longer leave Windows without Bluetooth. See [Version 17.2](#version-172-current-release-bluetooth-handed-back-cleanly).

> **Development build 17.1:** the Bluetooth built into your PC is **never** handed to the Flipper any more, so Windows can no longer lose its Bluetooth. Bluetooth in the Flipper uses a USB Bluetooth stick. If an older version left your PC without Bluetooth, 17.1 gives it back and says what to do. See [Version 17.1](#version-171-development-build-windows-keeps-its-own-bluetooth).

> **Development build 17.0:** a new **YouTube** app (rows of videos with pictures like on a smart TV, search, playback with sound), a redesigned **Bluetooth** app (devices as tiles with a picture of what they are instead of addresses), no more empty *powershell* window next to the app, and a smooth first switch from Flipper One to Flipper Zero. See [Version 17.0](#version-170-development-build-youtube-app-new-bluetooth-app-no-empty-window).

> **Development build 16.9:** fixes the real reason why Wi-Fi and sound were missing on the first start of the real Flipper OS and only worked from the second start on, and **Stop All** now gives the Bluetooth adapter back to Windows automatically. See [Version 16.9](#version-169-development-build-first-start-fixed-stop-all-gives-bluetooth-back).

> **Development build 16.2:** the File Manager has a new **Hardware** tab: speakers, microphone, Wi-Fi, Bluetooth and the network cable of the emulated Flipper in one place - what works, why something does not, and switches to turn each one on or off. See [Hardware tab](#hardware-tab) and [Version 16.2](#version-162-development-build-hardware-tab).

> **Development build 16.1:** the real Flipper OS now has **sound** on Windows and Linux (it plays on the PC's speakers), and on Windows it can use the **PC's Bluetooth adapter** (opt-in, through usbipd-win). See [Sound and Bluetooth](#sound-and-bluetooth) and [Version 16.1](#version-161-development-build-sound-and-bluetooth).

> **Development build 16.0:** the **Wi-Fi network of your PC** now also shows up in the Flipper's *Settings > Wi-Fi* (same name, on Windows and Linux also the same password). The Flipper is not connected automatically: you choose the network yourself, like on a real device (see [Wi-Fi of your PC in the Flipper](#wi-fi-of-your-pc-in-the-flipper) and [Version 16.0](#version-160-development-build-wi-fi-of-the-pc)).

> **Development build 15.1:** fixes the first installation with the newest Flipper OS: it stopped right after *"Looking for the FlipCTL preview"*, because Flipper Devices removed the preview from the images on 18 December 2026. 15.1 then downloads it from GitHub and checks it (see [Version 15.1](#version-151-development-build-flipctl-preview-download)).

> **Development build 15.0:** new **Terminal** button: a command line inside the running real Flipper OS (Windows, Linux and Mac), without typing a password. Use it to try the commands from the Flipper One documentation or to look around in the system (see [Terminal](#terminal) and [Version 15.0](#version-150-development-build-terminal)).

> **Development build 14.5:** fixes the QEMU download on Windows: the real Flipper OS stopped with *"The checksum file of this QEMU download could not be loaded"* (see [Version 14.5](#version-145-development-build-windows-qemu-download)).

> **Development build 14.4:** works with the newest Flipper OS again. Flipper Devices renamed the base profile of Flipper OS from *Minimal* to *Basic* on 11 December 2026, and since then the preview and the real Flipper OS stopped with *"The Flipper OS root filesystem was not found in the image"* on every system (see [Version 14.4](#version-144-development-build-flipper-os-basic-profile)). It also contains the fixes of 14.3 (Linux/Mac image check) and contains the Windows fix of 14.1 (13.8 and 14.0 did not open on Windows). It contains the macOS version from 14.0 (one `.pkg` file, macOS 14 or newer, Apple silicon and Intel), which has meanwhile started successfully on a first real Mac. Details in [macOS](#macos).

> **Security update 13.8 (development build):** 13.8 fixes the points of a security review: the local web services refuse requests from other web sites, the Flipper Zero emulator no longer listens on the network, downloads are checked against the checksums or signatures their publishers provide, the Linux administrator helper only allows its exact commands and the PowerShell start no longer uses `Invoke-Expression`. Everything looks and works the same for you. Details in [Version 13.8](#version-138-development-build-security-update) and in [SECURITY.md](SECURITY.md).

> **Disclaimer:** This is an unofficial community project. It is **not** affiliated with or endorsed by Flipper Devices or GitHub. This repository contains no Flipper software - the helper only downloads publicly available components from their official sources.
<img width="2400" height="1727" alt="flipper-emulator-collage" src="https://github.com/user-attachments/assets/5024e474-8151-4218-94f6-6b1eb5357a43" />


---

## Table of Contents

- [What is this?](#what-is-this)
- [Requirements](#requirements)
- [Quick Start](#quick-start)
- [The App Window](#the-app-window)
- [Colorways](#colorways)
- [Community and Feedback](#community-and-feedback)
- [Program, Start Menu and Updates](#program-start-menu-and-updates)
- [Console Menu and Command Line](#console-menu-and-command-line)
- [File Manager](#file-manager)
- [App store and microphone](#app-store-and-microphone)
- [Unofficial App Shelf](#unofficial-app-shelf)
- [Real Flipper OS Mode](#real-flipper-os-mode)
- [Flipper Zero Emulator](#flipper-zero-emulator)
- [Internet Access (NAT)](#internet-access-nat)
- [Terminal](#terminal)
- [Wi-Fi of your PC in the Flipper](#wi-fi-of-your-pc-in-the-flipper)
- [Sound and Bluetooth](#sound-and-bluetooth)
- [Hardware tab](#hardware-tab)
- [How It Works](#how-it-works)
- [What Gets Installed](#what-gets-installed)
- [Uninstalling](#uninstalling)
- [Reinstalling](#reinstalling)
- [Troubleshooting](#troubleshooting)
- [Limitations](#limitations)
- [Security Note](#security-note)
- [Linux](#linux)
- [macOS](#macos)
- [Version 18.4 (development build, colorways, test networks only on request)](#version-184-development-build-colorways-test-networks-only-on-request)
- [Version 18.3 (development build, battery, cables and networks)](#version-183-development-build-battery-cables-and-networks)
- [Version 18.2 (development build, Wi-Fi and sound at the first start)](#version-182-development-build-wi-fi-and-sound-at-the-first-start)
- [Version 18.1 (development build, official app catalogue, qFlipper look)](#version-181-development-build-official-app-catalogue-qflipper-look)
- [Version 18.0 (development build, one window, working touchpad)](#version-180-development-build-one-window-working-touchpad)
- [Version 17.2 (current release, Bluetooth handed back cleanly)](#version-172-current-release-bluetooth-handed-back-cleanly)
- [Version 17.1 (development build, Windows keeps its own Bluetooth)](#version-171-development-build-windows-keeps-its-own-bluetooth)
- [Version 17.0 (development build, YouTube app, new Bluetooth app, no empty window)](#version-170-development-build-youtube-app-new-bluetooth-app-no-empty-window)
- [Version 16.9 (development build, first start fixed, Stop All gives Bluetooth back)](#version-169-development-build-first-start-fixed-stop-all-gives-bluetooth-back)
- [Version 16.8 (development build, ready-made drivers, no more hanging first start)](#version-168-development-build-ready-made-drivers-no-more-hanging-first-start)
- [Version 16.7 (development build, Bluetooth with one click and back)](#version-167-development-build-bluetooth-with-one-click-and-back)
- [Version 16.6 (development build, sound and Bluetooth checks, diagnostics)](#version-166-development-build-sound-and-bluetooth-checks-diagnostics)
- [Version 16.5 (development build, sound fix, MP4 Player and Bluetooth apps)](#version-165-development-build-sound-fix-mp4-player-and-bluetooth-apps)
- [Version 16.4 (development build, plug and play sound and Bluetooth)](#version-164-development-build-plug-and-play-sound-and-bluetooth)
- [Version 16.3 (development build, driver build fix)](#version-163-development-build-driver-build-fix)
- [Version 16.2 (development build, Hardware tab)](#version-162-development-build-hardware-tab)
- [Version 16.1 (development build, sound and Bluetooth)](#version-161-development-build-sound-and-bluetooth)
- [Version 16.0 (development build, Wi-Fi of the PC)](#version-160-development-build-wi-fi-of-the-pc)
- [Version 15.1 (development build, FlipCTL preview download)](#version-151-development-build-flipctl-preview-download)
- [Version 15.0 (development build, Terminal)](#version-150-development-build-terminal)
- [Version 14.5 (development build, Windows QEMU download)](#version-145-development-build-windows-qemu-download)
- [Version 14.4 (development build, Flipper OS Basic profile)](#version-144-development-build-flipper-os-basic-profile)
- [Version 14.3 (development build, image check fix)](#version-143-development-build-image-check-fix)
- [Version 14.2 (development build, real Flipper OS fix)](#version-142-development-build-real-flipper-os-fix)
- [Version 14.1 (development build, Windows fix)](#version-141-development-build-windows-fix)
- [Version 14.0 (development build, macOS)](#version-140-development-build-macos)
- [Version 13.8 (development build, security update)](#version-138-development-build-security-update)
- [Version 13.7 (previous release)](#version-137-previous-release)
- [Version 13.0 (development build)](#version-130-development-build)
- [Version 12.2 (previous release)](#version-122-previous-release)
- [Version 12.1 (previous release)](#version-121-previous-release)
- [Version 11.5 (previous release)](#version-115-previous-release)
- [Version 11.4 (previous release)](#version-114-previous-release)
- [Version 11.3 (previous release)](#version-113-previous-release)
- [Version 10.6 (previous release)](#version-106-previous-release)
- [Version 9.1 (previous public release)](#version-91-previous-public-release)
- [Version 8.0 (previous public release)](#version-80-previous-public-release)
- [Version 7.11 (previous public release)](#version-711-previous-public-release)
- [Version 6.6 (previous public release)](#version-66-previous-public-release)
- [Version 5.3 (previous public release)](#version-53-previous-public-release)
- [Version 5.2 (previous development build)](#version-52-previous-development-build)
- [Version 5.1 (previous development build)](#version-51-previous-development-build)
- [Version 5.0 (development build)](#version-50-development-build)
- [Version 4.1 (previous public release)](#version-41-previous-public-release)
- [Version 4.0 (previous test build)](#version-40-previous-test-build)
- [Version 3.0 (test build)](#version-30-test-build)
- [Version 2.3 (previous stable release)](#version-23-previous-stable-release)
- [Contributing](#contributing)
- [License](#license)

---

## What is this?

The Flipper One software is under active development and is, by design, meant to run on the actual device. This project makes it possible to get a first impression of the interface - and to test it - directly on a Windows PC.

The helper provides three ways to use it:

### FlipCTL preview

The preview runs the **FlipCTL test version** of the Flipper One UI. It is rendered in your browser and talks to a local test server, so everything works without real hardware. Features that depend on physical components (Wi-Fi, modem, battery, GPIO, etc.) are **dummies**.

### Real Flipper OS

The real-OS mode boots the actual Flipper OS kernel and initramfs from the public Flipper One image inside QEMU. The image targets a Rockchip RK3576 (ARM) board, so the hardware is fully emulated on your PC. This is useful for testing the real system, but it is slower than real hardware and cannot use your PC's Wi-Fi, modem, battery or GPIO.

### Flipper OS + File Manager

The File Manager adds a small, separate web page for **your own files**. It runs inside the real Flipper OS and is available while the real OS is running. Upload files from Windows, organize them in folders, and open them in Flipper apps from `/home/user/Files`. The same page is also an **unofficial app shelf**: put a Flipper app bundle there, choose **Install**, and it appears in the real OS under **Apps**.

In 5.3, menu option **3** starts the Flipper OS (if it is not already running) and the File Manager, then opens both in two browser tabs. If the OS is already running, only the File Manager tab is added and the OS is not restarted. Menu option **8** performs a factory reset of the real Flipper OS. The helper also keeps a copy of your files on your PC, so they survive an uninstall and are restored automatically after a reinstall.

### File explorer, app store and microphone

The File Manager looks like the qFlipper desktop app (black window, amber frame, pixel font, folder grid) and has three tabs:

- **Files:** the real **file explorer of Flipper OS**, laid out exactly like the file view of qFlipper: back and forward buttons, a path bar, a reload button, a **Hidden files** switch and a grid of folders and files with the qFlipper icons. It shows the whole file system of the Flipper One (start in `/home/user/Files`, where apps save their files, for example the recordings of the Mic test app); the buttons *Files*, *Home*, *Apps* and *System* jump to the important places. **Double-click** opens a folder; the path bar can be clicked at every level. A **right-click** gives *Play* or *View* (recordings can be listened to directly in the page, pictures and text files are shown), *Download*, *Rename*, *Delete* and, for `.AppImage` files, *Install*, *Reinstall* and *Remove from Apps*. New folders and renames are typed directly into the grid like in qFlipper. Files can be uploaded with the upload button or by dropping them on the page. The keyboard works too: arrow keys, **Enter** (open), **Backspace** (back), **Delete**, **F2** (rename), **Ctrl+N** (new folder), **Ctrl+G** (reload), **Ctrl+A** (select all) and **Esc** (clear the selection). **Select several items (since 12.2):** press the left mouse button on an empty spot and drag a box over the items you want, like in the Windows explorer; the box scrolls the list along when you pull it to the top or bottom edge. **Ctrl+click** adds or removes single items, **Shift+click** selects a range, and holding **Ctrl** or **Shift** while drawing a box adds to the current selection. A **right-click on the selection** opens a menu that acts on all selected items at once: *Download* (several files), *Install* or *Remove from Apps* (several `.AppImage` files) and *Delete* (after one confirmation); the status line shows how many items are selected. **Safety:** everything can be viewed, but changes (upload, new folder, rename, delete) are only possible inside the home folder `/home/user`; other places, such as the system folders, are marked **read-only**. Live system files (`/proc`, `/sys`, `/dev`) cannot be opened.
- **Apps (one page since 18.1):** every app on one scrolling page with a search field and the filters **All**, **Official**, **Community** and **Installed**. **Official** apps are the app catalogue of Flipper Devices, the same one the Flipper One itself uses (games such as Doom, the browser, internet radio, screen recorder, SDR, USB and test tools, the Python and JavaScript runtimes): the emulated Flipper OS downloads, checks (SHA-256) and installs them itself through flipctl's own app manager, with the runtime a script app needs, and the row shows the download progress. **Community** apps are every `.AppImage` from the folders `AppCatalogue` and `AppCatalogue/OSINT` of this GitHub repository (another repository can be tried with `?repo=owner/name` behind the page address): your PC downloads the file, checks it against the repository's checksum (it must be a type-2 AppImage built for ARM64) and installs it into Flipper OS; a changed file shows **Update**, apps built for a PC (x86-64) are marked **PC only**. Installed apps have **Open** (starts the app on the Flipper) and **Remove**; under *Installed* you also see apps you put there yourself and the apps built into Flipper OS. **Import** (since 12.2) installs an `.AppImage` from your PC that is in no list, for example one you built yourself: click **Import** and choose the file (several at once are possible), or drop it onto the Apps tab or onto the Flipper. The page checks the file, explains in plain words what is wrong (for example that it is built for a PC), asks before it replaces an app of the same name and shows the progress. If GitHub does not answer, the community list first tries a mirror (jsDelivr) and otherwise shows the list saved last time; if the official catalogue cannot be loaded (for example because the emulated Flipper is offline), the page says so.
- **Microphone:** switch on **Turn on microphone** and allow the browser to use your PC microphone. The File Manager page converts the sound to 16 kHz, 16 bit, mono and hands it to a small virtual-microphone service inside Flipper OS (`http://127.0.0.1:8898/api/mic/pull?after=<position>`, status at `/api/mic/status`). Apps in Flipper OS read the sound from there; the service only answers to local addresses. **Keep the Flipper window (File Manager) open** while an app uses the microphone. If the browser delivers only silence for a few seconds, the page says so and suggests choosing another microphone. The virtual machine has no sound card, so built-in programs that look for a sound card (for example the *Voice recorder*) still report that no input device was found; only apps that use the virtual microphone hear your voice.
- **Mic test app:** `Mic-Test-1.0-aarch64.AppImage` in the `AppCatalogue` folder shows the level of the PC microphone and records while you hold the **A** key (a short tap on **A** or the key **B** starts and stops a recording). Recordings are saved as `mic-test-<date>.wav` in your Files and can be played in the **Files** tab. The source and a GitHub workflow that builds the app are in `AppCatalogue-Quellen/mic-test`.
- **MP4 Player app (since 16.5):** `MP4-Player-1.2-aarch64.AppImage` plays videos (MP4, MKV, WebM, MOV, AVI, MP3 ...) from your Files with sound on the PC speakers. It comes with a 12-second sample video that plays a tone on the left speaker, then the right, then both. Up/Down choose, Ok plays; while playing Ok pauses, Left/Right jump 10 s, Up/Down change the volume, Back returns to the list. Nothing to install on the Flipper: the decoder (a small LGPL build of FFmpeg) is inside the app. Before it plays, it checks which sound output really plays (PipeWire, PulseAudio, ALSA, or ALSA straight on the emulator's sound card) and shows it in the list; if the sound stops being taken, the video goes on without it instead of freezing. (1.2 only adds what the YouTube app needs: picture and sound from two files.) Source: `AppCatalogue-Quellen/mp4-player`.
- **Bluetooth app (since 16.5):** `Bluetooth-1.1-aarch64.AppImage` scans for Bluetooth devices and pairs, connects, disconnects and forgets them, using the PC's Bluetooth adapter that the emulator hands over (Hardware tab > Bluetooth > Set up, Windows). Since 1.1 the devices are **tiles with a picture of what they are** - keyboard, mouse, headphones, speaker, TV or screen, phone, computer, game controller, watch, printer, camera (from the device class Bluetooth reports, otherwise from the name) - with the name, *Connected* / *Paired* / *New* and the signal strength; the first tile searches for devices. Ok on a device opens it with a big picture and the actions (Pair and connect, Connect, Disconnect, Forget device). No addresses on the screen any more. Headphones and speakers then play the Flipper's sound. Source: `AppCatalogue-Quellen/bluetooth`.
- **YouTube app (since 17.0):** `YouTube-1.1-aarch64.AppImage` - YouTube like on a smart TV: a row of videos with pictures (Music, Gaming, News, Science & Tech, Funny, Nature, Cooking, Sports), Left/Right to choose, Up/Down to change the row, Ok to play. **Search** at the top (or the **Z** key) opens a keyboard on the screen; you can also simply type on the PC keyboard and press Enter. While playing: Ok pauses, Left/Right jump 10 s, Up/Down volume, Back returns to the videos. The video starts while it is still loading. It plays in 144p, which is exactly the panel's size and the easiest for the emulated Flipper. It needs the Flipper to be online (internet of the emulator) and uses the Python 3 of Flipper OS with yt-dlp inside the app; nothing to install. Source and licences: `AppCatalogue-Quellen/youtube`.

---

## Requirements

| Requirement | Details |
|---|---|
| **OS** | 64-bit Windows 10 or Windows 11 |
| **WSL 2** | Windows Subsystem for Linux 2. The helper installs it if it is missing. |
| **Virtualization** | Must be enabled in the BIOS/UEFI for WSL 2. |
| **Browser** | Microsoft Edge or Google Chrome recommended. All modes open in your default browser; one of Edge/Chrome is additionally used as a hidden device renderer for the preview. |
| **Disk space** | Plan for about 12 GB free during setup. The finished installation uses about 8-9 GB. |
| **Internet** | Required for setup and reinstall. Normal use works offline. |
| **RAM** | 8 GB recommended for the real OS. The preview runs on less. |
| **Administrator rights** | The app and QEMU do not need administrator rights. Windows may ask once for permission to enable WSL. |

---

## Quick Start

1. **Download** `FlipperEmulator 18.4.exe` from the folder `Public Releases/FlipperEmulator 18.4`. If you prefer a plain script, `FlipperEmulator 18.4.bat` does the same, but it cannot install or update itself.
2. **Double-click** the file. On the first start it asks whether to **install** the program:
   - **Yes** - the program is copied to your user folder, gets a Start menu entry, a desktop icon and an entry in **Apps & features**. No administrator rights are needed.
   - **No** - it runs from where it is (portable) and does not ask again.
3. **Wait** while the first-time setup runs. It downloads several GB and may take a while.
4. The app window opens. On the **Flipper One** page choose **Real Flipper OS** or **FlipCTL Preview**, or switch to **Flipper Zero** with the slider at the top left.
5. Your browser opens automatically for the Flipper One modes. Done.

> **First time using WSL?** If WSL is not set up yet, the helper starts its installation (you will be asked to confirm one administrator prompt). Windows may require a restart. The helper registers a one-time auto-resume, so setup continues after you sign in again. If it does not continue automatically, simply start the program again.

Windows SmartScreen may warn about the downloaded `.exe` because the file is not code-signed ("Windows protected your PC"). Choose **More info** and then **Run anyway** if you trust the source. The SHA-256 of every release is listed at the end of this file.

After the first successful setup, the helper stores its working copy in `%LOCALAPPDATA%\FlipperOneDemo` and creates Start menu shortcuts.

---

## The App Window

Starting the program opens one window with two pages. The slider at the top left switches between **Flipper One** (dark grey and orange) and **Flipper Zero** (white and orange).

**Flipper One page**

| Area | What it does |
|---|---|
| **Start** | *Real Flipper OS* (opens the Flipper window with Files, Apps and Hardware; until 17.2 there was a checkbox for the File Manager), *FlipCTL Preview* and *Power Meter Demo*. |
| **Appearance** | Choose the colorway of the Flipper One (see [Colorways](#colorways)). |
| **Manage** | *Stop All*, *Terminal* (command line inside the running real Flipper OS, see [Terminal](#terminal)), *Server Log* and *PC Backup*. |
| **Maintenance** | Factory reset of the real OS, Reinstall, and **Uninstall Everything**. |
| **Community & Feedback** (sidebar, orange) | Opens the community window, see [Community and Feedback](#community-and-feedback). |
| **Status and activity log** | Shows what is running and what the app is doing right now. The Cancel button stops long operations. |

**Flipper Zero page:** the launcher described in [Flipper Zero Emulator](#flipper-zero-emulator).

The orange **Community & Feedback** button and **Check for updates** sit in the sidebar of the window (see [Program, Start Menu and Updates](#program-start-menu-and-updates)). **Exit App** closes the window; a running preview or real OS keeps running in the background until you stop it.

---

## Colorways

The Flipper One in the preview and in the real Flipper OS is drawn as one picture of the device with a transparent opening for the live screen. A colorway replaces exactly that picture, so the screen and the button areas keep working as before.

Available colorways: **Stock** (the original picture), **Snow**, **Desert**, **EVA-01** and **Moss**. Pick one in the **Appearance** strip on the Flipper One page. A small preview shows how the device looks.

- **FlipCTL preview:** the new picture is used immediately. If the preview page is already open in the browser, reload it with **Ctrl+F5**.
- **Real Flipper OS:** the picture is written into the OS image while the OS is stopped (about 10 seconds) and shows at the next start. If the OS is running when you choose a colorway, the app tells you that it is applied at the next start.
- The choice is remembered. **Stock** puts the original picture back; the original is kept inside the image and the preview.
- The pictures are lossless, so dark tones stay smooth.
- A fresh image (after a reinstall or a factory reset) starts as Stock and gets your colorway again at the first start.

> **Why the real OS uses a different port per colorway:** the real Flipper OS web server tells the browser to keep the device picture without asking again. Without precautions the browser would keep showing a previous colorway under the same address. Therefore the real OS uses its own block of local ports per colorway (see [Port and safety](#port-and-safety)) and the browser always loads the right picture.

---

## Community and Feedback

Exchange with the community is an important part of this project. Whatever is on your mind, you are welcome to write: questions, wishes, ideas, feedback, bug reports, or results you achieved thanks to the emulator. Nothing is too small, and showing what you built motivates everyone.

The orange **Community & Feedback** button in the sidebar of the window opens a small window with four choices:

| Choice | For |
|---|---|
| **Report a bug** | Something does not work or looks wrong. |
| **Suggest an idea** | A feature, a change or a wish for the next version. |
| **Show what you made** | A success or a project that exists thanks to the emulator. |
| **Ask a question or say hello** | Questions, thanks, feedback or anything else. |

Your choice opens the matching form of this project on GitHub in your browser. You write there and press **Submit new issue**; you only have to type.

- **Nothing is sent by the program.** It only opens the page. The only things it fills in for you are the version of Flipper Emulator and of Windows, so that bug reports are easier to understand. You can change or delete them before you submit.
- **Posts on GitHub are public** and a free GitHub account is needed. Do not post passwords or personal data. Log files can contain your Windows user name in file paths.
- The forms are GitHub issue forms in `.github/ISSUE_TEMPLATE` of the repository (`bug.yml`, `idea.yml`, `other.yml`, `showcase.yml`; blank issues are switched off). They set the labels `bug`, `enhancement`, `question` and `showcase`.

The GitHub logo in the button is used only to link to GitHub, as GitHub's brand guidelines allow. GitHub and the GitHub logo are trademarks of GitHub, Inc.; Flipper Emulator is not affiliated with or endorsed by GitHub.

---

## Program, Start Menu and Updates

### Installing the program

On the first start the `.exe` offers to install itself (see [Quick Start](#quick-start)):

- Program: `%LOCALAPPDATA%\Programs\Flipper Emulator\FlipperEmulator.exe`
- Shortcuts: desktop and Start menu (**Flipper Emulator**) with the Flipper icon
- Entry in **Windows Settings > Apps > Installed apps** with the version number and an uninstall command

Only one window can be open at a time; starting the program again brings the open window to the front. If you start a newer `.exe` while an older version is installed, it offers to update the installed copy.

The program file contains the complete helper. Your data (Linux environment, images, settings) lives in `%LOCALAPPDATA%\FlipperOneDemo` and is not touched by updating or replacing the program.

### Check for updates

The **Check for updates** button in the window looks at the latest release of [github.com/wasabicover258/Flipper-Emulator](https://github.com/wasabicover258/Flipper-Emulator):

1. It compares the version of the release (taken from its tag, for example `v10.7`) with the installed one.
2. If a newer version exists, the window shows its version and the release notes and asks whether to install it.
3. If you answer **Yes**, the new `.exe` is downloaded from GitHub, checked, and replaces the program file. The app then restarts itself; your data and settings are kept.

Safety checks before the program file is replaced: the download address must be a GitHub address over HTTPS, the file must look like a Windows program of this app, the version must be newer, and the SHA-256 that GitHub publishes for the release file must match. If the new file cannot be put in place, the old program file is restored.

Updating only works when the app runs as the installed or portable `.exe` and its folder is writable. A `.bat` file cannot replace itself; in that case the button offers to open the download page instead. If no release exists yet, the button says so. When GitHub answers with a temporary error (for example "504 Gateway Time-out"), the check tries up to five times with growing pauses and then tells you plainly that the problem is on GitHub's side and not in your installation.

### Command line

The program accepts the same arguments as the console helper (`start`, `real`, `files`, `stop`, ...; see [Console Menu and Command Line](#console-menu-and-command-line)). With an argument it runs the classic helper with a visible console window instead of the app window. Two additional arguments belong to the program itself: `--no-install` (run without the install question) and `--uninstall` (remove the program, see [Uninstalling](#uninstalling)).

---

## Console Menu and Command Line

The app window is the normal way to use the helper. The original console helper still exists for scripting and for advanced users: start the program or the `.bat` with the argument `menu` to get the classic menu, or use one of the arguments below.

The console menu looks like this:

```
[1] FlipCTL preview  (fast, stable)
[2] Real Flipper OS  (experimental, QEMU emulation)
[3] Flipper OS in its own window  (screen, files, apps, hardware)
[4] Stop everything
[5] Uninstall everything
[6] Reinstall
[7] Show server log
[8] Reset Flipper OS  (factory reset, deletes apps and files)
[9] Exit
  Status: stopped
```

| Option | What it does |
|---|---|
| **1** | Starts the FlipCTL preview server and opens the UI in your browser. |
| **2** | Boots the real Flipper OS in QEMU and opens its window. If the OS is already running, it is reused and not restarted. |
| **3** | Starts the Flipper OS if needed and opens it in its own window (the Flipper next to Files, Apps and Hardware). If the OS is already running, only the window is opened (or brought to the front). |
| **4** | Stops the preview server, the hidden device browser and QEMU. The menu stays open, so you can start something else afterwards. |
| **5** | Copies the latest File Manager files to the PC backup, then removes the private Linux environment, all downloaded files, portable QEMU, settings and shortcuts. The PC backup is kept. |
| **6** | Performs a full uninstall and a fresh automatic reinstall. It restores the real Flipper OS if you used it before; otherwise the FlipCTL preview. File Manager files are restored automatically. |
| **7** | Shows the last lines of the preview server log. |
| **8** | Factory reset of the real Flipper OS. Asks you to type `RESET`, then stops everything, deletes the OS image (all apps, settings and files inside it) and the PC file backup. The helper, its downloads and the FlipCTL preview are kept. The next real-OS start creates a fresh Flipper. |
| **9** | Closes the menu. A running preview or real OS keeps running in the background. |

Press **Enter** to accept the default (**1**, FlipCTL preview), or type a number and confirm.

After every action the menu returns, so you can stop everything and then start another mode without starting the program again. The console stays open until you choose **9**.

> **Updating from an older version:** the first start of the real OS adds the File Manager to the existing image. This is a one-time step of about 10 seconds and keeps your apps and files. If you open option 3 in a session that was already running before the update, the helper offers one restart.

### Start menu shortcuts

On the first successful setup, these shortcuts are created under **Flipper One Demo** in the Start menu:

- **Flipper One Demo** - opens the app window.
- **Start FlipCTL Preview** - starts option 1 directly.
- **Start Real Flipper OS** - starts option 2 directly.
- **Open File Manager** - opens option 3 directly: starts the Flipper OS if needed and opens the Flipper window.
- **Open PC File Backup** - opens `%LOCALAPPDATA%\FlipperOneDemoFiles` in Explorer.
- **Flipper OS Terminal** - opens a command line inside the running real Flipper OS (see [Terminal](#terminal)).
- **Flipper Bluetooth (use the PC adapter)** - lets the Flipper use the PC's Bluetooth adapter (see [Sound and Bluetooth](#sound-and-bluetooth)).
- **Stop Flipper One** - stops everything.

### Command-line arguments

The program (and the `.bat`) accepts these command-line arguments:

| Argument | Action |
|---|---|
| `menu` | Open the classic console menu. |
| `start` | Start the FlipCTL preview and open the browser. |
| `stop` | Stop the preview, the hidden browser and QEMU. |
| `real` or `realos` | Start the real Flipper OS. |
| `files` | Start the real OS if needed and open the Flipper window (screen, files, apps, hardware). |
| `backup` | Open the PC file backup folder in Explorer. |
| `terminal` | Open a command line inside the running real Flipper OS (see [Terminal](#terminal)). |
| `bluetooth` / `bluetooth off` | Windows: let the Flipper use the PC's Bluetooth adapter / give it back to Windows (see [Sound and Bluetooth](#sound-and-bluetooth)). |
| `wifi off` / `wifi on` | Stop / start offering the Wi-Fi network of this PC in the Flipper (see [Wi-Fi of your PC in the Flipper](#wi-fi-of-your-pc-in-the-flipper)). |
| `log` | Show the last lines of the preview server log. |
| `wipe` | Uninstall Everything: remove all data, as the button in the window does (asks for confirmation). |
| `uninstall` | Remove everything without asking for confirmation. The latest File Manager files are backed up first. |
| `reset` | Factory reset of the real Flipper OS. Deletes the OS image and the PC file backup after you type `RESET`. |
| `qemu` | Download and prepare the portable QEMU emulator. |
| `install` | Set up or repair the installation without starting the app. |
| `reinstall` | Full uninstall and fresh setup, then restore the real Flipper OS if it was used before; otherwise the FlipCTL preview. Files are restored too. |
| `resume` | Internal one-time resume after a required Windows restart. |

`start`, `real` and `files` start what is needed and return immediately; the app keeps running in the background. Use **[4] Stop everything** or the `stop` argument to stop it. `stop`, `log`, `uninstall`, `qemu` and `install` run without prompts; `reinstall` asks for the YES confirmation and `reset` asks for `RESET`.

Example:

```bat
FlipperEmulator.exe start
FlipperEmulator.exe real
FlipperEmulator.exe files
FlipperEmulator.exe reset
FlipperEmulator.exe stop
FlipperEmulator.exe menu
```

### Stopping the app

The preview and the real OS keep running in the background, even if you close the console window. To stop them:

- Choose **[4] Stop everything** in the menu. The menu stays open, so you can start another mode right away.
- Use the **Stop Flipper One** Start menu shortcut.
- Run the file again with the `stop` argument.

Closing the console window or choosing **[9] Exit** does not stop a running instance. Stopping the app does not delete the PC file backup. The factory reset in option 8 does delete that backup.

---

## File Manager

The File Manager is a small file shelf for `/home/user/Files` inside the real Flipper OS. It is meant for everyday use: copy a file from Windows, then open it in an app or the App Manager without setting up SSH, SCP or a network share.

### Opening it

- Click **Real Flipper OS** in the app window, or choose **[3]** in the menu.
- Or use the **Open File Manager** Start menu shortcut.
- Or run `FlipperEmulator.exe files`.

Since 18.0 the File Manager is part of the **Flipper window**: the Flipper One on the left, **Files**, **Apps** and **Hardware** on the right (until 17.2 the OS and the File Manager were two browser tabs). If the real OS is already running, it is reused and only the window is opened; QEMU is not restarted.

### The Flipper window (18.0)

| Part | What it does |
|---|---|
| **The Flipper** | Live screen of the real Flipper OS, in your colorway. Every key is a click area: D-pad, OK, Back, App switcher, the five keys under the screen (Esc, View, Power, Edit, Run) and PTT. Hovering shows the name and the keyboard key; **Controls** in the top bar shows all of them. A key stays pressed as long as the mouse button is held (Power: 1 s = power menu). |
| **Touchpad** | *Navigate* (default): swipe = D-pad, tap = OK, mouse wheel = scroll, on every screen. *Native*: Flipper OS gets a real touchpad input device (`Flipper One Touchpad`, the same ranges as the Flipper One's own driver), used by flipctl's on-screen keyboard and by apps that read the touchpad; OK still confirms. Switch below the Flipper. |
| **Keyboard** | Arrows = D-pad, Enter = OK, Esc/Backspace = Back, Tab = App switcher, Z X C V B = the keys under the screen, A = push to talk, F9 = screenshot. It controls the Flipper while the Flipper has the focus (click it); typing in the side panel stays in the side panel. **Keys** shows the list. |
| **Top bar** | Whether Flipper OS is running, **Screenshot** (PNG, 4×), **Controls**, **Keys**, **Panel** (hide or show the side panel; drag its edge to resize it). |
| **Side panel** | **Files**, **Apps** and **Hardware** as before; an AppImage dropped onto the Flipper is installed. At the bottom: links to flipctl's App Manager and its own page. |

On Windows the window is an app window of Microsoft Edge (or Chrome) with its own profile in `%LOCALAPPDATA%\FlipperOneDemo\app-window`: its own taskbar button, no tabs or address bar, separate from your normal browsing. On Linux and macOS Chromium, Chrome, Edge or Brave are used the same way if one is installed, otherwise the default browser. If Flipper OS is stopped, the window says so and reconnects by itself when it runs again.

### What you can do

- **Upload** files with the button or by dragging them onto the page.
- **Download** files back to Windows.
- **Create folders**, **rename** and **delete** files or folders.
- Use **Unicode names**, spaces and normal Windows file names.
- **Select several items** by dragging a box with the left mouse button (or with Ctrl/Shift+click) and use the right-click menu to download, install or delete them together.
- **Install app bundles** from the folder into Flipper OS and launch them under **Apps** (see [Unofficial App Shelf](#unofficial-app-shelf)).
- **Import an `.AppImage` from your PC** with one click in the **Apps** tab, or by dropping it there.
- Open flipctl's **App Manager** from the link at the bottom of the side panel.

Your own files are stored in `/home/user/Files` inside the Flipper OS. Apps can open them there. Since 12.1 the explorer can show the whole file system, but it can only change things inside `/home/user`: the paths are checked on the guest side, so `..` tricks and links that point out of the home folder do not help.

### PC backup and restore

The helper keeps a copy of the folder on your PC:

```
%LOCALAPPDATA%\FlipperOneDemoFiles
```

- The copy is refreshed when the real OS starts and again before an uninstall.
- **Uninstall** (option 5) removes the emulator but keeps this folder.
- **Reinstall** (option 6) restores the folder into the fresh image, including subfolders, empty folders and Unicode names.
- The **Open PC File Backup** shortcut opens the folder in Explorer.
- If you no longer need the files, delete the folder manually.

The backup is a safety copy, not a live sync service: changes made while the real OS is running are copied to the PC at the next start or before an uninstall.

### Port and safety

The File Manager page uses `http://127.0.0.1:8898/` by default. The FlipCTL preview uses `http://127.0.0.1:8899/`. The real OS uses a block of ten local ports that depends on the colorway: Stock 8910-8919, Snow 8920-8929, Desert 8930-8939, EVA-01 8940-8949, Moss 8950-8959 (the first free port of the block is used). If a port is busy, the helper picks the next free one and opens the correct address automatically. Both services listen on **localhost only**; nothing is exposed to your local network. The upload endpoint checks the target path, rejects traversal attempts and writes files atomically. The install endpoint validates the AppImage header and only writes into `/home/user/Apps`.

Since 13.8 other web sites that are open in your browser cannot use the File Manager in the background: every change (upload, rename, delete, install, microphone) needs a secret that only the File Manager page itself carries, requests with a foreign origin are refused, and files from the Flipper OS are never shown as active web pages. If the page says it is outdated (after the OS was restarted), simply reload it.

---

## Unofficial App Shelf

Version 5.3 keeps the File Manager as a small, unofficial app store for the real Flipper OS and adds a native test app to show what a real bundle looks like. The workflow is the same as for the preinstalled apps: put a bundle in, install it, open **Apps**.

The `TestApps` folder next to the helper contains two ready-made bundles:

- `native-hello-aarch64.fap.AppImage` - a native SDL2 program (not a browser page) with its own ARM64 CLI helper. Upload it, install it, and start **Native Hello** under **Apps**.
- `shelf-test-aarch64.fap.AppImage` - the earlier browser-based test bundle, kept for comparison.

### Install an app

1. Start the real Flipper OS (option **2**) or open the File Manager (option **3**).
2. Open `http://127.0.0.1:8898/`.
3. **Quickest way (12.2):** open the **Apps** tab and click **Import AppImage…** (or drop the file on that tab). The page checks the bundle and installs it; skip to step 5.
   Alternatively, upload your Flipper app bundle or drag it onto the **Files** tab. The file stays in `/home/user/Files`.
4. Choose **Install** next to the file (right-click) and confirm. The page shows an **Installed** badge when the copy exists in the OS.
5. Open the **App Manager** link, or open **Apps** on the Flipper OS panel. The new app is listed there and can be started.

**Reinstall** replaces the installed copy with the file from Files, for example after you uploaded a newer build. **Remove** deletes the installed copy from the OS; the file in Files is kept. Close a running app before removing it.

### What the shelf accepts

The shelf installs Flipper app bundles, not arbitrary Windows or Linux programs:

- The file must end in `.AppImage` (commonly `myapp-aarch64.fap.AppImage`).
- It must be a type-2 AppImage with an ELF header, built for **ARM64 / aarch64**.
- Inside the AppImage's squashfs, at its root, there must be an `app.toml` with at least a non-empty `wayland` command. That manifest is what makes it a Flipper app; flipctl reads it without running the bundle.
- Stock desktop AppImages usually have no `app.toml`. The shelf may accept their file format, but Flipper OS will ignore them under **Apps**.

The shelf checks the AppImage header before copying, so wrong-architecture and type-1 images are rejected with a message. A successful install copies the bundle to `/home/user/Apps`, sets it executable and leaves the source in `/home/user/Files`. flipctl finds bundles anywhere under `/home/user/Apps`; top-level bundles appear directly in **Apps**, while bundles in subfolders are grouped by that folder (for example the preinstalled **Games** folder with Doom).

To build a compatible bundle, use the Flipper OS app bundler (`tools/appimage/build.sh apps/<name>` in the Flipper OS source tree). It produces an AppImage with `app.toml` and `AppRun` at the squashfs root.

### Trust and limitations

An installed bundle runs as code inside the emulated Flipper OS. The header check only verifies the format, not that the app is safe or works. **Only install bundles you trust.**

- The shelf itself only installs files you put into the File Manager. Apps from the built-in app store (AppCatalogue) are checked against the checksum in the repository before they are installed (13.8); apps you import yourself need a confirmation.
- GNU/Linux binaries built for x86, `.deb` packages and plain scripts are not supported.
- Removing an app deletes only its bundle. The app's work data under `~/.local/share/flipctl/apps/<key>` and its extracted manifest cache under `~/.cache/flipctl/bundles/<key>` may remain inside the image.
- A full reinstall creates a fresh image. Installed bundles are not part of the PC file backup, so keep the `.AppImage` files in Files and install them again after a reinstall.
- The app must draw its own screen and be compatible with the Flipper OS UI stack; a generic desktop application only works if it was built for Flipper OS.

---

## Real Flipper OS Mode

The real-OS mode is experimental. It boots the actual Flipper OS kernel and initramfs from the public image, with the image's root filesystem mounted read-write.

- **Emulation:** QEMU `virt` machine with a Cortex-A72 CPU and TCG software emulation. No ARM hardware is required.
- **Internet:** automatic. The guest uses QEMU user-mode networking (NAT), receives `10.0.2.15` by DHCP and can reach the host at `10.0.2.2`, DNS at `10.0.2.3` and the internet. Nothing has to be configured, inside or outside the guest.
- **Memory/CPU:** The helper sizes QEMU to your PC (2-4 GB RAM, up to 4 vCPUs).
- **First start:** Usually 1-3 minutes. Slower PCs may take longer. The helper waits up to 7 minutes before showing a warning.
- **One-time setup:** On the first real-OS start, the helper adds the DHCP profile and, in 5.0 and later, the File Manager and app shelf service to the image. This takes about 20 seconds in total; keep the console window open until those steps have finished. If interrupted, the next start safely retries.
- **URL:** `http://127.0.0.1:<port>/`, where the port depends on the chosen colorway (for example 8940 for EVA-01). The helper opens the correct address automatically; if the port is busy it takes the next free one.
- **Persistence:** The raw image is writable, so changes made inside the emulated OS persist until you reinstall, including apps installed from the shelf. Your File Manager files are also mirrored to the PC and restored after a reinstall.
- **Installed apps:** Apps installed in the image can be started from the Apps page or the in-OS App Manager. Doom, for example, starts and renders on the emulated panel. Starting a hosted app can take a few minutes under software emulation.
- **App rendering:** QEMU has no GPU, so hosted apps use SDL's software renderer and a software compositor. Apps that require a real GPU may still not work.
- **Hardware:** Wi-Fi, modem, battery, GPIO and other physical features are not available. Errors about missing hardware are expected.
- **QEMU source:** If a system QEMU is already installed, it is reused. Otherwise a portable QEMU is downloaded and unpacked under the app folder. No administrator rights are needed.

---

## Internet Access (NAT)

The real Flipper OS runs with internet access out of the box. QEMU provides user-mode networking (NAT), so no network bridge, no administrator rights and no Windows firewall rule are required.

| From the guest | Address | Meaning |
|---|---|---|
| Guest IP | `10.0.2.15` (DHCP) | Assigned automatically by QEMU |
| Gateway / host | `10.0.2.2` | The Windows PC that runs QEMU |
| DNS | `10.0.2.3` | QEMU's DNS forwarder |
| Internet | any | TCP/UDP and ICMP are forwarded through the host |

How it works:

- QEMU starts with `-netdev user,id=net0` and a `virtio-net` adapter with a fixed MAC address.
- The first time the real OS starts, the helper adds one small file to the image: `/etc/systemd/network/10-qemu-nat.network`. It matches only the `virtio_net` driver, so real Rockchip hardware is never affected. The file is written to a temporary name first and then renamed, so an interrupted write cannot leave a half-written profile.
- On every boot, `systemd-networkd` applies that profile, requests an address by DHCP and passes gateway and DNS to the system.
- The profile is stored in the image, so it survives reboots. A reinstall re-creates it automatically.
- The helper writes it only once. If the write fails or is interrupted, the image keeps its previous behaviour, the built-in DHCP fallback still works and the next start retries.

Notes:

- **Outbound only.** The guest can reach the internet and the Windows host. Incoming connections are not forwarded, except the UI, File Manager and terminal (SSH) ports that the helper publishes on `127.0.0.1`.
- `10.0.2.2` is the **Windows host**, not the WSL distribution. WSL has its own virtual network behind Windows.
- Wi-Fi, modem and Bluetooth errors in the guest log are expected: that hardware does not exist in QEMU. They do not block the boot and do not affect internet access.
- The `stun.services.mozilla.com` messages in the flipctl log are harmless: that hostname no longer exists.

---

## Terminal

Since 15.0 the **Terminal** button (page *Flipper One*, row *Manage*) opens a command line inside the running **real Flipper OS**. It is the same shell you would get over SSH on a real Flipper One.

1. Start **Real Flipper OS** (with or without the File Manager) and wait until it is running.
2. Click **Terminal**. A terminal window opens and you are logged in as `user`.
3. Type commands, for example `uname -a`, `ls`, `ip a` or the commands from the Flipper One documentation. Close the session with `exit`.

How it works:

- Flipper OS has an SSH server. QEMU forwards it to a port on `127.0.0.1` of your PC (8960 or the next free port up to 8969), so it cannot be reached from the network.
- On the first start, the program creates its own SSH key (`ssh/id_ed25519` in the program's data folder) and adds the public key to `/home/user/.ssh/authorized_keys` inside the image, so the terminal opens without a password. Other keys in that file are kept. If this step fails, the terminal still works and asks for the password `user`.
- **Windows:** uses the OpenSSH client that is part of Windows 10/11 (`ssh.exe`). If it is missing: *Settings > System > Optional features > OpenSSH Client*.
- **Linux:** opens your terminal program (GNOME Terminal, Konsole, Xfce Terminal, xterm and others) and needs the OpenSSH client (`ssh`, on most systems already installed).
- **macOS:** opens the *Terminal* app. The session goes through the private Linux environment, because the Flipper OS runs there.
- Command line: `FlipperEmulator.exe terminal` (Windows), `flipper-emulator terminal` (Linux).

**Doom and other apps:** apps are installed and started most easily with the **App Manager** inside Flipper OS (Doom is in the *Games* folder). The terminal is for everything else. Under software emulation, starting an app can take a few minutes, and apps that need a real GPU or real Flipper hardware may not work.

Notes:

- The terminal works only while the real Flipper OS is running (not with the FlipCTL preview, which is not a full system).
- A Flipper OS that was started by an older version has no terminal port. Stop it once and start it again with 15.0.
- After a new Flipper OS image (Reinstall, Reset, newer build) the key is added again automatically and the new host key is accepted on the first connection.

---

## Wi-Fi of your PC in the Flipper

Since 16.0 the real Flipper OS shows the **Wi-Fi network your PC is connected to** in *Settings > Wi-Fi*, with the same name. The Flipper is **not** connected to it automatically: you open the Wi-Fi settings on the Flipper, choose the network and enter its password, exactly like on a real Flipper One.

1. Start **Real Flipper OS** while your PC is connected to Wi-Fi. The first time, the program prepares a Wi-Fi driver for the Flipper (see below); this takes a few minutes once.
2. On the Flipper, open *Settings > Wi-Fi*. Your network appears in the list.
3. Choose it and enter the password of your Wi-Fi. The Flipper connects and gets an address; internet works through it.

How it works:

- QEMU cannot emulate a Wi-Fi chip, and the Flipper OS kernel has no simulated one. The program therefore builds the Linux driver **`mac80211_hwsim`** (simulated Wi-Fi radios) once for the exact kernel of your Flipper OS image: it downloads only the needed part of Flipper Devices' own kernel source (`flipperdevices/flipper-linux-kernel`, about 40 MB) at the commit the image was built from - git checks every file against that commit - and uses the image's own kernel configuration. Nothing of the kernel itself is changed.
- Inside the Flipper OS the driver creates two radios: one is the Flipper's own Wi-Fi (managed by NetworkManager, like a real Wi-Fi chip), the other one is a small access point with the name of your PC's network in a separate network namespace, with DHCP and internet through the emulator. It never reaches your real Wi-Fi or any other device: it exists only inside the emulator.
- **Password:** on Windows and Linux the program reads the password of the network from the system (Windows profile export, NetworkManager), so the same password works in the Flipper. It is stored only inside the Flipper OS image on your PC (readable only by root inside the emulator), as the derived WPA key. If the system does not give it out (for example Windows without administrator rights in some setups, or a company login), the network in the Flipper has no password. **On the Mac** only the name is read (the Keychain would ask for your password every time), so the network there has no password.
- **Windows:** usually nothing is built: the project has ready-made drivers for the Flipper OS builds in `drivers/` (see [drivers/README.md](drivers/README.md)), and since 18.2 Windows downloads them itself and checks them (SHA-256 and kernel version). A new install chooses the newest Flipper OS build with ready-made drivers. Only for a Flipper OS build without them the driver is built in the private Linux environment (WSL); the compiler and tools are installed there once (about 300 MB).
- **Linux:** the compiler for ARM64 and the build tools are installed once through the administrator helper (apt, pacman or dnf; new helper commands `wifi-info`, `wifi-deps`, `guest-wifi on|off`).
- If the network or its password changes on your PC, the next start of the real Flipper OS updates it. A new Flipper OS image with a new kernel builds the driver again automatically.
- If anything fails, the real Flipper OS still starts normally - just without Wi-Fi (internet over the emulated Ethernet works as before).
- **Turn it off:** `FlipperEmulator.exe wifi off` (Windows) or `flipper-emulator wifi off` (Linux); on the Mac create an empty file named `wifi-off` in `~/Library/Application Support/FlipperOneDemo`. The network is removed from the Flipper OS at the next start. `wifi on` turns it on again.

---

## Sound and Bluetooth

### Sound

Since 16.1 the real Flipper OS plays its sound (videos, games, system sounds) on the **speakers of your PC**. Before, it was silent: QEMU had no sound card, and the Flipper OS kernel has no driver for QEMU's sound card.

- QEMU gets a virtio sound card (`virtio-sound-device`, QEMU 8.2 or newer; since 16.5 on the modern virtio-mmio transport with `-global virtio-mmio.force-legacy=false`, because the Flipper OS sound driver refuses legacy virtio devices), played with DirectSound on Windows and PipeWire, PulseAudio or ALSA on Linux.
- The driver for it (`virtio_snd`) is built once for the exact kernel of the Flipper OS image, together with the Wi-Fi driver (see [Wi-Fi of your PC in the Flipper](#wi-fi-of-your-pc-in-the-flipper)): same source, same checks. A start of the Flipper OS loads it; it only runs in the emulator.
- **macOS:** no sound yet. The Flipper OS runs in a virtual machine there that has no sound output.
- Software emulation is slow, so sound can stutter when the Flipper is busy.

### Bluetooth (Windows, opt-in)

QEMU cannot emulate a Bluetooth chip, and a simulated one could not reach your real Bluetooth devices. Flipper Emulator therefore hands a real Bluetooth adapter of your PC to the emulated Flipper: a **USB Bluetooth stick** if one is plugged in, otherwise **the Bluetooth of your PC**.

**How:** open the **Hardware** tab of the File Manager and click **Set up** under Bluetooth. Windows asks once (Yes/No); with Yes the adapter belongs to the Flipper. While the Flipper has it, Windows cannot use it, so Bluetooth devices of the PC disconnect. Then install the **Bluetooth** app from the Apps tab to pair and connect devices on the Flipper. Flipper Emulator installs usbipd-win (open source, also used for WSL) if needed, finds the adapter, hands it over and the running Flipper attaches it right away - no restart.

**Back to Windows:** **Give back to Windows** (Hardware tab or Start menu: *Flipper Bluetooth - give back to Windows*) returns it for good; **Stop All** returns it and the next start of the real Flipper OS asks once to hand it over again (No = Windows keeps it); *Uninstall* returns it too.

**Since 17.2 every way back is clean.** A Bluetooth chip keeps the firmware Flipper OS (Linux) loaded into it. If Windows takes it back while the Flipper still uses it, or after the emulator was simply ended, Windows cannot start it any more (device manager: *Error*) until the PC has been without power. So before Windows gets the adapter back, Flipper Emulator always turns Bluetooth off in the Flipper first and waits until the Flipper has let go of it - the same as clicking *Turn off* first. If the Flipper does not let go within 30 seconds, the adapter is **not** given back and the app says what to do. Afterwards it checks in the device manager that Windows can start the adapter, restarts it once if needed, and if that does not help, explains the fix (shut down, unplug for 30 seconds, switch on). When the app window opens and the adapter is still handed over although no Flipper OS is running (for example after the PC was switched off without Stop All), it is given back right away.

Important:

- It only works if the adapter is connected over USB (most internal ones are; a USB Bluetooth stick works too) and if the Flipper OS has the firmware for the chip.
- While the adapter is handed over, usbipd-win offers it on port 3240 of the PC; depending on the Windows firewall, other computers in your network could reach it too. Give it back when you do not need it.
- **Linux and macOS:** not yet.

---

## Hardware tab

Since 16.2 the File Manager (`http://127.0.0.1:8898`, opened with the real Flipper OS) has a **Hardware** tab instead of the Microphone tab. It shows every piece of emulated hardware with its state, the reason when something does not work, and a switch:

| Hardware | What it is | Switch |
|---|---|---|
| **Speakers** | Sound of Flipper OS on the PC's speakers (QEMU sound card + driver, see [Sound](#sound)). *Play test sound* plays a tone through the Flipper's audio server. | Off = the sound card is unplugged |
| **PC microphone** | Same as before: the PC microphone for apps in Flipper OS. | Turn on / off |
| **Wi-Fi** | The Wi-Fi network of the PC in the Flipper's Wi-Fi settings, or the open demo network "Flipper Emulator" if the PC uses a cable. Shows whether the Flipper is connected. | Off = the Flipper has no Wi-Fi chip |
| **Bluetooth** | The PC's Bluetooth adapter (Windows, set up with the Start menu entry *Flipper Bluetooth*). Shows whether it is attached and working. | Off = the adapter stays with the PC |
| **Network cable** | The emulated Ethernet (`ETH0`, `10.0.2.15` in *Settings > Network > Ethernet*). This is the connection the emulator always had - it is not the Wi-Fi. | Off = no internet (the Flipper's screen and the File Manager keep working) |
| **Battery & power** (18.3) | The pack of the Flipper One (24 Wh) as Flipper OS sees it: level, charging or not, power flow, time until full or empty, and the power meter on the side of the device. The power use follows what the Flipper does (CPU, Wi-Fi, cables, GPIO). | Battery level, time (stays put, real, 10x, 60x), what is in **USB-C1** (nothing, 5 V charger, USB-PD charger, power bank, laptop, phone that the Flipper charges), 5 V for a GPIO module |
| **Cables** (18.3) | ETH0 (network of the PC), ETH1 with a **laptop** (it gets an address from the Flipper, which shares its connection) and USB-C1, drawn on the Flipper picture. *Run* executes a command on the laptop (root inside the simulated laptop, at most 25 s); buttons for address, ping, name lookup and route. | Plug in / unplug - also by clicking the port on the Flipper picture |
| **Test Wi-Fi networks** (18.3, since 18.4 only if added) | Simulated access points inside the emulator, like networks near a real Flipper, next to the real network of the PC in *Settings > Wi-Fi*. None by default; one click adds an example: *Flipper Lab* (WPA2, password `flipperone`, strong), *Coffee Shop Free WiFi* (open), *HomeNet* (WPA2, weak password `correct horse battery`, far away). A phone can join the first network with a password every 40 seconds, so a capture always contains a handshake. They reach the internet through the PC. | Add, edit (name, password, signal, 2.4 or 5 GHz) and remove (at most 4), on/off, phone on/off |

- The switches are remembered inside the Flipper OS and also apply after a restart.
- When something does not work, the tab says why - for example *"The drivers for Wi-Fi and sound could not be prepared on this PC: ..."*, *"QEMU on this PC has no virtio sound card"* or *"the audio server is not running"*. Please send a screenshot of this tab when you report a hardware problem.
- How it works: the File Manager runs as the normal user of Flipper OS. A switch writes a small request file, and a small service of the emulator (as root, only in the emulator) switches the hardware. The PC side passes what it found (drivers, sound, Wi-Fi network) to Flipper OS on the kernel command line.

---

## Flipper Zero Emulator

Besides the Flipper One modes, the app has a **Flipper Zero** page that runs the real Flipper Zero firmware on an emulated STM32WB55 using [Renode](https://renode.io/) inside the same WSL environment. It builds on the community project [d4rks1d33/Flipper-Zero-Emulator](https://github.com/d4rks1d33/Flipper-Zero-Emulator), which the helper downloads at install time; this repository contains none of it.

**The Zero page works like a launcher:**

- **Status badge** - shows whether the emulator is installed (*Installed*, *Running* or *Not installed*).
- **Install Emulator / Reinstall Emulator** - one button: *Install* when the emulator is missing (about 15-30 minutes, first time only; the private Linux environment is created automatically if needed), *Reinstall* when it is already there.
- **Firmware selector** - *Official* (stock firmware, 1.5.1 by default, plus its resources), *Momentum*, or *Custom file* (your own `.bin`, `.dfu` or update package, chosen with **Browse...**).
- **Version...** - next to the selector (for *Official* and *Momentum*). Pick the firmware version to emulate from a list or type one. Choose **the same version as your real Flipper Zero**: apps (`.fap`) are built for one firmware version and stop with *Outdated App* on a newer one.
- **Start / Stop** - one button. **Start** prepares the firmware and the emulated SD card, starts Renode and opens the Flipper Zero window; while the emulator runs the same button becomes **Stop**.
- **Open Display** - reopens the Flipper Zero window if you closed it.
- **Reset Flash** - restores the bundled stock firmware in the emulated flash.
- **Exit App** - closes the window (top right, on both pages).

### The Flipper Zero window (qFlipper style)

Since 9.0 the emulator opens in a window that is modelled on the qFlipper desktop app, so it feels like a real Flipper Zero connected to a PC. It has three parts:

- **Device page** - the emulated Flipper with its live screen, firmware version, build date, SD card usage and hardware information. The **Stream** view shows the screen large with an on-screen D-pad and a Back button.
- **Controls** - arrow keys or `W` `A` `S` `D` = D-pad, `Enter` or `Space` = OK, `Backspace` or `Esc` = Back. The on-screen buttons work with the mouse: a click is a short press, holding is a long press, and two quick clicks are two presses (for example two lines down in a list).
- **File manager** - browse the emulated SD card (`/ext`) and **upload** files or folders, **download** them, **rename**, **delete** and **create folders**. Open **Advanced** for **Backup** and **Restore** of the whole SD card to a `.tgz` file. The window reads and writes the SD card image directly, so nothing has to be mounted.

Notes:

- **First start:** the window runs with a private Python and PySide6 (Qt for Python). They are downloaded once (about 100 MB) into the app folder and are removed again by **Uninstall Everything**. If they cannot be prepared, the helper falls back to the simple display window of 8.0.
- **Changing files pauses the emulator briefly.** Upload, rename, delete and new folders pause the emulated firmware for a moment so that it does not write to the SD card at the same time. If a new file does not show up on the emulated Flipper at once, open the app or folder on the Flipper again.
- **Switched off on purpose:** firmware update, repair, erase and reinstall of qFlipper do not exist for an emulator and are greyed out. Use **Reset Flash** and the firmware selector in the launcher instead.
- **Based on qFlipper:** the window reuses the look of qFlipper (GPL-3.0). Names, logos and the app icon were replaced. See [License](#license).

**Real-time speed (since 7.11):** the emulated firmware used to run its internal clock two to seven times faster than real time, so a normal click was read as a long press. The helper now applies a small, repeatable patch to the emulator before every start (the firmware is not modified). The firmware clock stays within about 2 % of real time, a press shorter than roughly 300 ms is a short press and a longer one is a long press.

**Limitations:** this is an emulation of the processor and basic peripherals. Radio (Sub-GHz, NFC, RFID, Bluetooth), infrared and USB are not emulated, and apps that need them will not run. Apps built for another firmware API need the matching firmware version (see **Version...**). The qFlipper-style window only works with this emulator; it cannot connect to a real Flipper Zero.

---

## How It Works

1. **WSL check** - verifies that WSL 2 is available and installs it if necessary. This is the only step that may ask for administrator permission and may require a restart.
2. **Private Linux environment** - imports an Ubuntu 24.04 base system as a dedicated WSL distribution named `FlipperOne`. Your existing WSL distributions are not touched.
3. **Image download and decompression** - downloads the public Flipper One image (about 2 GB compressed) and decompresses it to a raw image of about 6 GB with portable zstd. The compressed download is deleted afterwards; the raw image is kept because the real-OS mode needs it.
4. **Extraction** - mounts the image read-only inside the private WSL distribution and extracts the FlipCTL preview UI, the kernel and the initramfs.
5. **Preview setup** - installs Node.js inside the private environment, runs the FlipCTL test server on port 8899 and starts a hidden Edge/Chrome instance that identifies itself like the device browser.
6. **Real-OS image setup** - on the first real-OS start, mounts the image read-write once and adds:
   - a matching `systemd-networkd` DHCP profile for the QEMU network adapter;
   - the File Manager and app shelf service and page under `/usr/local/lib/flipper-one-demo`, enabled as `flipper-files-shelf.service`;
   - the folders `/home/user/Files` with a short README and `/home/user/Apps` for your own app bundles.
7. **Real-OS startup** - uses an existing system QEMU or prepares the portable QEMU. It then boots the extracted kernel and initramfs with the raw image, forwards the localhost ports to the guest and waits for the web UI.
8. **File backup and restore** - before starting QEMU, the helper exports `/home/user/Files` to `%LOCALAPPDATA%\FlipperOneDemoFiles` (only if the File Manager is already installed). Before an uninstall it exports again. After a fresh install it imports the PC copy.
9. **Browser** - opens the preview, the real OS or the File Manager in your normal browser. Everything runs locally; no cloud service is involved.

---

## What Gets Installed

| Component | Purpose | Source |
|---|---|---|
| Flipper One Linux image (about 2 GB compressed, about 6 GB raw) | Preview UI and real-OS filesystem | `dl-linux-images.flipp.dev` |
| Ubuntu 24.04 WSL base system (about 350 MB download) | Private Linux environment | `cloud-images.ubuntu.com` |
| Node.js 22.11.0 | Preview server | `nodejs.org` |
| zstd 1.5.7 | Decompress the Flipper One image | GitHub (`meta/zstd`) |
| 7-Zip 23.01 | Unpack the portable QEMU installer | `7-zip.org` |
| Portable QEMU (only if no system QEMU is found; about 200 MB download, about 1.2 GB unpacked) | Real-OS emulation | `qemu.weilnetz.de` |
| Python 3.12 embeddable package (about 10 MB; only for the Flipper Zero window) | Runs the Flipper Zero window | `python.org` |
| PySide6 / Qt and shiboken6 6.12 (about 100 MB; only for the Flipper Zero window) | Draws the Flipper Zero window | `pypi.org` (checked against the SHA-256 published there) |
| Microsoft Visual C++ runtime (only if missing) | Needed by Qt | `aka.ms/vs/17/release/vc_redist.x64.exe` (Microsoft) |
| Flipper Zero window files (about 1 MB, embedded in the helper) | Window, SD card access, license texts and sources | Included in the `.bat` |
| File Manager and app shelf service (about 50 KB, embedded in the helper) | Upload page, app install API and file API inside the real Flipper OS | Included in the `.bat` |
| Program file `FlipperEmulator.exe` (about 5 MB; only if you chose to install) | The program with the Flipper icon | Copied from the file you started |
| Colorway pictures (about 4 MB, embedded in the helper) | Flipper One colorways | Included in the `.bat` / `.exe` |
| WSL itself (only if it was missing) | Windows component | Microsoft |

Everything the helper manages is stored in:

- `%LOCALAPPDATA%\FlipperOneDemo` - app files, image, logs, tools, optionally QEMU and, for the Flipper Zero window, the private Python in `python` and the window files in `zero-ui`
- `%LOCALAPPDATA%\FlipperOneDemoFiles` - your File Manager files (kept by the console uninstall, removed by Uninstall Everything)
- a private WSL distribution named `FlipperOne`
- Start menu shortcuts under **Flipper One Demo**
- if you installed the program: `%LOCALAPPDATA%\Programs\Flipper Emulator`, the desktop icon, the Start menu entry **Flipper Emulator** and the **Apps & features** entry

If QEMU is already installed system-wide, it is reused but not modified. Nothing else is installed outside these locations, apart from WSL itself if it was missing.

### Disk space

- Finished installation: about **8-9 GB** (the Flipper Zero window adds about 0.5 GB) (about 6 GB image + about 2 GB WSL distribution, plus tools and optional portable QEMU).
- During setup: plan for about **12 GB free** because the compressed download, the raw image and the Linux environment exist at the same time.
- The PC file backup uses as much space as the files you upload.

---

## Uninstalling

**Uninstall Everything** (in the app window, on the Flipper One and on the Flipper Zero page) removes *everything* the helper has put on your PC so that all of the disk space is free again. Type **DELETE** to confirm. This does **not** keep a backup.

It removes:

- the private WSL distribution `FlipperOne`, including the Flipper Zero emulator and Renode
- the complete `%LOCALAPPDATA%\FlipperOneDemo` folder (Flipper OS image, portable QEMU, helper tools, the private Python and the Flipper Zero window, downloads, logs, browser profile)
- `%LOCALAPPDATA%\FlipperOneDemoFiles` (your File Manager files and the PC backup)
- downloaded Flipper Zero firmwares and installer scripts in the Windows temp folder
- the Start menu shortcuts and the one-time auto-resume entry
- **if the program was installed (10.4 and later): the program itself** - `FlipperEmulator.exe`, its folder, the desktop icon, the Start menu entry and the **Apps & features** entry. The window closes when everything is gone.

It does **not** remove: other WSL distributions, WSL itself (a Windows feature), a system-wide QEMU installation, or the file you downloaded (the `.exe` or `.bat` in your Downloads folder).

The same is available on the command line with `FlipperEmulator.exe wipe`.

**Removing the program from Windows:** you can also uninstall it under **Settings > Apps > Installed apps > Flipper Emulator**. It first asks whether to remove the program only, and then whether to delete all data as well (Linux environment, images, downloads and File Manager files).

The console menu option **[5] Uninstall everything** (and the `uninstall` argument) still exists for the older, gentler removal: it first copies your File Manager files to `%LOCALAPPDATA%\FlipperOneDemoFiles` and keeps that backup folder.

If files remain, close all browser windows and try again; if the WSL distribution is busy, restart Windows and repeat. Afterwards starting any function simply installs it again.

---

## Reinstalling

Run the file and choose **[6] Reinstall**. Type **YES** to confirm.

A reinstall performs a complete uninstall followed by a fresh automatic setup. It needs an internet connection and the same free disk space as the first installation.

The helper remembers whether you actually used the real Flipper OS. After a reinstall it restores that mode automatically:

- real Flipper OS if you used it before
- FlipCTL preview otherwise

If you used the File Manager, its files are restored from `%LOCALAPPDATA%\FlipperOneDemoFiles` into the fresh image, including subfolders, empty folders and Unicode names. Installed app bundles are not restored automatically: keep the `.AppImage` files in Files and install them again from the shelf. You can switch modes at any time with **[1]** and **[2]**.

---

## Troubleshooting

### Is it a bug, my PC, or a temporary problem?

Since 11.5 every failed download, update check or setup step is sorted into a cause. The window and the activity log say **what this means** in plain words, so you know whether to wait, to change something on your PC, or to report a bug:

| What the message says | Cause | What to do |
|---|---|---|
| **Temporary problem outside of Flipper Emulator** | The server answered with an error or too slowly (for example HTTP 502, 503, 504, a timeout or a rate limit). Not a program bug, not your PC, not your internet connection. | Wait a few minutes up to a few hours and start the action again. Everything already downloaded is kept. For GitHub, [githubstatus.com](https://www.githubstatus.com) shows whether it has problems. |
| **The server could not be reached** | No connection at all: this PC is offline, a firewall, VPN or proxy blocks it, or the server is down. | Check whether websites open in your browser. If not, fix the connection; if yes, the server is probably down. Then try again. |
| **The secure connection was interrupted** | HTTPS could not be set up: usually security software, a proxy or a wrong date or time on this PC. | Check the date and time of the PC, try another network, then try again. |
| **The download arrived damaged** | The file is incomplete or damaged, mostly because the connection broke off. | Try again; the damaged file is thrown away. If it repeats several times, report it as a bug. |
| **Caused by this PC** | Free disk space, a port used by another program, a cancelled administrator prompt, virtualization switched off, or a security program that blocks the update. | The message above names what to change. Fix it and try again. |
| **Not temporary: the file is not available at this address** | The server says the file does not exist (any more), for example because a link has changed. Waiting does not help. | Check for updates and report it under **Community & Feedback > Report a bug**. |
| **Not temporary: the installation on this PC is incomplete** | Something installed earlier is missing. | Use **Reinstall**, or **Uninstall Everything** and start again. |
| **Unclear cause** | The helper cannot tell. | Try once more after a few minutes. If it fails the same way again, it is probably a bug: please report it under **Community & Feedback > Report a bug** and add the lines from the activity log. |

The final error window uses a warning icon for causes outside the program or on your PC and an error icon for the cases that need a fix or a report.

### Common problems

| Problem | Solution |
|---|---|
| **"WSL could not be installed"** | Allow the administrator prompt. If it still fails, open an administrator PowerShell and run `wsl --install --no-distribution`, then restart your PC. |
| **Setup stops after a restart** | Double-click the file again. The one-time auto-resume normally continues automatically, but a manual restart works too. |
| **"Import failed"** | Make sure virtualization is enabled in your BIOS/UEFI and that WSL 2 is available. |
| **"Loop devices are not available"** | Run `wsl --update` in PowerShell and try again. |
| **The App store says "GitHub has a temporary problem" or "limiting this PC"** | GitHub itself is busy or allows only a few anonymous requests per hour. Nothing is wrong with your installation. Press **Reload** later; the list saved last time stays visible meanwhile. |
| **The Apps tab says "Flipper OS could not load the official catalogue"** | The emulated Flipper has no internet (Hardware tab > Wi-Fi / network) or Flipper Devices' server is busy. The community apps and everything installed still work; press reload later. |
| **Hardware tab: Speakers *silent*, Wi-Fi *none*, "The drivers for Wi-Fi and sound could not be prepared"** | Since 18.2 the ready-made drivers are downloaded by Windows; this message means that neither GitHub nor its mirror delivered drivers for the kernel of your Flipper OS image, and building them in the Linux environment failed too. The message names both reasons. | Check that GitHub opens in your browser, then *Stop All* and *Real Flipper OS* again. If the reason says there are no ready-made drivers for your kernel yet, please report it under **Community & Feedback > Report a bug** with a screenshot of the Hardware tab. |
| **The microphone does not switch on** | Allow the microphone for the Flipper window (Edge asks the first time; in a browser tab: lock icon in the address bar), close other programs that use it, and open the File Manager through the normal link (`http://127.0.0.1:8898`). The panel names the exact cause. |
| **Download fails** | The helper tries up to six times with growing pauses ("Trying again in ... seconds" in the activity log) and then explains the cause, see the table above. A server error such as 502 or 504 is temporary and not your PC; wait a few minutes and start the action again, everything already downloaded is kept. A "file not found" (404) is not temporary: report it. |
| **Blank preview page or server not responding** | Choose **[7] Show server log**, or try **[6] Reinstall**. |
| **The Flipper Zero window does not open** | The first start downloads Python and PySide6 (about 100 MB), so an internet connection is needed once. If a Windows prompt for the Visual C++ runtime appears, allow it. If the window still closes at once, look at `%LOCALAPPDATA%\FlipperOneDemo\zero-ui\data\crash.log`. In the meantime the simple display window is used. |
| **A `.fap` app shows "Outdated App"** | The app was built for an older (or newer) firmware than the emulated one. Click **Version...** in the launcher, choose the firmware version of your real Flipper Zero and start the emulator again. |
| **A file I uploaded is not visible on the emulated Flipper** | Leave and open the folder or app on the emulated Flipper again so that it reads the SD card anew. Uploading, renaming and deleting pause the emulator for a moment; wait until the progress is finished. |
| **Port 8899 is busy** | Close the program using port 8899. The preview needs this port. The real-OS and File Manager modes choose the next free ports automatically. |
| **The colorway does not change** | In the preview, reload the page with Ctrl+F5. For the real OS, stop it and start it again: the colorway is written into the image while the OS is stopped. |
| **"Check for updates" says GitHub did not answer properly** | GitHub itself is having a temporary problem (HTTP 502, 503 or 504). Nothing is wrong with your installation. Try again later. |
| **"Check for updates" says there is no update source / no release** | The button needs a published release with a `.exe` file on GitHub. A `.bat` cannot update itself; download the new version from the release page. |
| **The update cannot be installed** | Close other Flipper Emulator windows and try again. If the program folder is write-protected, download the new `.exe` from the release page instead. |
| **File Manager says it is not active** | This happens after updating from an older version in a session that was already running. Accept the offered restart, or stop and start the real OS again. Option 3 then opens normally. |
| **File Manager does not open** | Make sure the real OS is running or choose option 3, which starts it. Check `http://127.0.0.1:8898/api/status` in the browser. If the port is busy, the helper uses another port and prints the correct address. |
| **Upload fails or reports no space** | The Flipper OS image is full. Delete files you no longer need in the File Manager, or reinstall to get a fresh image. Your PC backup is kept. |
| **Files are missing after a reinstall** | Check `%LOCALAPPDATA%\FlipperOneDemoFiles`. The folder is restored automatically when the image gets the File Manager; if it is empty, the files were never exported (for example because the image was already removed manually). |
| **Real Flipper OS does not boot** | Wait up to 7 minutes. Check `%LOCALAPPDATA%\FlipperOneDemo\realos\serial.log` and `qemu.err.log`. The image is built for RK3576 hardware; emulation may not work on every PC. Try **[6] Reinstall**. |
| **An app does not appear in the real OS** | Wait a few minutes: software emulation is slow, and Doom in particular takes time to mount and start. Then try the app again from the Apps page or the in-OS App Manager. Apps that need a real GPU may not work. |
| **My installed app is not listed under Apps** | It must be a Flipper app bundle with `app.toml` at the squashfs root and built for ARM64. Stock desktop AppImages are ignored. Open **Apps** again to trigger a rescan. |
| **Install rejects my AppImage** | The shelf accepts only type-2 AppImages with an ARM64 ELF header. Rebuild the app for Flipper OS; an x86 build or a type-1 image cannot run in the emulator. |
| **Remove fails** | Close the app in the Flipper OS first, then choose **Remove** again. The installed bundle is locked while the app is running. |
| **An installed app does not start** | Not every app is compatible with the emulated UI stack. Check the app requirements and the Flipper OS log. Apps that need a real GPU may fail even though they are listed. |
| **No internet in the real OS** | Close and start the real OS again. On the first start, wait for the one-time network profile to finish (about 10 seconds) and keep the console window open. Inside the guest, `10.0.2.2` is the Windows host and `10.0.2.3` is DNS. If a reinstall also fails, include the last lines of `qemu.err.log` in an issue. |
| **Ping fails but websites load** | Windows may block QEMU's ICMP forwarding on some systems. TCP and DNS still work, so the guest has internet. Test with a browser or a normal download. |
| **QEMU download fails** | If a system QEMU is installed, it is used automatically. Otherwise check your connection and run `FlipperEmulator.exe qemu` to retry the portable download. |
| **No browser found** | Install Microsoft Edge or Google Chrome. The preview needs one of them for the hidden device renderer. |
| **Uninstall leaves files behind** | Close all browser windows and retry. If the private WSL distribution is busy, restart Windows and run uninstall again. |
| **Antivirus blocks a download** | The helper downloads large tools from official sources. Allow the files after checking them, then retry. |

If the problem persists, open an issue and include the output of **[7] Show server log**. For real-OS problems, also include the last lines of `serial.log` and `qemu.err.log`.

---

## Limitations

- The **Flipper Zero emulator** emulates the processor and basic peripherals only: no Sub-GHz, NFC, RFID, Bluetooth, infrared or USB. The qFlipper-style window shows the emulator, not a real Flipper Zero. The firmware version is chosen in the launcher, not updated from the window.
- The **FlipCTL preview** is a test/demo UI. There is no real hardware behind it; Wi-Fi, modem, battery and other hardware features are dummies.
- The **real Flipper OS** mode is experimental. It runs under QEMU software emulation, is slower than real hardware and cannot access your PC's hardware.
- The **File Manager** is only available while the real Flipper OS is running. It is not a general Windows file share or a live sync service.
- The **app shelf** installs only Flipper app bundles for ARM64 with an `app.toml`; it is not a general app store, does not download anything and does not verify that a bundle is safe.
- The real OS is built for a Rockchip RK3576 board. Some image versions may change the internal structure and require an update of this helper.
- The helper requires WSL 2 and virtualization. It is not available on systems where virtualization is disabled or unsupported.
- The real-OS image is writable. Changes persist locally until you reinstall. File Manager files are additionally mirrored to the PC, but installed app bundles are not.
- Internet access in the real OS is **outbound only** (QEMU user-mode NAT). The guest is not reachable from your local network.

---

## Security Note

The full security model, the list of all download checks and how to report a vulnerability privately are in [SECURITY.md](SECURITY.md). In short (13.8):

- **No signing yet:** the `.exe` is a small launcher that contains the complete helper (the same content as the `.bat`) and starts it; it is not code-signed, so Windows SmartScreen may warn about it. Compare the SHA-256 with the table of the version (or `SHA256SUMS.txt` in the build folder). The `.bat` file is plain text; it runs its embedded PowerShell part as a script block of itself (no `Invoke-Expression`) with `-ExecutionPolicy RemoteSigned` for that one process only.
- **Downloads come from official sources** (`dl-linux-images.flipp.dev`, `cloud-images.ubuntu.com`, `nodejs.org`, GitHub, `7-zip.org`, `qemu.weilnetz.de`, `python.org`, `pypi.org`, Microsoft) and are checked before use: Ubuntu, Node.js and Python against the checksum lists of their publishers, zstd, 7-Zip and the Qt for Python packages against fixed SHA-256 values, QEMU against its SHA-512 file (a missing checksum is now an error), Python and the Visual C++ runtime additionally against their Windows signatures, the Flipper Zero emulator source against a fixed Git commit, firmware against the published SHA-256. A file that fails is deleted and not used.
- **Local services:** the preview server, the real-OS port forwarding, the File Manager and the Flipper Zero emulator listen on **localhost only**. The File Manager and the preview refuse requests from other web sites (CSRF, DNS rebinding); the monitor of the Flipper Zero emulator answers only to the windows of Flipper Emulator. The File Manager service runs as the unprivileged guest user `user` and can only change things under `/home/user`.
- **Apps** run as code inside the emulated guest. The shelf verifies format and architecture, and store apps their checksum, but that is not a safety review. Only install apps you trust.
- **Update check:** contacts only `api.github.com` and downloads only release files of this repository. The file must match the SHA-256 that GitHub publishes, otherwise it is not installed. Nothing is checked or downloaded automatically.
- **Linux:** the administrator helper may only run its exact list of commands; optionally sudo asks for the password every time (`flipper-emulator --helper-mode password`). See [Linux](#linux).
- **Feedback:** the Community & Feedback button only opens a GitHub page in your browser. The program sends nothing itself.
- The helper does not collect telemetry or send data to a cloud service.

As with any program from the internet, **please read it before you run it**.

---

## Linux

Since version **13.0** Flipper Emulator also runs on Linux. The window, the pages, the buttons and every function are the same as on Windows: Flipper One (FlipCTL preview, real Flipper OS, File Manager, colorways), Flipper Zero emulator with the qFlipper-style window, Community & Feedback, Check for updates and Uninstall Everything.

### Install

**Easiest: the AppImage.**

1. Download the AppImage for your PC from the folder `Public Releases/FlipperEmulator 18.4`: `FlipperEmulator-18.4-x86_64.AppImage` for normal PCs and laptops, `FlipperEmulator-18.4-aarch64.AppImage` for ARM64 devices.
2. Make it executable (right-click > Properties > Permissions > *Allow executing*, or `chmod +x FlipperEmulator-18.4-*.AppImage`) and **double-click** it.
3. A **setup window** shows each step. It asks **once for your password** (sudo) to install the system packages the app needs (Mono, QEMU, zstd, bubblewrap, Python, ...) and a small administrator helper, then installs Flipper Emulator for your user and puts a **Flipper Emulator** icon on the desktop and in the application menu.
4. The app window opens. From now on, start it from the icon - one click, everything opens, exactly like on Windows. Double-clicking the AppImage again simply opens the installed app (or updates it if the AppImage is newer).

**Alternative: the installer script.** Download `FlipperEmulator 18.4.sh` and start it once:

```bash
cd ~/Downloads
bash "FlipperEmulator 18.4.sh"
```

It shows the same setup window (`--text` shows the setup in the terminal instead). Run the AppImage or the installer as your normal user, not as root and not with `sudo` in front.

### Supported systems

| | |
|---|---|
| **Distributions** | Debian, Ubuntu, Kali and other apt-based systems (main target); Arch (pacman), Fedora (dnf) and openSUSE (zypper) are supported on a best-effort basis. |
| **Architectures** | x86_64 and aarch64 (ARM64). |
| **Desktop** | Any X11 or Wayland desktop (the window uses XWayland on Wayland). |
| **Account** | A normal user account with sudo rights (the first user on Kali, Ubuntu and Debian has them). |
| **Disk space, RAM, internet** | Same as on Windows. |

### What is different on Linux (under the hood only)

| Windows | Linux |
|---|---|
| Program file `FlipperEmulator 18.4.exe` | `FlipperEmulator-18.4-x86_64.AppImage` / `-aarch64.AppImage` or `FlipperEmulator 18.4.sh` (installer) - the program itself is a Mono/.NET build of the same window code |
| `%LOCALAPPDATA%\FlipperOneDemo` | `~/.local/share/FlipperOneDemo` |
| PC file backup `%LOCALAPPDATA%\FlipperOneDemoFiles` | `~/.local/share/FlipperOneDemoFiles` |
| Private WSL environment "FlipperOne" | No WSL needed. The FlipCTL preview runs in a private **bubblewrap** sandbox (its own "root", its own processes, no access to your Wi-Fi, services, sound or devices). The Flipper Zero emulator (Renode) runs directly in `~/.local/share/FlipperOneDemo/flipper-zero-emulator`. |
| Portable QEMU | QEMU from the package sources of your distribution |
| Edge or Chrome as hidden device renderer | Chromium, Chrome or Edge (installed automatically on Debian/Kali/Arch if available) |
| One-time Windows prompt to enable WSL | One-time password prompt for the packages and the administrator helper |
| Start menu entries | Application menu entries (`~/.local/share/applications`) |
| Segoe UI font | Selawik (Microsoft's open-source font with the same metrics) |

**The administrator helper** (`/usr/local/lib/flipper-emulator/flipper-root`) is the only part that runs as root. Since 13.8 the sudo rule for your user (`/etc/sudoers.d/flipper-emulator-<user>`) allows only its exact commands and arguments, nothing else. By default they run without a password, so the app still opens with one click; if you prefer, `flipper-emulator --helper-mode password` makes sudo ask for your password every time (the app shows a password window), and `flipper-emulator --helper-mode quick` switches back. While the helper works with your image, the image belongs to root and no other program may have it open; afterwards you get it back unchanged. It can do exactly the things that need root inside WSL on Windows: open your own Flipper OS image (`~/.local/share/FlipperOneDemo/realos/flipper-os.img`) to copy the preview out of it or to add the network profile, the File Manager and the colorway, back up / restore your File Manager files, and install the needed packages. The image is mounted `nosuid,nodev` in a folder only root can enter, links inside the image that point out of it are refused, and everything read from or written to your folders is done with your own rights. If the helper is missing or outdated, the app asks for your password once in a small window. **Uninstall Everything** removes the helper and its sudo rule again; the system packages stay installed (like WSL stays on Windows).

**Updates:** *Check for updates* looks for a file named `FlipperEmulator*.sh` in the latest GitHub release. Attach the `.sh` file to a release (next to the `.exe`) so Linux users get the update in the app.

**Source:** the Linux build is generated from the Windows `.bat` (window code, scripts, pictures). Its own source code is included inside the `.sh` file (`source/linux-source.tar.gz` in the program folder `~/.local/share/flipper-emulator`).

---

## macOS

Since version **14.0** Flipper Emulator also runs on the Mac (experimental). The window, the pages, the buttons and every function are the same as on Windows and Linux: Flipper One (FlipCTL preview, real Flipper OS, File Manager, colorways), Flipper Zero emulator with the qFlipper-style window, Community & Feedback, Check for updates and Uninstall Everything.

> **Status:** experimental. The Mac version was built on Linux and has been installed and started successfully on a first real Mac by a community tester. If you try it, please report what happened under **Community & Feedback** - also when it works. The installer log is `/var/log/flipper-emulator-install.log`.

### Install

1. Download `FlipperEmulator-14.5.pkg` from the [Releases page](https://github.com/wasabicover258/Flipper-Emulator/releases) (or from `DevBuilds/FlipperEmulator 14.5`).
2. **Double-click** it. Because the installer is not signed with a paid Apple developer account, macOS first says that it cannot check the file. Click **Done** (not *Move to Trash*), open **System Settings > Privacy & Security**, scroll down to *"FlipperEmulator-14.5.pkg" was blocked* and click **Open Anyway**, then confirm with your password or Touch ID. You only do this once per download. (On macOS 14 Sonoma, right-click the file > **Open** works as well.)
3. The installer opens: **Continue**, **Install**, enter your Mac password. It downloads the runtime it needs (about 140 MB, every file checked with SHA-256), puts **Flipper Emulator** into *Applications* and an icon on your **desktop**, and opens the app.
4. On the first start the app sets up **Multipass** (free, by Canonical), the Mac counterpart of WSL: it downloads it (about 160 MB), checks it, and macOS asks **once for your password**.
5. Press **Start** like on Windows. The first start creates the private Linux environment (Ubuntu, about 600 MB) and downloads the Flipper parts. From then on everything starts from the desktop icon with one click.

### Requirements

| | |
|---|---|
| **macOS** | 14 Sonoma or newer (15 Sequoia, 26 Tahoe) |
| **Mac** | Apple silicon (M1 or newer) or Intel with virtualization |
| **RAM** | 8 GB or more recommended (the Linux environment gets 3-6 GB, depending on the Mac) |
| **Disk space** | about 15 GB free (the Linux environment grows as needed, up to 40 GB) |
| **Internet** | needed for the installation and the first start |

### What is different on the Mac (under the hood only)

| Windows | macOS |
|---|---|
| Program file `FlipperEmulator 14.5.exe` | Installer `FlipperEmulator-14.5.pkg`; the program is `/Applications/Flipper Emulator.app` (a Python/Qt port of the same window) |
| Private WSL environment "FlipperOne" | Private Ubuntu virtual machine **"flipperone"** in Multipass. The tested Linux version of Flipper Emulator runs inside it and does the work; the window on the Mac controls it over SSH (own key) and forwards the ports to `127.0.0.1` on the Mac, so the pages open in your browser exactly like on Windows. |
| `%LOCALAPPDATA%\FlipperOneDemo` | `~/Library/Application Support/FlipperOneDemo` |
| PC file backup `%LOCALAPPDATA%\FlipperOneDemoFiles` | Mac file backup `~/Library/Application Support/FlipperOneDemo/share/FlipperOneDemoFiles` (shared folder of the Linux environment) |
| Flipper Zero window (Python/Qt on Windows) | The same window runs natively on the Mac and reaches the emulated SD card through the Linux environment |
| One-time Windows prompt to enable WSL | One-time macOS password dialog to install Multipass |
| Start menu entries | Applications folder, Launchpad and the desktop icon |

**Updates:** *Check for updates* looks for a file named `FlipperEmulator*.pkg` in the latest GitHub release, checks its SHA-256 and opens the new installer. Attach the `.pkg` to a release (next to the `.exe` and the `.sh`) so Mac users get the update in the app.

**Uninstall:** **Uninstall Everything** removes the Linux environment, all data, the program and the desktop icon (macOS asks for your password to remove the program). Multipass stays installed, like WSL on Windows; to remove it too, run `sudo sh "/Library/Application Support/com.canonical.multipass/uninstall.sh"` in the Terminal.

**Why "Open Anyway"?** Apple only lets installers open without a warning if they are signed and notarized with a paid Apple Developer account. This community project does not have one. You can check the file yourself: `shasum -a 256 ~/Downloads/FlipperEmulator-14.5.pkg` must show the checksum from `SHA256SUMS.txt`. Everything the installer and the app download is pinned to an exact checksum, and Multipass is only installed if it carries Canonical's Apple signature (details in [SECURITY.md](SECURITY.md)).

**Source:** the Mac app (Python), the install script and the build tools are in `FlipperEmulator 14.5 macOS source.zip` next to the installer; the package itself is built on Linux without Mac tools.

---

## Version 18.4 (development build, colorways, test networks only on request)

- **Colorways:** the pictures of Snow, Desert, EVA-01 and Moss are another render than the stock picture of Flipper OS: the screen and the keys are in the same place, but the LEDs, the power meter and the sides are a few pixels elsewhere (the meter is bigger, the sides reach further out). 18.3 used the positions of the stock picture for all of them. 18.4 has the positions measured on the colorway pictures (all four are the same there) and picks them by itself from the picture that is shown; the unlit LEDs and meter bars have the colour of that picture. The cables plug into the sides of each picture.
- **Test Wi-Fi networks only on request:** the Flipper runs the real Flipper OS, and the only network it sees is now the real network of your PC (as since 16.0). The test networks of 18.3 (*Flipper Lab*, *Coffee Shop Free WiFi*, *HomeNet*) are simulated access points inside the emulator; they are now only there if you add them in the Hardware tab, where the three are offered as examples with one click. An 18.3 install that still has exactly the three of 18.3 loses them at the first start of 18.4 (own or changed networks stay).
- **Laptop on ETH1:** on the emulated Flipper, the DHCP server that NetworkManager starts for ETH1 can need half a minute before it answers the first time; 18.3 gave up after 20 seconds and used the fixed address 10.42.0.27. The laptop now keeps asking (as a real laptop does, and renews its lease), and the cable can be unplugged while it asks.
- **Apps: Update for older versions:** an app of the store that is installed in an older version (another version number in the file name, for example `YouTube-1.0-aarch64.AppImage` while the store has 1.1) shows **Update** instead of a second entry; the update installs the new version and removes the old one.
- **Save diagnostics** now also contains the laptop, the test networks and the log of the YouTube app.

**YouTube:** the video that did not play from the start page in your screenshot was played by YouTube 1.0, which has the old yt-dlp. With YouTube 1.1 the same video was tested in the running emulator: the first way (without JavaScript) is refused by YouTube with *"Sign in to confirm you're not a bot"* for this video (eight other YouTube clients without JavaScript were tried: refused too, or no playable format), the second way (QuickJS inside the app) plays it, after about 2 minutes of *"Asking YouTube another way"* on the emulated Flipper. Search results usually take the fast first way. Update YouTube in *Apps* (18.4 offers *Update*).

**Tested:** the positions on the stock and the EVA-01 picture (LEDs on and off, meter while charging, cables, ports) in Chromium against the simulator - Snow, Desert and Moss match EVA-01 to a quarter of a pixel; the choice of the picture; the networks (none at the start, examples, the 18.3 state is cleaned up, own networks stay) and the laptop (address in a few seconds, unplug while it asks, after a restart of the simulator) on the test system with the 2533 kernel; the DHCP problem and YouTube 1.1 in the running emulator on a Windows PC (DHCP answered once NetworkManager's server was up; video played the second way). The update detection of the Apps tab with the file names of the store. The Windows program (the `.exe` contains exactly the `.bat`, PowerShell without syntax errors), the Linux and the Mac build. **Not tested yet:** a complete start of 18.4 on Windows, *Update* in the Apps tab against the real store.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 18.4.exe` | `566D5B9B629EAE62B9C7DB511042BC5E83EC2A0B0862974698FC7BC3E5C28486` |
| `FlipperEmulator 18.4.bat` | `7D9FC020D7595DC0377EF5823B025812D587A8E87135BE9167F934DBCE1E5B8F` |
| `FlipperEmulator 18.4.sh` | `E519E8D42CDB1202DF6C13FBF0E3B86641DE2A5C3EB80A2E46A919018C74E3AB` |
| `FlipperEmulator-18.4-x86_64.AppImage` | `ECAA61A128E1B5B13AE5204E578BEB15F6D085A76020BAC971362222DFCD6947` |
| `FlipperEmulator-18.4-aarch64.AppImage` | `1D2B44309D0B7D8E2610FFF240CA34473BACDD99D3E8A55F0F9EA4CB35793814` |
| `FlipperEmulator-18.4.pkg` | `60EA8956D49A733EF698E38B0BD62979C36BC7D49A1F4C1C524CCC068BC095E4` |
| `FlipperEmulator 18.4 macOS source.zip` | `F60273531DB07941659629EFF187E371F0B2AACA5E5DB3F2BEE670EBE07FEA25` |

**18.4 is the current public release:** the files are in `Public Releases/FlipperEmulator 18.4` (and in `DevBuilds/FlipperEmulator 18.4`).

---

## Version 18.3 (development build, battery, cables and networks)

The Hardware tab is new, and the Flipper picture next to it shows what is plugged in. The idea of simulated cables and of the power meter comes from another community emulator ([VSHT3/flipper-one-emu](https://github.com/VSHT3/flipper-one-emu)) and from Flipper's documentation of the [power meter](https://docs.flipper.net/one/hardware/power-meter); everything here is written for this project, no code was copied.

- **Battery and charger in Flipper OS.** A small kernel module of the emulator (`flipper_emu.ko`, source in `tools/emulator-drivers/build.sh`, loads only in the emulator) gives Flipper OS the battery (`bq28z620-0`) and charger (`bq257xx-charger`) of the Flipper One, so the status bar shows a battery and the idle screen the power flow. The values come from a power model: 24 Wh pack, the use of Flipper OS, CPU, screen, Wi-Fi, cables and GPIO, charging up to 20 W that slows down above 80 %. **USB-C1:** nothing, USB charger 5 V (4.5 W, too little while the Flipper is busy), USB-PD charger (36 W), power bank (18 W), laptop (15 W) or a phone that the Flipper charges. **Time:** the level stays put, runs in real time, 10x or 60x faster. An empty battery turns the Flipper off, as on the device.
- **Power meter and LEDs on the Flipper picture** behave like the real ones: discharge bars (one per 2 W), the battery symbol (green, red when low, a lightning bolt while charging), the chevrons of the input power (more than 0, 7.5, 15 and 27 W) and the USB-C light. The network LEDs follow the same rules as flipctl: dark without a cable, breathing with a cable but no address, on with an address.
- **Cables:** ETH0 (the network of the PC; unplugging it takes the internet away like before), **ETH1 with a laptop** - a small Linux computer behind the Flipper's second port: Flipper OS shares its connection with it (NetworkManager *shared*), the laptop gets an address, and you can run commands on it from the Hardware tab (ping the Flipper, the internet, name lookup, route, or anything you type). Click a port on the Flipper picture for a menu.
- **Wi-Fi networks around the Flipper:** three test networks with different signal strength next to the network of the PC, editable (name, password, signal, 2.4 or 5 GHz, at most 4), each with internet through the PC, and a phone that rejoins every 40 seconds so a capture always has a WPA handshake. The kernel of Flipper OS has no virtual network cable (`veth`), which these networks and the laptop need; `veth.ko` now comes with the drivers (build 2533).
- **The simulated hardware is on at the first start,** like Wi-Fi and sound: the drivers come with the ready-made drivers (SHA-256 and kernel checked), the service is added to the image together with the Hardware tab helper, and it starts before flipctl so the battery is there when the screen appears. Without the drivers (for example an older Flipper OS build) everything else works and the tab says what is missing.
- **YouTube app 1.1:** videos stopped playing because YouTube changed its pages again ("Asking YouTube another way" for ever). The app now has a newer yt-dlp, tries a way with JavaScript (QuickJS inside the app) and, if nothing works, downloads the newest yt-dlp from GitHub by itself (checked with the SHA-256 of the release), keeps it and tries again. In *Apps*, remove YouTube and install it again (then it is 1.1).

**Tested:** the two new drivers in the original kernel of Flipper OS build 2533 (QEMU, same machine as the emulator): they load, Flipper OS sees battery and charger with the right values, wrong values are refused, unloading and loading again works, virtual cables work. The simulated hardware with the real setup script on a test system with the 2533 kernel: it is written into the image, starts at boot before flipctl, the three networks are on air with different signal, the Flipper joins *Flipper Lab*, gets an address and reaches the internet, the phone joins, the laptop on ETH1 gets an address from the Flipper and reaches the Flipper and the internet, also after a restart; battery model (charging, full, charger too weak, phone, empty battery). The Hardware tab and the Flipper picture (cables, LEDs, power meter, port menus, state when the simulation is not running) in Chromium against the running simulator. The Windows program (the `.exe` contains exactly the `.bat`, PowerShell without syntax errors), the Linux and the Mac build. The YouTube update path (download, checksum, fallback). **Not tested yet:** a complete start on Windows with 18.3, the battery in the real flipctl (the test system has no flipctl; the values follow flipctl's source), YouTube 1.1 against real YouTube (not reachable from my test system), the Linux and Mac versions in practice.

**Next:** more of the hardware of the Flipper One (5G modem, USB devices on USB-A, USB to a laptop, GPIO, memory cards, video output, snapshots).

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 18.3.exe` | `878F6AB2B69E300EE81372E2B94920D4F7FFF282AB6EFB9B13ED4A54AEBB5433` |
| `FlipperEmulator 18.3.bat` | `992CD521905B59009FF130C2BE9967F0419CB71BD4182C8D9DD390009E9C3353` |
| `FlipperEmulator 18.3.sh` | `467CE7A635BAC9DD2085FC43CB4097D31AF701B8D68BF45FB65CE637D1B39C23` |
| `FlipperEmulator-18.3-x86_64.AppImage` | `DCEDC52CA7BEFAA6844D5A03ABC2B0A03B2F9E3D1C8C4AF18DB3C24D31EC992E` |
| `FlipperEmulator-18.3-aarch64.AppImage` | `2202F9CB915AED251098A0F8236AE5E5F7A5B35D164209DA2FD24EA4B276F29B` |
| `FlipperEmulator-18.3.pkg` | `1B36840A03AE8E88D39CE841A40BFB85852F1EA1299E034B8049B847EF46B1B3` |
| `FlipperEmulator 18.3 macOS source.zip` | `C22849B6FEEE6D0CFDF95F1A661B04C3BCE119A9C00D71837AD74D89FB8FB109` |

The files are in `DevBuilds/FlipperEmulator 18.3`. The app is in `AppCatalogue`: `YouTube-1.1-aarch64.AppImage` `E218583AE2BF321066C62E1C308745A8CEE758F4A3F59F3563EC302F3284402A` (replaces YouTube 1.0). Drivers: `drivers/7.4.0-gd88effda3bf8/` now also has `flipper_emu.ko` and `veth.ko`.

---

## Version 18.2 (development build, Wi-Fi and sound at the first start)

With 18.1 a fresh install could end with *Speakers: silent* and *Wi-Fi: none* in the Hardware tab ("The build tools could not be installed"): Flipper Devices had published a new Flipper OS build (2533, new kernel) for which the project had no ready-made drivers yet, and building them inside the Linux environment failed because the build tools could not be installed there (18.1 did not say why). 18.2 removes both causes:

- **Drivers for Flipper OS build 2533** (kernel `7.4.0-gd88effda3bf8`) are in `drivers/`, built from Flipper Devices' kernel source at the image's commit with the image's own configuration.
- **Windows downloads the ready-made drivers itself.** The Linux environment is only asked which kernel the image has (a few seconds, no network); the download and the checks (SHA-256 from `SHA256SUMS`, exact kernel version) are done by Windows, from GitHub or its mirror jsDelivr. A VPN, firewall or broken name resolution inside the Linux environment no longer matters. Building in the Linux environment is only the last resort.
- **A new install picks a Flipper OS build with ready-made drivers:** `drivers/index.json` lists which builds have them; the newest of these is downloaded first (the window log says so if a newer build without drivers exists). So Wi-Fi and the speakers can be switched on and off with one click right at the first start.
- **Clear reason if it still fails:** the Hardware tab now shows the real cause (for example *Temporary failure resolving 'archive.ubuntu.com'*) and what went wrong with the ready-made drivers, and how to try again (*Stop All*, then *Real Flipper OS*).
- The driver build finds the kernel commit without the GitHub API too (`git ls-remote`), because the API answers only 60 requests an hour per address.

**If 18.1 already showed the error:** start 18.2 (or press *Stop All* and then *Real Flipper OS* again). The drivers are downloaded at that start; nothing has to be reinstalled.

Tested: the new drivers in the original kernel of build 2533 (QEMU, the same machine type and sound card as the emulator): both load without errors, two Wi-Fi radios (`wlan0`, `wlan1`) and the sound card *VirtIO SoundCard* with playback and capture appear. The Windows download against the real GitHub files and against broken ones (wrong checksum, wrong kernel, server not reachable, no drivers for a kernel): nothing is kept unless both checks pass. The whole driver step with the real setup script on a test image (kernel found, ready-made drivers used; and the failure path with the package server not reachable, which now shows the reason). The choice of the Flipper OS build (newest with drivers first, and the normal order when the list cannot be read) in the Windows and the Linux version. **Not tested yet:** a complete first start on Windows with 18.2 (please send a screenshot of the Hardware tab).

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 18.2.exe` | `C711A8ED867E9213E35253C8315512BC0082D090E8E21FA9E96FD440ACB91190` |
| `FlipperEmulator 18.2.bat` | `C4B6CD95A89109BCB7566EDB7424BDFD068B75876D49FB50B37488A5E4B0E554` |
| `FlipperEmulator 18.2.sh` | `DAF08FF7BB3C44C05A35EDDC79D8D178E342B5DDC7325DC495AB945950AEF0F4` |
| `FlipperEmulator-18.2-x86_64.AppImage` | `BFCC4516885BA24D1389B1C4A571933178F78248192D46F975AF4E81D46E2C28` |
| `FlipperEmulator-18.2-aarch64.AppImage` | `04E41307A5459F1A700E09ECCE9D0E89A7324C2FDCA98055EAFDBB270DF8F1C8` |
| `FlipperEmulator-18.2.pkg` | `264C8263D6C132D6A1BD1BD8E3AA8DD9E463AAE4E7853ECC0F3360B0E128AF2E` |
| `FlipperEmulator 18.2 macOS source.zip` | `B68222B02FEDFF7C2194EED87FE264B0E6A1E441AEE3E777CE621DDCE045C832` |

The files are in `DevBuilds/FlipperEmulator 18.2`.

---

## Version 18.1 (development build, official app catalogue, qFlipper look)

- **Apps on one page:** no more boxes with their own scroll bars. One list, one scroll bar: search, the filters **All**, **Official**, **Community** and **Installed** (with counts), and below them all apps grouped by source and category (*Official · Games*, *Official · Media*, ..., *Community · Apps*, *Community · OSINT*, *On this Flipper*). **Import** sits next to the search field (or drop an AppImage onto the list or onto the Flipper).
- **The official app catalogue of Flipper OS is in the emulator:** the same catalogue the Flipper One uses (published by Flipper Devices in `flipperdevices/flipctl-apps`): Doom, Browser, Internet radio, Screen Recorder, Video Player, Voice recorder, FPV Receiver, Radio Detector, USB tools, test tools, the Python and JavaScript runtimes and more, each with its own pixel icon. Install is done by Flipper OS itself through flipctl's app manager: it downloads, checks the SHA-256, installs a script app's runtime first and puts the app into `~/Apps`, where it also shows up on the Flipper. The row shows the download progress (*First the Python Runtime: 12 MB of 30 MB*).
- **Open and Remove:** every installed app (official, community or your own) has **Open**, which starts it on the Flipper right away, and **Remove**. *Installed* also lists the apps you copied there yourself and the apps built into Flipper OS.
- **Looks like qFlipper:** the whole window uses qFlipper's design: black window with a dark orange frame, the orange-framed panels with the faint grid and the slow scan line, qFlipper's colours and its pixel type, orange outlined buttons that fill when pressed, the same tabs, switches, progress bars, menus and dialogs.
- Fixed: buttons that should be hidden (for example in dialogs) could show in 18.0.

How it works: the File Manager service passes the app manager of flipctl inside Flipper OS through (`/api/flip/apps.json`, `/api/flip/apps/install`, `/remove`, `/run`, icons, and the size of the file being downloaded for the progress bar). Nothing is downloaded by the page for official apps, and only the app's catalogue path or key is passed on, with the page's secret.

Tested: against a real flipctl built from its source (with app bundles, headless, the same app manager): the official list (29 apps from the live catalogue), install of a small and a large app, install of a Python script app together with the Python runtime (progress shown), **Open** (flipctl answers "starting"), **Remove**, a community app (YouTube) from GitHub with **Open**, the filters, the Files and Hardware tabs and a narrow window in the new look. **Not tested yet:** inside the real Flipper OS in QEMU on Windows (the flipctl there is the one of the image; its app manager exists since September 2026, so build 2529 has it), whether the apps actually start in the emulator, macOS.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 18.1.exe` | `59D607C6FCFBA8EC36EA843EFB4B2A8C4F7822022CB03CAEDC8841E27C788AA8` |
| `FlipperEmulator 18.1.bat` | `24CEE6C02A5C75FBE0AE4DF878AA27D47EDFE67972E8CC7FAE468D50E6E88C6C` |
| `FlipperEmulator 18.1.sh` | `E028B802D9FF1C01433B3542BA061F5BC3E49F6C3929452448CC85B0FAB345AE` |
| `FlipperEmulator-18.1-x86_64.AppImage` | `683A09B286F94BD0909B684A2C66DAB4DB4535EA1CBD546F16186BE1EE951C44` |
| `FlipperEmulator-18.1-aarch64.AppImage` | `B926730A329F99E9E24061186C4793B8D5AAB81D8BD962D05CA8072182C68670` |
| `FlipperEmulator-18.1.pkg` | `A32896FDB0CA79F897318195801EA4A273A4019FDC314892AC9106BC847DC89A` |
| `FlipperEmulator 18.1 macOS source.zip` | `3A0384ED84419D00709D41804B995D57782C601E88A87EE5087D9278E4691D86` |

The files are in `DevBuilds/FlipperEmulator 18.1`.

---

## Version 18.0 (development build, one window, working touchpad)

Until 17.2 the real Flipper OS opened as two browser tabs: flipctl's remote page with the device, and the File Manager. 18.0 turns this into one program window and makes the touchpad of the Flipper One work:

- **One window instead of two tabs:** *Real Flipper OS* opens the **Flipper window**: an app window of Edge on Windows (own taskbar button, no tabs or address bar, own profile), Chromium/Chrome/Edge/Brave on Linux and macOS. The Flipper One with its live screen is on the left, **Files**, **Apps** and **Hardware** on the right. The panel can be resized by dragging its edge or hidden with **Panel**. The checkbox *Open File Manager too* is gone: it is always one window. If the window is already open, it is brought to the front instead of opening a second one.
- **Every control of the Flipper:** the 13 keys are click areas on the picture (D-pad, OK, Back, App switcher, Esc/View/Power/Edit/Run under the screen, PTT). Hovering shows the name and the keyboard key, **Controls** shows all of them. Keys stay pressed while the mouse button is held, so long presses work (Power 1 s).
- **The touchpad works.** *Navigate* (default): swipe = D-pad, tap = OK, mouse wheel = scroll, on every screen of Flipper OS - the way the Flipper One documentation describes the touchpad (it duplicates the D-pad). *Native*: the emulated Flipper OS gets a real touchpad input device: a small service creates `Flipper One Touchpad` with the same ranges as the Flipper One's kernel driver (X 0-1024, Y 0-800, pressure, touch), before flipctl starts. flipctl's on-screen keyboard and apps that read the touchpad then get real touchpad strokes, as on the device.
- **Keyboard:** arrows, Enter = OK, Esc/Backspace = Back, Tab = App switcher, Z X C V B = the keys under the screen, A = push to talk (the same keys as flipctl's own page), F9 = screenshot. While the Flipper has the focus the keyboard belongs to it; search boxes, renaming and the file list in the side panel keep their keys.
- **Feels like one program:** status in the top bar (running, starting, not running), the window reconnects by itself and reloads itself when Flipper OS was started again, **Screenshot** saves the screen as a PNG (1024×576), an AppImage dropped onto the Flipper is installed, new cleaner look (dark with orange) for the whole window including Files, Apps and Hardware.
- flipctl's own page and its App Manager are still available (links at the bottom of the side panel).

How it works: the page comes from the File Manager service inside Flipper OS, which now also passes flipctl's screen stream and key input through (`/api/flip/stream`, `/api/flip/input`), so the whole window is one page from one address. Only the 13 keys of the Flipper and touchpad positions are accepted, and only with the secret of the page (like every change in the File Manager since 13.8). The touchpad service (`flipper-demo-touchpad.service`) runs as root inside the emulated Flipper OS, uses only the Python standard library and `/dev/uinput`, and accepts nothing but touchpad positions from a socket that only the File Manager's user can use. It is added to the image at the first start of 18.0 together with the Hardware helper. The Linux administrator helper is version 13 for this, so Linux asks for the password once after the update.

Tested: the new window against a real flipctl (built from the flipctl source, headless, same remote protocol) through the new File Manager service, in Chrome: live screen, clicks on the keys, keyboard, swipes, tap and mouse wheel moving the selection in flipctl's menu, Controls, Keys, Screenshot, hiding and resizing the panel, a narrow window, *not running* and the automatic reload after a restart of the service. The native touchpad from the page through the service into the touchpad service, with a stand-in for `/dev/uinput` (the device setup and the event sequence were checked against the kernel headers). The changes to the image in a stand-in root (add and remove), the PowerShell part for syntax and the window opening with a stand-in browser, the Linux build. **Not tested yet:** the real Flipper OS in QEMU with 18.0 (the touchpad device inside the real image, flipctl's on-screen keyboard with it), the Edge app window on Windows, macOS.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 18.0.exe` | `63071127A0E30C2541AB6242507632411222CC76B269C3C5C95043EDF2E568F5` |
| `FlipperEmulator 18.0.bat` | `A2619E2BD73AEEAA712D417DB9439219FF766FF4282D13CD06C2054DB3B9B9D2` |
| `FlipperEmulator 18.0.sh` | `0DD4E9D40B402D99AFBB0CD2CE6C53AF974E0E67AA6B514C8F85F5D4CCBF75F0` |
| `FlipperEmulator-18.0-x86_64.AppImage` | `3A8E6E0331491612D596BD0546ED8765880AE8AA36E922D5DD1A35D7625360F9` |
| `FlipperEmulator-18.0-aarch64.AppImage` | `2F378DBAA6E38018C465CA75712B0E1CA2F23F56366F07FD54B3E9D7667382EF` |
| `FlipperEmulator-18.0.pkg` | `B51C54A0FDE7014F26176D5EC531B90F0D6895057038D9A404374D871107878B` |
| `FlipperEmulator 18.0 macOS source.zip` | `C937DBEBD0A5D164165A3AE19577DE425BB4E49DBBB3288248489C14F9C0691F` |

The files are in `DevBuilds/FlipperEmulator 18.0`.

---

## Version 17.2 (current release, Bluetooth handed back cleanly)

17.1 stopped handing over the PC's own Bluetooth. That was the wrong fix: the hand-over itself works, the problem was *how* the adapter came back. It went wrong when **Give back to Windows** was clicked without **Turn off** first, and the same could happen at **Stop All**, which ended the emulator while Flipper OS was still using the adapter. In both cases Windows got the adapter back while Linux had not let go of it, and Windows could not start it again (device manager *Error*, `CM_PROB_DEVICE_RESET`) until the PC had been without power. 17.2:

- **The PC's own Bluetooth can be handed over again** (a USB stick is preferred if one is plugged in).
- **Every way back first lets the Flipper release the adapter:** Give back to Windows, Stop All, the Start menu entry, uninstall and every stop of the real Flipper OS ask the Flipper to switch Bluetooth off (BlueZ off, then the USB/IP detach - what *Turn off* does) and wait until usbipd shows the adapter is free. Only then does Windows get it back. If the Flipper does not let go within 30 seconds, Give back to Windows stops and says what to do instead of risking it.
- **Windows is checked afterwards:** after giving back, the device manager must show the adapter as working; if not, it is restarted once; if that does not help either, a window explains the power-off.
- **Leftovers are cleaned up:** if the adapter is still handed over while no Flipper OS runs (PC switched off without Stop All, a crash), the app window gives it back when it opens.
- The Bluetooth state is read from usbipd and the device manager every time (from 17.1).

Tested: with PowerShell 7 against stand-ins for usbipd and the device manager built from the real output on the developer's PC (Intel 8087:0033): set up, give back while the Flipper still uses the adapter (it lets go / it does not), give back after Turn off, Windows cannot start the adapter afterwards, Stop All and the next start, the window opening with a leftover, a USB stick being preferred; the administrator step with a stand-in usbipd; the scripts inside Flipper OS for syntax. **Not tested on Windows itself yet** - the important test: Set up, then directly **Give back to Windows** without Turn off, and see that Windows' Bluetooth works.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 17.2.exe` | `EFC022FD426AAE6780D6F6645CAD11FF4101620877EC2204D3A707133FA80017` |
| `FlipperEmulator 17.2.bat` | `87470D59B381363E612321060637A00DD08DB54D71E48D2B741AC084FD08746B` |
| `FlipperEmulator 17.2.sh` | `D449CAAC8CE98554A6E2FD645CCE702CC0F1D1FE692BE7B7320D7F40DCFF93D4` |
| `FlipperEmulator-17.2-x86_64.AppImage` | `D7FC47EAE1E14B7E0937F5D666D5A49895C79DF3B6C0A304E9B2059CCF88BFC3` |
| `FlipperEmulator-17.2-aarch64.AppImage` | `169B608DF6503131621FAECC93304AFA1B61A4887AA8FFDBAF60C6FE261157D1` |
| `FlipperEmulator-17.2.pkg` | `8B5D8FF3F2CA195048FF5C99C8B3BC4EF7F82931B3DD1A63D0040A08ECDD65C5` |
| `FlipperEmulator 17.2 macOS source.zip` | `13E3B61568B086AF0F1ECF66DDB24F49D125589B741DB1A5769FD694922DE8CA` |

17.2 was the public release before 18.4: its files stay in `Public Releases/FlipperEmulator 17.2` (and in `DevBuilds/FlipperEmulator 17.2`).

---

## Version 17.1 (development build, Windows keeps its own Bluetooth)

What happened with 17.0 and earlier: after the Bluetooth built into the PC had been with the Flipper, Windows had no Bluetooth any more - also after giving it back and after a normal restart (device manager: *Intel(R) Wireless Bluetooth(R)*, *Error*, `CM_PROB_DEVICE_RESET`). The reason is the chip: it keeps the firmware Flipper OS (Linux) loaded into it until the PC has been completely without power, and the Windows driver cannot start it with that firmware. Only shutting down and unplugging the PC for 30 seconds brought it back. This cannot be fixed reliably in software, so 17.1 stops doing it:

- **The Bluetooth built into the PC is never handed to the Flipper.** Only a USB Bluetooth stick is (it is reset completely by unplugging it). Built in or plugged in comes from Windows itself; if Windows cannot tell, the device counts as built in, and Intel's USB Bluetooth always does. The check runs twice: before Windows asks and again inside the administrator step, which refuses anything built in.
- **Windows itself is the record:** whether something is handed over is read from usbipd and the device manager every time, not from a file of the app (17.0 lost its note on a reinstall and showed *Set up* while the adapter was gone).
- **Repair of older versions:** when the app window opens, before the real Flipper OS starts, at Stop All and at Uninstall, an adapter built into the PC that is still with the Flipper is given back right away (Windows asks once). Afterwards the app checks that Windows can start it, restarts it once if not, and if that does not help either, explains the power-off in a window.
- **Give back to Windows** (stick) also checks the result and says *unplug the stick and plug it in again* if Windows cannot start it.
- **No more hand-over at every Stop All / start** (16.9): the stick stays with the Flipper until *Give back to Windows*, so there are no prompts at every start any more.

Tested: the new Bluetooth logic was run with PowerShell 7 against stand-ins for Windows built from the real output of `usbipd list` and the device manager on the developer's PC (Intel 8087:0033 built in), in all states: free, still shared by an older version, in *Error* after giving back; plus a simulated USB stick (also a composite stick and a Realtek chip shown under usbipd's driver name), and the administrator step with a stand-in usbipd. Every case only hands over the stick, gives back what is built in and shows the right message. **Not tested:** on Windows itself with a real USB Bluetooth stick (none at hand) - please report how it goes.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 17.1.exe` | `42CC421BA901D305F782620BCD4D0C92988CEF649A7F874A8ED34067653CCAA6` |
| `FlipperEmulator 17.1.bat` | `6F331A04F63DE88F4C8C0FBD3678689D0CD9D43D1E8C942DB94287294286A660` |
| `FlipperEmulator 17.1.sh` | `B7F3BF98FAC4227DCA5AF7A94B675C83C229BF4BE98847DE7F7CFB2FF78F0399` |
| `FlipperEmulator-17.1-x86_64.AppImage` | `D259106B57DCE01FFEC4C883592BEE27A6B225ACD8B2FA1B1062A45DD11C9EB8` |
| `FlipperEmulator-17.1-aarch64.AppImage` | `A45787F331F8E9435B9F32A7B8F8964C92269EB11BC714D3DA65BAC8B64EAC4E` |
| `FlipperEmulator-17.1.pkg` | `2AABEA0870DFD3EA6A1E1F500B2C92B77968C5A568592044272805FF1846DEFD` |
| `FlipperEmulator 17.1 macOS source.zip` | `76A9B93A15AF456E7588408A93AC1B731364CFE5D1B8202B297D1FD0CF829CCE` |

The files are in `DevBuilds/FlipperEmulator 17.1`. Only the Windows app changed; the Linux and Mac files only carry the new version number.

---

## Version 17.0 (development build, YouTube app, new Bluetooth app, no empty window)

- **No more empty *powershell* window:** on Windows 11, where Windows Terminal is the default console, the hidden start of the app window still opened an empty *powershell* tab next to the app. The app now starts its window without any console (`CreateNoWindow`), and the same for all helper programs it starts in the background (ssh-keygen, netsh, wsl, the Flipper Zero viewer and the jobs of the buttons). Only the **Terminal** button and the console menu open a console, because you want to see those.
- **Smooth first switch to Flipper Zero:** the first time the slider top left went from Flipper One to Flipper Zero, the content changed but the colours only jumped from dark to light a few seconds later. The app asked WSL there and then (synchronously) whether the Flipper Zero emulator is installed, and the window froze during the fade. The question now runs in the background while the window is opening; the switch shows *checking* for a moment if the answer is not there yet, and the fade runs smoothly every time.
- **New app: YouTube** (Apps tab > store): rows of videos with pictures like on a smart TV, a search with an on-screen keyboard (or the PC keyboard), playback with sound. See [What is this?](#what-is-this). How it works: yt-dlp (inside the app, run by the Python 3 of Flipper OS) finds the videos; YouTube gives picture (144p H.264) and sound (AAC) as two files, which are loaded side by side and played while they load by the MP4 Player code built into the app. If YouTube does not offer them for a video, the app solves YouTube's JavaScript with QuickJS (also inside the app) and plays the combined 360p file - that takes up to a minute in the emulator, and the app says so.
- **Bluetooth app 1.1:** devices are tiles with a drawn picture of what they are (keyboard, mouse, headphones, speaker, TV, phone, computer, game controller, watch, printer, camera) instead of a list of addresses; a device page with a big picture and the actions.
- **MP4 Player 1.2:** can play picture and sound from two files (for the YouTube app); nothing changes for your own videos.

Tested: the YouTube search, the pictures and the loading of picture and sound were tried on the developer's Windows PC in WSL (Ubuntu 24.04, the same network path the emulator uses): search 2-3 s, a video ready to play in about 2 s; the QuickJS way took 7 s there and about 60 s in an emulated ARM64 CPU. The app itself (screens, search, playback of a real YouTube video while it loads, jumping) was tested as an ARM64 program with the real SDL2 and with the x86 build. **Not tested:** the app inside the running real Flipper OS (the image cannot be downloaded in this build environment), and the two Windows fixes (no console, first switch) on Windows itself - they were only checked for PowerShell syntax errors.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 17.0.exe` | `087791EACA831012DF3EBFDD87B4A3DC658FB2FEB702A8E56D8A567F7170126C` |
| `FlipperEmulator 17.0.bat` | `F571758B237E6B8F7BAB4A48677AD0E1506EBBD12EDE45FF7FB3C1C5CF2BED8E` |
| `FlipperEmulator 17.0.sh` | `ABB318B4BEBDFC9AE319F41BF16A8BD33DE6B6E3F8BC1F5E0FFA9AEC0D860005` |
| `FlipperEmulator-17.0-x86_64.AppImage` | `316BFF35685E182D118DB93A294080B12BECD23CAF55AF628FCE6DBADE3A78FD` |
| `FlipperEmulator-17.0-aarch64.AppImage` | `33D64B09B24AB4330DFE54938431321C6CCF7F3A1532B5581AA2604925007EA6` |
| `FlipperEmulator-17.0.pkg` | `55C478E5C001B5950FCE189ACD8FE96CDE3B932242ABDC0014CCBF6D1A3D8C30` |
| `FlipperEmulator 17.0 macOS source.zip` | `0FBCAEACABED18ED3D01DF833AA76B7CFB99B6190A938691CDF50F5DA93CFF90` |

The files are in `DevBuilds/FlipperEmulator 17.0`. The apps are in `AppCatalogue`: `YouTube-1.0-aarch64.AppImage` `9E949AF921637CC4B5D81D3FA88B8CDAB10A3BE7EDA57E5A1AED4A540B1C25AE`, `Bluetooth-1.1-aarch64.AppImage` `28050216C233EA3620FA3E8F312FA11609D914B75617F122CB6FB1EE41B2E669`, `MP4-Player-1.2-aarch64.AppImage` `0429EDA00BB60C11FF45DCA5B478A613CB5B4886E86CD511A71BDE38B65B2115` (they replace Bluetooth 1.0 and MP4 Player 1.1).

---

## Version 16.9 (development build, first start fixed, Stop All gives Bluetooth back)

- **First start fixed:** even with the ready-made drivers of 16.8, the first start showed *"The sound driver / The Wi-Fi is not in this Flipper OS"* and the second start worked. The cause was in the Windows app itself: in PowerShell everything a function prints is part of its result. The function that prepares the drivers let the messages of the Linux step through, so whenever the drivers had just been made (= the first start) it returned those messages together with the kernel name, and the Wi-Fi and sound setup could not find the drivers. From the second start on the drivers were already there, nothing was printed, and it worked. The messages now go only to the window, here and in four other places of the same kind, and the kernel name is checked on its own. (This was also behind *"not in this Flipper OS"* on first starts of earlier versions.)
- **Stop All gives Bluetooth back:** if the Flipper has the PC's Bluetooth adapter, **Stop All** (and *Stop Flipper One* in the Start menu) gives it back to Windows - Windows asks once - and remembers it; the next start of the real Flipper OS asks once to hand it over again (No = Windows keeps it). **Give back to Windows** in the Hardware tab ends it for good. If the app is not stopped with Stop All (for example the PC is shut down), the adapter stays with the Flipper until the next Stop All or Give back to Windows.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.9.exe` | `3A89306EE3174602FC0F0F06BFB998E4A77D18845774B3DA17350A2CD3F13AE8` |
| `FlipperEmulator 16.9.bat` | `CDA71D5729419304DA25F8FBDA911F56A38607132FD9CC845E09F4D29A1194F7` |
| `FlipperEmulator 16.9.sh` | `2135EC6D39F0266DBDFFADEA98F32EF2EA7ABEE1F2206BD522A32C6DCF5C0597` |
| `FlipperEmulator-16.9-x86_64.AppImage` | `5601D4A4B26F8D66C50676FFAFE5FA7708AE62B16A1C9FBD2D87A497D50AEB22` |
| `FlipperEmulator-16.9-aarch64.AppImage` | `33EBE632FC261C2A09B7CC00F5E0A4E83301F9D654DF6BAD029F7C29F9989999` |
| `FlipperEmulator-16.9.pkg` | `533AB7AB99FD0D4C917A77AA29CDD5106FDA740805EFA9E3925ACA115B824099` |
| `FlipperEmulator 16.9 macOS source.zip` | `441E180B5B728E5E97D940937C5EB88ADDBE234FD3B4D833E79F8BD2B5C0C2E7` |

The files are in `DevBuilds/FlipperEmulator 16.9`.

---

## Version 16.8 (development build, ready-made drivers, no more hanging first start)

Found on the developer's PC (fresh install of 16.7): the first and the second start behaved differently because the emulator drivers (Wi-Fi, sound) are made on the PC the first time - in the Linux environment, from Flipper Devices' kernel source on GitHub. On this PC some connections to github.com simply hang (no answer, no error), so the first start ended without drivers (no sound, no PC Wi-Fi) and the next start hung at *"Preparing the drivers ..."*.

- **Ready-made drivers:** the drivers for the current Flipper OS build (2529, kernel `7.4.0-rc6-g008639948085`) are in [`drivers/`](drivers/) with SHA-256 sums, built with the same script and the image's own configuration (`tools/emulator-drivers/`). The emulator downloads them first, checks every file against its sum and against the kernel of the image, and then needs no build tools and no compiling. For a Flipper OS build without ready-made drivers they are built on the PC as before.
- **Nothing hangs any more:** every download (drivers, kernel source, build tools) gives up a stalled connection after 30 seconds and tries again (up to 4 times); the whole driver step has an upper time limit, after which the Flipper OS starts without the drivers and the Hardware tab says why.
- **No alarming red text:** the harmless message *"You cannot call a method on a null-valued expression"* (shown when a file did not exist yet) is gone.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.8.exe` | `C562C991E4B1A5A97CBD0C072F8900B2DC86F70E7EF877E74D540D3EA445BDAE` |
| `FlipperEmulator 16.8.bat` | `61C98FD7584ADFA72F389BBB359EFFCC8B708BA36EF6B5135B6474938FE5D887` |
| `FlipperEmulator 16.8.sh` | `4ED2E94247FF05DAC74405B21C66CDC4F79417E25313060A8831A8D52881C6D9` |
| `FlipperEmulator-16.8-x86_64.AppImage` | `E95D935CAE3862304C2D187F85A0D036BC355BE69EE334C380FEC110F225C25A` |
| `FlipperEmulator-16.8-aarch64.AppImage` | `50B52B96405857F3313457A9A1EBE8C60B60C191FD6DABE6122AA670D8C19BEF` |
| `FlipperEmulator-16.8.pkg` | `BA90FBA768AE66760EE1AFBAB73E667D58F0AE5883DAF94938DAF17B64E8C6CA` |
| `FlipperEmulator 16.8 macOS source.zip` | `D9A636F2025A93DAA4EC98959E4AA80813C4BE8F11DC6E36DB5EBA438EDD3FA5` |

The files are in `DevBuilds/FlipperEmulator 16.8`.

---

## Version 16.7 (development build, Bluetooth with one click and back)

Tested together on the developer's PC (usbipd-win 5.3, Intel Bluetooth): the Flipper could not attach the adapter (*"Device busy"*) because **Windows refused to let go of it** while one of its own Bluetooth devices (here: headphones) was connected - usbipd's event log showed *CR_REMOVE_VETOED: PNP_VetoOutstandingOpen*. A normal usbipd share only works when nothing is connected to Windows over Bluetooth, which is why it sometimes worked and sometimes not.

- **Set up = one Windows prompt.** The Hardware tab's **Set up** (or **Hand over**, when Windows still holds the adapter) asks Windows once for administrator rights (Yes/No). With Yes, Flipper Emulator installs usbipd-win if needed and hands the adapter over completely (`usbipd bind --force`: usbipd's own driver takes the adapter, so Windows cannot hold on to it). No changes nothing. Both steps run in one elevated PowerShell whose fixed script is passed inline, never from a file.
- **Give back to Windows = one click.** In the Hardware tab (and in the Start menu, and automatically when uninstalling): one Windows prompt, then `usbipd unbind` gives the adapter back to Windows' own driver - exactly as before. Without the emulator running, the Start menu entry *Flipper Bluetooth - give back to Windows* does the same. As a last resort, `usbipd unbind --all` in an administrator PowerShell undoes every usbipd change.
- **No more prompts at start.** Earlier versions could ask for administrator rights while starting; now only your own click does.
- **Sound at 100 %:** the audio server of Flipper OS starts a new speaker at 40 %, which was very quiet. 16.7 starts it at 100 % (a volume you chose yourself is kept).

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.7.exe` | `70F40BDF9E9F6E8594CC11FA594F572F4F8000A9E5FF8183CDBE7732752E50C0` |
| `FlipperEmulator 16.7.bat` | `F890C69107001D11FB9BDECB1CAEA910673242926F00B4C75F2820EB0374B2D8` |
| `FlipperEmulator 16.7.sh` | `4B75E28A0319DDD97421431A7FE0CF67A072AF9BD51960AC6924BE33B5C98795` |
| `FlipperEmulator-16.7-x86_64.AppImage` | `EF024B1E5EC4A7FFF2508ADAC6602E6E9A58A098B612A7BEB1E9906C1645A975` |
| `FlipperEmulator-16.7-aarch64.AppImage` | `FAB60362F6B71248F2F1404BAF5E4FE6E54B5466FA436A6BBF125D7FCE14E581` |
| `FlipperEmulator-16.7.pkg` | `F8F764FF734DF305E8BDBF990620BD002EE1089A4D5CAA6C3B46E3DFFA91C057` |
| `FlipperEmulator 16.7 macOS source.zip` | `950C3D7B8F89842C603744859B2E0C2B41DB1E4D8DE9C8AFC38687D41CA26721` |

The files are in `DevBuilds/FlipperEmulator 16.7`.

---

## Version 16.6 (development build, sound and Bluetooth checks, diagnostics)

A diagnostics file from 16.5 showed: the sound card now works in the Flipper (the 16.5 fix was right), but nothing played and the MP4 Player froze; Bluetooth never attached, without saying why.

- **Sound, checked end to end:** at every start the Flipper now checks the whole way of the sound and starts what is missing: the session manager (WirePlumber), a speaker ("sink") made of the emulator's sound card (it becomes the default speaker), and whether the card really plays (1.5 s of silence, watching the card's position). The Hardware tab shows the result: *on*, *no speaker* (the audio server has none for the card) or *stuck* (QEMU on the PC does not take the sound). **Try again** runs the check again.
- **MP4 Player 1.1:** it used the sound output as its clock, so a sound output that opens but never plays froze the picture too. It now tests each sound output before using it, and if the sound stops, the video goes on without it and says so.
- **Bluetooth:** the Hardware tab now shows why the adapter does not attach (usbipd on the PC does not answer, the PC does not offer the adapter, or the exact error), and a second click no longer interrupts an attempt that is still running. Before each start, Windows repairs the share: it frees an adapter still marked *Attached* from the last run, shares it again if the share was removed, follows the adapter to its new bus id if it was plugged into another USB port, and starts the usbipd service if it is stopped.
- **Save diagnostics:** a button in the Hardware tab writes everything needed to find a problem (sound, Bluetooth, network, service logs, app logs) to `Files/diagnose-<date>.txt`, to download in the Files tab.

Known: the Wi-Fi of the PC has no internet inside the Flipper (*"no uplink"*), because the Flipper OS kernel has no `veth` driver; choosing the network works.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.6.exe` | `B447C2EC502A9659C5CD9E850AEDA113C0E39A12F11152D63E0938BD47D680DF` |
| `FlipperEmulator 16.6.bat` | `4C82B8DAD972CC8960A586BC3F37930080CE11A6E5C018E8E991BBA56C98520D` |
| `FlipperEmulator 16.6.sh` | `2E5BF6E49F2E84BF493A353BF28A2CC0AC855039E84F91B0BB6A59F7AE3EDC60` |
| `FlipperEmulator-16.6-x86_64.AppImage` | `943EB5E9A677DFF4BB5563AC6987A1DBFC7219203CFEB7C7361F9C543E4D5906` |
| `FlipperEmulator-16.6-aarch64.AppImage` | `3D1F17CC0843B2C884F3D086FCC5E3CB43E4FC003CE68D89C1A5F0A206A86C3E` |
| `FlipperEmulator-16.6.pkg` | `48697F01598EFF4C06E419368F01572DED8BC8E818ECFFC9FE146811A6369F8E` |
| `FlipperEmulator 16.6 macOS source.zip` | `F2BAA3950499B08D2834E37A9401C1AA3055DA3B10F6375B242CC57759BD20D2` |

The files are in `DevBuilds/FlipperEmulator 16.6`. `AppCatalogue/MP4-Player-1.1-aarch64.AppImage`: SHA-256 `D8C5527992583AF1C565A13280832B3C60B0366D06018703EB217AED69F1CE5A`.

---

## Version 16.5 (development build, sound fix, MP4 Player and Bluetooth apps)

- **Sound, the real fix:** 16.4 moved the sound card to PCI, but the Flipper OS kernel has no driver for QEMU's generic PCI host, so the card was invisible (*"The emulator has no sound card"*). The actual cause (reproduced here with QEMU 8.2): QEMU's `virt` machine gives virtio-mmio devices the old **legacy** interface, and the Flipper OS sound driver refuses it (*"device does not comply with spec version 1.x"*). 16.5 starts QEMU with `-global virtio-mmio.force-legacy=false`, which makes the sound card (and the disk and network card, which work either way) use the modern interface. Tested in QEMU: with it the same driver finds the card, without it the driver refuses it. Windows, Linux and the Mac's Linux environment.
- **New apps in the store (Apps tab):** **MP4 Player** - videos from your Files with sound, plus a sample video that tests the left and right speaker; **Bluetooth** - scan, pair, connect and forget devices with the PC's adapter. Both are small native apps, nothing else has to be installed on the Flipper. Details under [What is this?](#what-is-this).
- **Slow first start:** the first boot of a fresh Flipper OS in software emulation can take minutes, and the Wi-Fi and sound setup gave up too early (10 s for the Wi-Fi radios, 5 s for the sound card). They now wait up to 30 s and 20 s, the Wi-Fi start up to 5 minutes.
- **Try again:** when Speakers, Wi-Fi or Bluetooth did not start, the Hardware tab shows **Try again** (and **Turn off** next to it) instead of only a red message.
- **Bluetooth:** after the adapter is attached, the Flipper also starts its Bluetooth service and switches the adapter on, so the Bluetooth app finds it right away.

Not testable here: the sound inside the real Flipper OS (its image cannot be downloaded in this build environment). The QEMU change was tested with QEMU 8.2 and a Linux kernel with the same sound driver; the apps were tested as aarch64 programs with the real SDL2 (picture, sound channels, simulated BlueZ).

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.5.exe` | `A595A4C2B5A148072A8DBB464AAC4DD5850ABE88E2B679F7E5EC4DEDC8B4F0AB` |
| `FlipperEmulator 16.5.bat` | `194618F4EA566F6A9FE054FA256A33722827FA3359114E70A4E1631796ECEB55` |
| `FlipperEmulator 16.5.sh` | `21FEC41FEB1AC22A5A351D33E365A3A7A6E2E6A1470DA20F7FA035F3845ABDF0` |
| `FlipperEmulator-16.5-x86_64.AppImage` | `258EA6616F0AAAD6151E538F7F3BED82012155C86591B71B9DF2CF3229EAD96F` |
| `FlipperEmulator-16.5-aarch64.AppImage` | `727A5CBABEDAB823D3682ECE339D59B505FB460A2722D380827249EDB6B6F7C3` |
| `FlipperEmulator-16.5.pkg` | `826877BEF187386534CB5FE8B19521210DEACC05BF0EACF0B6277485659806DE` |
| `FlipperEmulator 16.5 macOS source.zip` | `40DA78B171CCDA65382610002C0C027AC95F80C5956365ECBD32184B5825DA29` |

The files are in `DevBuilds/FlipperEmulator 16.5`. The apps are in `AppCatalogue` (SHA-256 `MP4-Player-1.0-aarch64.AppImage` `EE9ABD5F519CC669FD3D54223CFA6C22759661C06D4C696FD39F0F6BF20FE368`, `Bluetooth-1.0-aarch64.AppImage` `0FC53CD118B61585FBA4564CB63928A2B47E9B4C2BBB2C4930BA215FB99C61B3`).

---

## Version 16.4 (development build, plug and play sound and Bluetooth)

Goal of **16.4**: the hardware of the emulated Flipper works without the user having to do anything.

- **Sound (did not work, fixed in 16.5):** 16.3 showed *"The emulator has no sound card (QEMU started without sound)"* although QEMU had one. The sound card was attached to the old (legacy) virtio bus of QEMU's `virt` machine, which the Flipper OS sound driver does not accept. It is now a PCI card (`virtio-sound-pci`) on Windows, Linux and the Mac's Linux environment. No setup: start the real Flipper OS and the sound plays on the PC speakers. If the card is there but the driver still refuses it, the Hardware tab now says so with the kernel's message.
- **Bluetooth with one click (Windows):** the Hardware tab has a **Set up** button. The app window picks up the request within a few seconds and does everything itself: installs usbipd-win if needed (winget), chooses the USB Bluetooth adapter, shares it (one Windows administrator prompt) and tells the Flipper, which attaches it without a restart. Turning Bluetooth off in the tab gives the adapter back to Windows; `FlipperEmulator.exe bluetooth off` removes it for good.
- **Clearer errors:** if writing Wi-Fi, sound or Bluetooth into the Flipper OS image fails on Windows, the Hardware tab now shows the reason.
- Everything else is installed automatically as before (drivers are built once on the first start, a few minutes).

Not testable here: the sound and Bluetooth inside a running Flipper OS on a real PC. The driver build, the image changes, the Hardware tab and the new File Manager endpoints were tested.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.4.exe` | `D9F81A8D84C620CB83D6B66330D04701BFB400E913E87EDA20605EC3D494D8A6` |
| `FlipperEmulator 16.4.bat` | `A780DCC8475EF2FDE864B7B6176A5660C8DCE5CE098EC9DADF35110C04418D76` |
| `FlipperEmulator 16.4.sh` | `0981EDFE320CD2CF7B06CEB83183ED7F03BC6B5E00BD581B49E604260EEE5F45` |
| `FlipperEmulator-16.4-x86_64.AppImage` | `1D2AFC421B934D1C42A317BF8DCF94BA9C79C9DC0A85CAB85EB4C24015B9F766` |
| `FlipperEmulator-16.4-aarch64.AppImage` | `66A2AA1A8BF06761EFBE575B688AE60E4DC1A339DD8762E21A60FD767D7B1812` |
| `FlipperEmulator-16.4.pkg` | `D7C5C8B52CE97C9CA7931A2D2700B733A1423EB58B8EDC8A433EFD66E328B86B` |
| `FlipperEmulator 16.4 macOS source.zip` | `A6E89752F1468858A7D7C14B05278C519EB20F17B400FA077D380E7930DFEB45` |

The files are in `DevBuilds/FlipperEmulator 16.4`.

---

## Version 16.3 (development build, driver build fix)

Version **16.3** fixes the error that the Hardware tab of 16.2 showed on Windows: *"The drivers for Wi-Fi and sound could not be prepared on this PC: the setup in the Linux environment ended with code 2"*. Without these drivers there was no Wi-Fi and no sound in the Flipper.

- **Cause:** building a Linux driver also compiles a few small helper programs for the PC itself. That needs the normal C compiler (`gcc`) of the private Linux environment, not only the compiler for the Flipper (ARM64), and it was not installed there. The build stopped right at the start (code 2 of `make`).
- **Fix:** the tools now include `gcc` and the C library headers (Windows: installed once in the Linux environment; Linux and the Mac's Linux environment: through the administrator helper, so Linux asks once for your password after the update). Before building, the program checks that this compiler works.
- **Clearer errors:** every step of the driver build now reports its own reason to the Hardware tab (for example the first compiler error), instead of only an exit code.
- Start the real Flipper OS once with 16.3: it builds the drivers (a few minutes), and the Hardware tab should then show Speakers and Wi-Fi as working.

Tested: the build reproduces the old error without the PC compiler (code 2) and now reports *"The compiler gcc of this computer cannot build programs"* in that case; with the compiler both drivers are built for the current Flipper OS kernel.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.3.exe` | `85FE09CB73BA008996C06C0E0EB7A6BE0BBE035038F29E3928D6A2978911111D` |
| `FlipperEmulator 16.3.bat` | `17616393321FBF4F92205B03EC0FB06C79C20CD7CF3141CC42D9640F8F9C7CED` |
| `FlipperEmulator 16.3.sh` | `6AAF4A74853A41AA70874039EAEA8AA85E18222A65AA648AB33008F60D39BF05` |
| `FlipperEmulator-16.3-x86_64.AppImage` | `96584A7623D872C7BDC18715817C399ED125E480BD2BFB02DA50991FF515FC22` |
| `FlipperEmulator-16.3-aarch64.AppImage` | `6B07B863C670E454485DC4B9E6BA586B940323D516AF03EA90EB803228FD58F0` |
| `FlipperEmulator-16.3.pkg` | `A08FB7729B1CD1EE3147972C6FD246BB5C5A85DC86C7F2E3FE6D032FC9313EDF` |
| `FlipperEmulator 16.3 macOS source.zip` | `B557244203366BBA37D75CB93A2AE1919C5129BB1AF92F8A4BFD170E25F7CBBD` |

The files are in `DevBuilds/FlipperEmulator 16.3`.

---

## Version 16.2 (development build, Hardware tab)

Version **16.2** adds the **Hardware** tab to the File Manager and fixes what testers ran into with 16.1:

- **Hardware tab:** speakers, microphone, Wi-Fi, Bluetooth and the network cable in one place, each with its state, the reason when it does not work and an on/off switch. Details in [Hardware tab](#hardware-tab).
- **Sound fix:** in the emulator nobody logs in on the Flipper's screen, so apps did not find the Flipper's audio server (PipeWire) even with a sound card. The emulator now uses the user's PipeWire or starts one and makes it reachable for apps.
- **Wi-Fi without Wi-Fi on the PC:** a PC on a network cable gets the open demo network *Flipper Emulator*, so the Flipper's Wi-Fi settings are not empty.
- **Clearer errors:** if the drivers for Wi-Fi and sound cannot be built, the reason is shown in the Hardware tab.
- **Linux:** one new command of the administrator helper (`guest-hw on`), so Linux asks once for your password after the update.

What was tested: the Hardware tab page and all its answers (with a simulated system), the switch service (requests, remembered state, turning the internet off and on again), writing everything into a btrfs test image (Windows script and Linux helper), the PowerShell part with a simulated PC, PowerShell syntax and the `.exe` content. **Not tested yet** inside a running Flipper OS: sound through PipeWire, the switches for Wi-Fi, sound and Bluetooth. If something does not work, the Hardware tab now says why.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.2.exe` | `63C274D74081F8E8B9471AA5BFBB7B3865F0C3A79C64CF3F0D32824500755634` |
| `FlipperEmulator 16.2.bat` | `9E01CB1618B305132006EB0375C1E549BC12719C88E2C986FA9F1AD705F149EB` |
| `FlipperEmulator 16.2.sh` | `EB76103BF585B8FDDD575787938570ACABD77E1EC89A0146F9AD056A7748F86F` |
| `FlipperEmulator-16.2-x86_64.AppImage` | `135E1A7A0DF03AABDF6C294E9E404FA066F1EE02B179F52B5DD8EC726C3B1B09` |
| `FlipperEmulator-16.2-aarch64.AppImage` | `D83F8D0DAC279B7180C3B680DBA9AB48030A97A6ECF402C6997C63908FA6D49B` |
| `FlipperEmulator-16.2.pkg` | `046003102CC61FFF6DDA93D7B1BCA46013686915AAA5681D02EDC8C5305597B3` |
| `FlipperEmulator 16.2 macOS source.zip` | `F3FB9BD2A0C5529D31630CA00530659DDE390AFB189B9BDAA6CD7196FA105DA4` |

The files are in `DevBuilds/FlipperEmulator 16.2`.

---

## Version 16.1 (development build, sound and Bluetooth)

Version **16.1** brings **sound** to the real Flipper OS (Windows and Linux) and lets it use the **PC's Bluetooth adapter** (Windows, opt-in). Both were requested by a tester. Details in [Sound and Bluetooth](#sound-and-bluetooth).

- **Sound:** QEMU gets a virtio sound card; the matching driver (`virtio_snd`) is built once per Flipper OS kernel together with the Wi-Fi driver. If you already used 16.0, the drivers are built once more at the next start (a few minutes).
- **Bluetooth (Windows):** new Start menu entry and commands `bluetooth` / `bluetooth off`, using usbipd-win and USB/IP.
- **Linux:** one new command of the administrator helper (`guest-sound on|off`), so Linux asks once for your password after the update.
- Everything else is unchanged from 16.0.

What was tested: building the sound driver for the current Flipper OS kernel, writing sound, Wi-Fi and Bluetooth setup into a btrfs test image and removing them again (Windows script and Linux helper), the QEMU sound card options with QEMU 8.2, choosing the right sound output on Linux, reading the device list of usbipd-win, PowerShell syntax and the `.exe` content. **Not tested yet:** sound and Bluetooth inside a running Flipper OS (that needs the real image in QEMU and, for Bluetooth, a Windows PC with usbipd-win), so please report how it behaves.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.1.exe` | `0D8F67782544B95AB2070F37981E8FDB1168795AD92299C00527DD767206A5DD` |
| `FlipperEmulator 16.1.bat` | `1C781D7219D61F4543C45F588A9A5803E8E5BE7D153EC9FEC4E7C7DD7F3531FB` |
| `FlipperEmulator 16.1.sh` | `31297B8AB0F2711C19B3FCB271D3EDBA23434F12C2E77F0469B16DCA9C44205A` |
| `FlipperEmulator-16.1-x86_64.AppImage` | `26E057016CA2B6461CC9BEC03E8CC71EFE270064E2B664DBDCE6CE8C57CBD711` |
| `FlipperEmulator-16.1-aarch64.AppImage` | `0BE2C6CE2F4CF04C2E7C27BA95D0DF556FB8B3BF0BF10F309CB52F83BAFF0A1D` |
| `FlipperEmulator-16.1.pkg` | `E09B2DE34F83F1189611BD4A8811F81248B77E1A1BC4CA7D146F390A3E77E701` |
| `FlipperEmulator 16.1 macOS source.zip` | `5EA7FFBBD35E7EC32205FA63FAAD40457423AFEC89F35D52F42DE72AA6D729CC` |

The files are in `DevBuilds/FlipperEmulator 16.1`.

---

## Version 16.0 (development build, Wi-Fi of the PC)

Version **16.0** brings the **Wi-Fi network of your PC into the Flipper's Wi-Fi settings** (Windows, Linux and macOS). It shows up in *Settings > Wi-Fi* with the same name; the Flipper only connects when you choose it. Suggested by a tester. Details in [Wi-Fi of your PC in the Flipper](#wi-fi-of-your-pc-in-the-flipper).

- **New:** simulated Wi-Fi in the real Flipper OS (Linux driver `mac80211_hwsim`, built once for the kernel of the image from Flipper Devices' kernel source) with an access point that has the name and - on Windows and Linux - the password of your PC's network, with DHCP and internet.
- **New commands:** `wifi off` and `wifi on`.
- **Linux:** three new commands of the administrator helper, so Linux asks once for your password after the update; the first start with Wi-Fi installs an ARM64 compiler and build tools.
- Everything else is unchanged from 15.1 (Terminal, preview download).

What was tested: building the driver with the scripts of all three versions for the kernel of the current Flipper OS (7.4.0-rc6, commit `a522a63`), as root in the Windows Linux environment and as a normal user on Linux; writing it and the access point into a btrfs test image and removing it again (Windows script and Linux helper, links in the image are refused); reading the network and password from Windows profile files and from NetworkManager; the access point configuration with wpa_supplicant; PowerShell syntax and the `.exe` content. **Not tested yet:** the Wi-Fi inside a running Flipper OS (loading the driver, the network in the Flipper's Wi-Fi list, connecting) - that needs the real image in QEMU, which could not be run here. Please report how it behaves.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 16.0.exe` | `E4CE8DBF39F34384EF38D97D009984D1764875F57CB0219AD8152F98BD420B5B` |
| `FlipperEmulator 16.0.bat` | `E28B958A36E815D20F72117243030B0E8A3224C3B03F11A3CC861AB96B6F2607` |
| `FlipperEmulator 16.0.sh` | `1C1F7F782F1314C2B5F06FBDEC6CC82148023BC02135010EB2174DFAF227E033` |
| `FlipperEmulator-16.0-x86_64.AppImage` | `2A61522F49F05834FA821E8911A5D24C237A7EF63C8ECF90BD644C30DBF30680` |
| `FlipperEmulator-16.0-aarch64.AppImage` | `90E5DD3DFD264004925485233BA6AABAE648F636F12D614E35510474D7EB03D8` |
| `FlipperEmulator-16.0.pkg` | `E9E770E66563DCE4F7CE955DF913E20F47A05DFC9EC048216F1A67BA0F8FF1FC` |
| `FlipperEmulator 16.0 macOS source.zip` | `2A49E92963072B6702FD91BCF6D7A6D36716A95F6CAAB8130E755D234DA1C31D` |

The files are in `DevBuilds/FlipperEmulator 16.0`.

---

## Version 15.1 (development build, FlipCTL preview download)

Version **15.1** fixes the first installation (and *Reinstall*) with the newest Flipper OS images on Windows, Linux and macOS. It stopped right after *"Looking for the FlipCTL preview"* with *"The action did not finish - Unclear cause (exit code 1)"*.

- **Cause:** the FlipCTL preview (`fake-flipctl2`) was part of Flipper Devices' test suite `rk3576-linux-tests`, which the images carried in `/flipperone-testing`. On 18 December 2026 Flipper Devices removed that test suite from the images (build scripts: *"ospack: Drop the rk3576-linux-tests suite"*). The setup found no preview and stopped. The real Flipper OS itself does not need it (its own FlipCTL serves port 8899).
- **Fix:** if the image has no preview, 15.1 downloads it from GitHub (`flipperdevices/rk3576-linux-tests`, fixed at commit `e65a852`, the last version the images contained) and uses it only if the SHA-256 over all its files matches the value built into the program. Images that still contain the preview are used as before.
- **Clearer error:** messages of the setup inside the Linux environment now always appear in the activity log (before, the actual reason could be missing there).
- **Linux:** the administrator helper changed slightly (it no longer stops when the preview is missing), so Linux asks once for your password after the update.
- Everything else is unchanged from 15.0 (Terminal).

What was tested: the setup script of Windows and the Linux version with a test image without preview (download, check, the preview server answers), a changed download (refused), PowerShell syntax and the `.exe` content. Not tested: a full first installation on a real Windows PC and Mac with the current Flipper OS image.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 15.1.exe` | `B18898C4B26F6F5397360A4116626A00FB24447FA57993F62E21350F83EFDB08` |
| `FlipperEmulator 15.1.bat` | `D57E4E2C2B3E4006151F9AD563E8A488C507DCB80FA06693AD9E58E2DADC87E1` |
| `FlipperEmulator 15.1.sh` | `D3A003F56A175EEF68918E9EF4090AACD187E4CBA40DDA6235EFDB1605B3BB97` |
| `FlipperEmulator-15.1-x86_64.AppImage` | `FB43D7384577FBA97A1B420360F89491AA8B7434D6AF34F37B339E3694E5F6DD` |
| `FlipperEmulator-15.1-aarch64.AppImage` | `37A2CE365EACA3664713BD492DC4E2137FA7EC096998BE8ECBF8A223450F4B0A` |
| `FlipperEmulator-15.1.pkg` | `0E8551ADBCCAA69EEF83561F694F55AF83B3B60171EBC430AC9514F669FB3F29` |
| `FlipperEmulator 15.1 macOS source.zip` | `031E218CD9C4201CEB8B5962DD43955010DEB52CC1DDC63BEDC400F933CEDE80` |

The files are in `DevBuilds/FlipperEmulator 15.1`.

---

## Version 15.0 (development build, Terminal)

Version **15.0** adds a **Terminal** to Windows, Linux and macOS: a command line inside the running real Flipper OS, opened with one click and without a password. Suggested by a tester who wanted to run commands from the Flipper One documentation. Details in [Terminal](#terminal).

- **New button:** *Terminal* in the *Manage* row. The four buttons of that row have shorter names: *Stop All*, *Terminal*, *Server Log*, *PC Backup* (same functions as before).
- **New command and shortcut:** `terminal` on the command line and *Flipper OS Terminal* in the Start menu / application menu.
- **SSH only on this PC:** QEMU forwards the SSH server of Flipper OS to `127.0.0.1` (port 8960-8969). The program uses its own key, which it adds once to `/home/user/.ssh/authorized_keys` in the image (links inside the image are refused, other keys are kept). Fallback: password `user`.
- **Linux:** the administrator helper has one new command (`guest-ssh`, it adds the key to the image). Because the helper changes, Linux asks once for your password after the update (as with every helper update).
- **Mac:** the Terminal app opens a session that goes through the private Linux environment to the Flipper OS.
- Everything else is unchanged from 14.5.

What was tested: the new parts of all three versions were checked here (PowerShell syntax, the shell scripts, the Linux window with a real terminal window and SSH login with the key, adding the key to a btrfs test image with the Windows script and the Linux helper, refusal of links in the image, the Mac window). The connection to the SSH server of a real Flipper OS inside QEMU could not be started here and is therefore **not tested yet**.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 15.0.exe` | `31EA6BAC4475489BBA55D680BA2860F9D3549D5982F7EE60802FE3417920C948` |
| `FlipperEmulator 15.0.bat` | `AFC8B3437E11CCDC7CDDE00470336784DE7740C6AE91F26325131439EC19795C` |
| `FlipperEmulator 15.0.sh` | `42F57690D086B42B5156F22FFFCE1618A4F5D14BAED62B1700E378350E0CDF2A` |
| `FlipperEmulator-15.0-x86_64.AppImage` | `CA9B1C5642BC75E74FDE6F630BA077E8E84CAC177F4B17BDC9D6285697BD0A07` |
| `FlipperEmulator-15.0-aarch64.AppImage` | `DD40A85E50F12CF849C59FBEA9AD750586EBD73B3686CCD7FA41580392095A5C` |
| `FlipperEmulator-15.0.pkg` | `A451AC008327AB44F80EF0BBD88C83C69A2266E87949FE2606A854495DE50710` |
| `FlipperEmulator 15.0 macOS source.zip` | `310EFFBC074DAB98D465E0185C78F2B5E2B7818F3190A8500C464E18ABD9F738` |

The files are in `DevBuilds/FlipperEmulator 15.0`.

---

## Version 14.5 (development build, Windows QEMU download)

Version **14.5** fixes the download of QEMU on Windows, which the real Flipper OS needs. On a PC without QEMU it stopped with *"The checksum file of this QEMU download could not be loaded"* followed by a *404* error.

- **The checksum file has another name:** the QEMU for Windows server (`qemu.weilnetz.de`) publishes the SHA-512 of `qemu-w64-setup-<date>.exe` as `qemu-w64-setup-<date>.sha512`. The program asked for `qemu-w64-setup-<date>.exe.sha512`, got *404 Not Found* and - correctly - refused to use the unchecked download. 14.5 loads the right file (and still tries the old name).
- **Old fallback addresses:** the server keeps only the newest QEMU builds. The fixed fallback names from August no longer existed; they now point to the current builds. Normally the program reads the newest builds from the server's index page anyway.
- **Clearer messages:** a missing checksum file is no longer reported as a "damaged download".
- Linux and Mac are unchanged (they install QEMU from Ubuntu's packages); their files only carry the new version number. PCs that already have QEMU are not affected.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 14.5.exe` | `814268EC863671FAB1052CEAEB4161D4EC6C9013E4BDB5BA6F19C1D4C6650AC5` |
| `FlipperEmulator 14.5.bat` | `BA2D9C4DEE45DAD05CC53340B7AB4213206DA9449009E210B27DB6AB13CA2D22` |
| `FlipperEmulator 14.5.sh` | `B9F98E8963775B9CDE5F4C860FFA0D88C616C718FBAD519E0CB4CF349FAA59CA` |
| `FlipperEmulator-14.5-x86_64.AppImage` | `DA8E700DFB048A9C5638AAA534948D5D1363568678A819DF69598546B90061F5` |
| `FlipperEmulator-14.5-aarch64.AppImage` | `81F542AED18F0BD8DFF213B689AC07DCCEFAE9546F2ADEEE6BF48CB90DF3FB4E` |
| `FlipperEmulator-14.5.pkg` | `50163AD78996103580DFC6FDDB0ACF95037CB8754246289779A2808DA60E25D4` |
| `FlipperEmulator 14.5 macOS source.zip` | `17C5BCEE8580AA713C94C525BD3974B0DD6C965EDACD907FF4C2F25EEFBD9EAA` |

The files are in `DevBuilds/FlipperEmulator 14.5`.

---

## Version 14.4 (development build, Flipper OS Basic profile)

Version **14.4** works with the newest Flipper OS builds again, on Windows, Linux and the Mac.

- **The new profile names of Flipper OS:** on 9-11 December 2026 Flipper Devices renamed the profiles of Flipper OS: *Minimal* is now **Basic**, *Desktop* is now *Desktop Computer* (and *No Graphics* is *Basic* with the video output off). The emulator looked for the root file system under the old name `@Minimal`, so every image downloaded since build 2519 stopped with *"The Flipper OS root filesystem was not found in the image"*. 14.4 finds `@Basic` and still accepts `@Minimal` for older images. The kernel, the network setting, the File Manager, the file backup and the colorway now use whichever profile the image has, and the real Flipper OS boots with that profile.
- **The download is checked:** Flipper Devices now lists a SHA-256 for every file of a build. 14.4 checks the Flipper OS image against it before unpacking; a download that does not match is deleted and the next build is tried. The fallback address points to a current build (2524).
- **After a new image** the kernel files of the old image are removed, so they are always taken from the image that boots.
- The administrator helper on Linux and in the Mac's Linux environment is renewed (version 5): on Linux the app asks once for your password after the update.

What the new Flipper OS brings (in the real Flipper OS mode): a reworked main menu and home screen, an app catalogue with icons (apps are downloaded from the catalogue), update information in System Info, a Flipper design for the KDE desktop and new apps such as Wi-Fi Scanner, Screen Recorder and Radio Detector. Apps that need real hardware (Wi-Fi, radio, 5G, USB-C) open, but find no hardware in the emulator. The FlipCTL preview is unchanged.

Tested with images built like the new and the old Flipper OS (`@Basic` and `@Minimal`): preview setup, kernel extraction, network setting, file backup and colorway on Windows (WSL scripts) and Linux (helper). The real download of the 2 GB image and the boot in QEMU could not be tested here and should be checked once with *Reset* and *Real Flipper OS* before this becomes a release.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 14.4.exe` | `A4F740F04F3AE4BEEB8E4E1E55252120BF5DFA8FFFDE35D34A6708E642394A23` |
| `FlipperEmulator 14.4.bat` | `15B671315561D3481817167A0E73AC64D582E4905F13B978ED30DDEE646215F3` |
| `FlipperEmulator 14.4.sh` | `3A4A9A1C0E9019964EEF12EB864D0EDE9BC05DD9D57C7883202A35EED8684746` |
| `FlipperEmulator-14.4-x86_64.AppImage` | `EBA7960F1B5BAE3939CC1423F66F9DD7A915907DD0099A158E9BB8BCE3818BEB` |
| `FlipperEmulator-14.4-aarch64.AppImage` | `6888003CC9141E6008FB8104304608E97794DFBB14E0BEB6026F66B70AEFAC37` |
| `FlipperEmulator-14.4.pkg` | `88F31ACB80127BE4F4F543C9244EFC44AE33BB0110616B1315A5B06B378FB377` |
| `FlipperEmulator 14.4 macOS source.zip` | `A7583317E2BF52B21AB73773AEC5192CE3C6A38C9EE6316CDF7AF1B85D00A457` |

The files are in `DevBuilds/FlipperEmulator 14.4`.

---

## Version 14.3 (development build, image check fix)

Version **14.3** fixes the real cause of the message *"The Flipper OS image is still open in another program"* that the Mac tester saw: it was a false alarm of the safety check added in 13.8. The check looks through all running programs with `find`, and GNU `find` itself keeps the image open while it searches - so the check found its own search tool and refused. This affected the **preview setup and the real Flipper OS on Linux (13.8 to 14.2) and on the Mac**. The search now finishes completely before the hits are checked again, and programs that have already ended are ignored. Tested with GNU `find`: 30 of 30 checks were false alarms before, 0 of 30 now; real holders (open file or memory mapping) are still found.

The administrator helper is renewed (version 4): on Linux the app asks once for your password after the update; on the Mac this happens automatically inside the Linux environment. Windows is unchanged.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 14.3.exe` | `543BC78822DC0C3F73A7EF8EE641F9B27A97BCF1A3BB6DDDE94D5679C05E4848` |
| `FlipperEmulator 14.3.bat` | `4A8586951FE298BB7FE6FD75E8E7383D91262FF40E4C15B2EF8CDF0FEB98FD3D` |
| `FlipperEmulator 14.3.sh` | `2316543F7C214677A3B306AA1AEBD9765998DF32C428107C1F745E3062997AEE` |
| `FlipperEmulator-14.3-x86_64.AppImage` | `8227F52CBBB26128BCDE92FCF738F698DEFA3377CA149291986383284F3CF8EB` |
| `FlipperEmulator-14.3-aarch64.AppImage` | `6C4547CE6926AC51DE7E260D36F77F75998D81B5585812BC39313CEADA5726DB` |
| `FlipperEmulator-14.3.pkg` | `D5DC1D3023316480F05165CC48235A9573CDDE76C51335541AD710842631ACF5` |
| `FlipperEmulator 14.3 macOS source.zip` | `ED4567C9C841DDE078DE7FBB03A8E47479F570D42B18A312D7CBE864393D009E` |

The files are in `DevBuilds/FlipperEmulator 14.3`.

---

## Version 14.2 (development build, real Flipper OS fix)

> **Note:** the actual cause of this message was found and fixed in [14.3](#version-143-development-build-image-check-fix).

Version **14.2** fixes a problem a Mac tester found: the **real Flipper OS** (and the FlipCTL preview setup) stopped with *"The Flipper OS image is still open in another program"*, although no emulator was running.

- **Leftovers of an interrupted run are cleaned up:** if the app was closed, the Mac went to sleep or an action was cancelled, a step could keep working in the background and keep the Flipper OS image open. Before every action the Mac app now stops such leftovers inside the Linux environment, and *Cancel* also stops the administrator helper step.
- **Automatic repair on the Mac:** if the image is still held anyway, the app restarts its private Linux environment once by itself and tries again - no Terminal needed.
- **Linux and Mac:** a running real Flipper OS is stopped before its image is prepared again, the check for "image in use" now compares the exact file (device and inode) and the message names the program that still has the image open, so a report shows the cause right away. The administrator helper is renewed (version 3): on Linux the app asks once for your password after the update.
- Windows is unchanged from 14.1.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 14.2.exe` | `65D8AB62596B80D924BEDE1CA68A7C9138D28D9519DB5F6A7462A6F9A1F7DFCB` |
| `FlipperEmulator 14.2.bat` | `E6352883921D19FD04F82CF677A7626D1811C300721BB4B1D79BD4B53B4F00D1` |
| `FlipperEmulator 14.2.sh` | `C7D936016EB1D88C6B50214B12596C7D4B9C88CBDE1AF3BCF8784647402A4716` |
| `FlipperEmulator-14.2-x86_64.AppImage` | `22E2B739280107398B41E55A2E1F14E85960AB25EDD2747E44119B77A02CB34A` |
| `FlipperEmulator-14.2-aarch64.AppImage` | `B8228FB6BA32693F04B352FF8A1169F8632E04C6280FE2D9EC872BFE999AD232` |
| `FlipperEmulator-14.2.pkg` | `9FC1C27CFA884A0792AFF9902501BFE894406B2C3A89FC845D35A6CC918ABCC1` |
| `FlipperEmulator 14.2 macOS source.zip` | `7161518C792DD9C866ADA607494D8FBAB55A12AF9AEC0CFF57246C5014044F7A` |

The files are in `DevBuilds/FlipperEmulator 14.2`.

---

## Version 14.1 (development build, Windows fix)

Version **14.1** fixes a bug that came with the security update 13.8: **on Windows the app did not open at all** (13.8 and 14.0, `.exe` and `.bat`). Since 13.8 the `.bat` starts its PowerShell part without `Invoke-Expression`; a comment line at the top of the file contained the start marker of that part, so PowerShell was given the wrong text and stopped before the window could open. 14.1 looks for the marker only at the start of a line, and the comment no longer contains it. Before the build, the PowerShell part is now also checked with a syntax parser.

Nothing else changes: Linux and macOS work like in 14.0, and everything from 13.8 (security update) and 14.0 (macOS version) is included.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 14.1.exe` | `FBA43A1E8B1D81C746342421C4DF7B9A42DDC63B750AD05D815400FA549221C1` |
| `FlipperEmulator 14.1.bat` | `42A75A11B11C0A659624FE437BAB777437FFF85437E22A9A101234C10A5E9E0D` |
| `FlipperEmulator 14.1.sh` | `8878AD9779B923DD8001AB910E3F40F9BB434A3D0475901509786DFF730B967E` |
| `FlipperEmulator-14.1-x86_64.AppImage` | `438897C703B21A456AA8A00B703CDF65929D1757E4F079B5DCABB82DC0BB82DC` |
| `FlipperEmulator-14.1-aarch64.AppImage` | `310E20B3626C290BA42796DD40CB6E7F4B140ACDD5AAFDA8F344C49C66B2DA59` |
| `FlipperEmulator-14.1.pkg` | `0D50E51BBB42013138C2B7B5D36E4A46891F69D0282C62E8A50F6AEB383B3B3D` |
| `FlipperEmulator 14.1 macOS source.zip` | `2600E7DD9B75403DD99D51E1E0AC1CB580CBB8B5EA4C3863B973A0B7B4AE608D` |

The files are in `DevBuilds/FlipperEmulator 14.1`.

---

## Version 14.0 (development build, macOS)

Version **14.0** adds the **macOS version**. Windows and Linux work exactly like in 13.8.

> **Note:** like 13.8, the Windows files of 14.0 do not open. Please use [14.1](#version-141-development-build-windows-fix).

- **macOS installer** `FlipperEmulator-14.0.pkg`: one file, double-click, the program lands in *Applications* with a desktop icon and opens by itself. It installs Python 3.12 and Qt for Python for the app (pinned checksums) and nothing in the background.
- **Same window on the Mac:** the app window, the Flipper One modes, colorways, File Manager, Flipper Zero emulator with its qFlipper-style window, Community & Feedback, Check for updates and Uninstall Everything - 1:1 like on Windows.
- **Private Linux environment via Multipass**, set up automatically on the first start (one macOS password dialog), the Mac counterpart of WSL.
- **Linux build:** gets a hidden "headless" mode that the Mac uses inside its Linux environment. Nothing changes for Linux users.
- [SECURITY.md](SECURITY.md) describes the Mac installer and its download checks.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 14.0.exe` | `DB4693E70613F0530F7C8EA59E0F54307B32054F71E820EC36C6DC4030824ABB` |
| `FlipperEmulator 14.0.bat` | `C3902B7E5847C5A66CDCD48ADEB39F069318D6BA46186EB9B14657FED4577DD0` |
| `FlipperEmulator 14.0.sh` | `0DCE5E7E3F53A63BE45208BCAFED96C0CB55CA2D3FEF6C593229F304805E9588` |
| `FlipperEmulator-14.0-x86_64.AppImage` | `E85F306B8F19E12FA9D3928A6EBC53F8E62816F023815D1517C2C3F69AA7E178` |
| `FlipperEmulator-14.0-aarch64.AppImage` | `DACAC12E47ED8C19543770BD84722C168A16324B71AEFE8FC08520D077ED74F7` |
| `FlipperEmulator-14.0.pkg` | `6FA4BEC1A2C73A34AB86D75368A307A83245D48F7782625EDDA5743C3A4362CB` |
| `FlipperEmulator 14.0 macOS source.zip` | `79BE8003F16A92AE3635BA27F874554029E0436C309022A1A81DD1DD240A7FE2` |

The files are in `DevBuilds/FlipperEmulator 14.0`. The Mac version could not be tested on a real Mac while it was built; please test it once (install, preview, real OS, File Manager, Flipper Zero, Uninstall Everything) before it becomes a release.

---

## Version 13.8 (development build, security update)

> **Note:** the Windows files of 13.8 (`.exe` and `.bat`) do not open because of a bug in the start line. It is fixed in [14.1](#version-141-development-build-windows-fix); Linux is not affected.

Version **13.8** answers a security review of the project. For you everything looks and works the same; on Linux the app asks once more for your password after the update, because the administrator helper is renewed.

- **Local web services (Windows and Linux):** the File Manager accepts changes only with a secret that only its own page carries, refuses requests from other web sites (Origin / Sec-Fetch checks, no CORS, JSON only), shows files from the Flipper OS never as active pages and has a strict Content-Security-Policy. The FlipCTL preview server gets a guard that keeps it on `127.0.0.1` and refuses foreign host names, other web sites and cross-site WebSockets.
- **Flipper Zero emulator:** Renode opened its monitor (which can run Python) and its console on all network interfaces. A small preload library now keeps them on `127.0.0.1`, and they answer only to the windows of Flipper Emulator (a new secret for every start), so neither the network nor apps inside the emulated Flipper One can use them. The emulator source is downloaded at a fixed, checked commit.
- **Downloads:** Ubuntu, Node.js, Python, Qt for Python, zstd, QEMU (fail-closed), the Visual C++ runtime and the firmware are checked against published checksums or signatures before use; ZIP archives are unpacked with path checks. Apps from the app store are checked against the repository checksum in the browser, and importing your own app asks for confirmation.
- **Updates:** only release files of this repository with a published SHA-256 are installed.
- **Windows start:** the `.bat` no longer uses `Invoke-Expression` and runs with `-ExecutionPolicy RemoteSigned` instead of `Bypass`.
- **Linux helper:** exact command list in the sudo rule, image locked to root while mounted (nobody else may have it open), one helper at a time, crash recovery, optional password mode.
- New [SECURITY.md](SECURITY.md) with the security model, all download checks and private vulnerability reporting.

SHA-256 of the build files (also in `SHA256SUMS.txt`):

| File | SHA-256 |
|---|---|
| `FlipperEmulator 13.8.exe` | `FC22A773192C85ACD750F69BABA396E0EDA487097264BDB6675B0CADF4785B33` |
| `FlipperEmulator 13.8.bat` | `9A2393722BD0E4CB9FCAE361764EEE277610805E5A5E91C26F3980D1EFF41942` |
| `FlipperEmulator 13.8.sh` | `1B516225FC793257189F7DEEEEFF007F1CDE04EFF2911C2C72EAF1C1941E1CB1` |
| `FlipperEmulator-13.8-x86_64.AppImage` | `A5965E8D9FD8F72817147C0B0EDA51C39E27FEE5236B712CDC9FCD58349C83A9` |
| `FlipperEmulator-13.8-aarch64.AppImage` | `D9E3807C0BEBD0C204B9A35D9A456B5829AA3B37232BA7A5149FE4D6D202908E` |

The files are in `DevBuilds/FlipperEmulator 13.8`. The Windows part could not be run on a real Windows PC while it was built; please test it once (install, preview, real OS, File Manager, Flipper Zero) before it becomes a release.

---

## Version 13.7 (previous release)

Version **13.7** is the first public release with the **Linux version** and fixes the start of the real Flipper OS with newer images:

- **Linux (experimental, tested on Kali):** the same app as on Windows, as an **AppImage** for x86_64 and ARM64 (double-click, done) or as the installer `FlipperEmulator 13.7.sh`. A setup window shows every step and asks once for the password; the app gets a desktop icon and a menu entry. Dialogs scale correctly on high-resolution screens. Details in [Linux](#linux).
- **Newest Flipper OS image is found automatically (Windows and Linux):** the Flipper OS image is a nightly build, and old builds are deleted from the download server after a while. Older versions of Flipper Emulator used a fixed build number and stopped with *404* once that build was gone. 13.7 reads the build list of the server and downloads the newest build; the known address is only the last resort.
- **Newer Flipper OS builds start again (Windows and Linux):** every image build has a different ID for its root file system. Older versions had this ID fixed in the program, so with a newer image the kernel never found its file system and the start kept waiting for 7 minutes. 13.7 reads the ID directly from the image.
- **Windows:** apart from these two fixes, the Windows app is unchanged from 12.2.

**Coming from an older version and the real Flipper OS does not start?** Update to 13.7 and use **Reinstall** once, so a fresh image is downloaded.

SHA-256 of the release files:

| File | SHA-256 |
|---|---|
| `FlipperEmulator 13.7.exe` | `E33EC366CE9E4F2629EF6FC4AD6B45605251BE5C90770ABEBC0ECE1C0FCC8735` |
| `FlipperEmulator 13.7.bat` | `598C37FDFCBE6CC9F759C79A175F276E63FFCCA939CDA51C7377FC25DA2018E5` |
| `FlipperEmulator 13.7.sh` | `38000B4A48BB37A0620BCB8255217F0E2C5DDAC6D45E54D0E8C1567C8AAB824A` |
| `FlipperEmulator-13.7-x86_64.AppImage` | `AA1244A56FB05D5BFFC2AE3AB281A78CCBFB5206556366D90F24177D9D83B9A8` |
| `FlipperEmulator-13.7-aarch64.AppImage` | `7F01B7C6BBE04A5664CE2551E2EA3D52D72215032E3F93AEAD346ABA4BB7718C` |

The files are attached to the release on the [Releases page](https://github.com/wasabicover258/Flipper-Emulator/releases) and are in `DevBuilds/FlipperEmulator 13.7`.

---

## Version 13.0 (development build)

Version **13.0** brings Flipper Emulator to **Linux** and keeps the Windows version unchanged:

- **Windows:** `FlipperEmulator 13.0.exe` and `FlipperEmulator 13.0.bat` are the same as 12.2 - only the version number changed.
- **Linux (new):** `FlipperEmulator 13.0.sh` installs the same app on Linux (x86_64 and ARM64): same window and look (fade between the dark Flipper One and the light Flipper Zero theme), same actions, same activity log and the same explanations when something fails. Desktop icon and menu entry, one click to start. Details in [Linux](#linux).

SHA-256 of the files:

| File | SHA-256 |
|---|---|
| `FlipperEmulator 13.0.exe` | `442F918A7C77DA89FA17B07B0CE4528A5A83B84F527DA6BEB959F79D3A1C2263` |
| `FlipperEmulator 13.0.bat` | `569CACFB177C42D8992A47B7BF6D1E419809A86A89DBF4ADB26570275886D787` |
| `FlipperEmulator 13.0.sh` | `977A607FA93C66D870468962C157DF5C117343164BB74141782B18CE4B5CF7A2` |

The three files are in `DevBuilds/FlipperEmulator 13.0`.

---

## Version 12.2 (previous release)

Version **12.2** adds two things to the File Manager and keeps everything from 12.1:

- **Import app:** in the **Apps** tab, the new **Import app** box installs an `.AppImage` from your PC with one click, or by dropping the file on the tab. The file is checked first (type-2 AppImage, built for ARM64) and wrong files are explained in plain words; an app of the same name is only replaced after you confirm; several files can be imported at once; a progress bar shows the upload. Putting the file into `/home/user/Apps` by hand still works, this just makes it easy.
- **Select several items in the file explorer:** drag a box over files and folders with the left mouse button, **Ctrl+click** and **Shift+click** work as in the Windows explorer, **Ctrl+A** selects everything. A **right-click on the selection** acts on all selected items: download several files, install or remove several apps, delete several items after one confirmation.

Included from 12.1 and the development builds before it: the qFlipper look, the real file explorer of Flipper OS, the app store, the virtual microphone and the **Mic test** app.

SHA-256 of the release files:

| File | SHA-256 |
|---|---|
| `FlipperEmulator 12.2.exe` | `4589A0D6F68C1F9EE93E3733F2D70546977068B6D987576ADF8FAEA6109458DE` |
| `FlipperEmulator 12.2.bat` | `A17D25C46A41E4FFCEF6E1307D9FB33FDEFFA251C9A85DF8C702042EE0B45D8E` |

`FlipperEmulator 12.2.exe` and `FlipperEmulator 12.2.bat` are the files of the release on the [Releases page](https://github.com/wasabicover258/Flipper-Emulator/releases) and in the `Public Releases` folder.

---

## Version 12.1 (previous release)

Version **12.1** gives the File Manager the look of qFlipper and adds the real file explorer of Flipper OS. It includes everything from 11.5 and from the development builds 11.6 and 12.0:

- **New look:** the File Manager uses the qFlipper style (amber frame, pixel font, tabs, folder grid, icons).
- **File explorer:** the **Files** tab shows the real file system of the Flipper One like the qFlipper file view, with back/forward, path bar, hidden-files switch, upload, new folder, rename, delete and download. Recordings can be played, pictures and text files viewed, and `.AppImage` files installed with a right-click. Changes are only possible inside `/home/user`.
- **App store** (since 11.6): the apps in the repository folders `AppCatalogue` and `AppCatalogue/OSINT` with search, filters, install, update and remove; long lists stay tidy.
- **Microphone** (since 11.6): the PC microphone can be switched on in the File Manager and is offered to apps as a virtual microphone. New: a notice when the browser delivers only silence.
- **Mic test app** `Mic-Test-1.0-aarch64.AppImage` in the `AppCatalogue` folder.
- The File Manager service refuses requests that arrive under a made-up host name.

SHA-256 of the release files:

| File | SHA-256 |
|---|---|
| `FlipperEmulator 12.1.exe` | `7CC95BB602FDD813E755380580EF59452EFB1A34BF348D6C38BD7903881C432D` |
| `FlipperEmulator 12.1.bat` | `3E6A5DF783EA27AE7EDE834C22DCE5099ECEC83B039D595B0DAC4C144A8D8031` |

`FlipperEmulator 12.1.exe` and `FlipperEmulator 12.1.bat` were the files of the 12.1 release; they are kept in the `DevBuilds` folder.

---

## Version 11.5 (previous release)

Version **11.5** makes it clear whether a failure is a bug, a problem of your PC, or a temporary problem outside of Flipper Emulator. It includes everything from 11.4:

- **Every failure gets a cause:** downloads, the update check, the update installation, the Flipper Zero downloads and the setup steps are sorted into *temporary problem outside of the program* (server error, timeout), *server not reachable*, *secure connection interrupted*, *download damaged*, *caused by this PC* (disk space, port, permissions, virtualization), *not temporary* (file gone, installation incomplete) and *unclear*. The activity log shows a line "WHAT THIS MEANS" and the error window opens with the same verdict, a matching icon and what to do next. See [Troubleshooting](#is-it-a-bug-my-pc-or-a-temporary-problem).
- **Update check with retries:** if GitHub answers with a temporary error such as "504 Gateway Time-out", the check tries up to five times with growing pauses and then says plainly that GitHub is the problem. A repository without any published release is reported as "no release yet" and not as an error.
- **Update installation with retries:** the download of the new version is retried up to four times; a damaged or incomplete file is recognized and thrown away.
- **No pointless waiting:** if the file is gone (404), the disk is full or the secure connection is blocked, the helper stops retrying at once, because waiting cannot help.
- **Flipper Zero downloads** (firmware, Python components) are retried and explained in the same way.

SHA-256 of the release files:

| File | SHA-256 |
|---|---|
| `FlipperEmulator 11.5.exe` | `5E2E7A2FCDA3F0C5DC66C91329B585184200A95B8B21E2724D92202CC8DEC2F8` |
| `FlipperEmulator 11.5.bat` | `57029FDC630606E22FFACC8112CAFEB0F107958EDC95AFEDFF50330F492D7424` |

`FlipperEmulator 11.5.exe` and `FlipperEmulator 11.5.bat` are the files of the release on the [Releases page](https://github.com/wasabicover258/Flipper-Emulator/releases).

---

## Version 11.4 (previous release)

Version **11.4** makes the first setup more robust against temporary server problems and renames one colorway. It includes everything from 11.3:

- **Patient downloads:** if a download server answers with a temporary error (for example "504 Gateway Time-out" from GitHub), the helper now tries up to six times with growing pauses (4, 8, 15, 25 and 40 seconds) instead of giving up after a few seconds, and says so in the activity log.
- **Clear message:** if a download still fails, the window and the log explain that this can be caused by the download server (for example GitHub) being temporarily unavailable, not by your PC or internet connection, and that everything already downloaded is kept.
- **EVA-01:** the colorway formerly called "Eva" is now called **EVA-01** in the window and in the log. Your saved choice is kept.

SHA-256 of the release files:

| File | SHA-256 |
|---|---|
| `FlipperEmulator 11.4.exe` | `1E963EA845D037814F2DD666CE3B8537CBE535A473A7DF9B5B9F46F162702BBE` |
| `FlipperEmulator 11.4.bat` | `C0576491A813A48FF344E57EA4B3B0269B109A2882611B9A51E3BD53870CD948` |

`FlipperEmulator 11.4.exe` and `FlipperEmulator 11.4.bat` are available in `Public Releases` and `DevBuilds`.

---

## Version 11.3 (previous release)

Version **11.3** adds a direct line to the community. It includes everything from 10.6 and the development builds 11.0 to 11.2:

- **Community & Feedback button (11.0, redesigned 11.1):** an orange button with the GitHub logo in the sidebar. It opens a window that explains that you may always write - questions, wishes, ideas, feedback and results you achieved with the emulator - and offers four choices: bug, idea, show what you made, question. Each choice opens a prepared form of the project on GitHub; the program fills in only its own version and the Windows version.
- **Issue forms for the repository (11.0, 11.1):** `bug.yml`, `idea.yml`, `other.yml` and `showcase.yml` with required fields, dropdowns and labels.
- **Window:** the community window follows the dark and light theme of the app, with icons and short descriptions.
- **Notice (11.3):** the window and this README now also say that the project is not affiliated with GitHub.

SHA-256 of the release files:

| File | SHA-256 |
|---|---|
| `FlipperEmulator 11.3.exe` | `C977B7B750527FB98643F13926BE2BA98B486306B42F94A54262FC20A249CCA4` |
| `FlipperEmulator 11.3.bat` | `A7991748F3D9F39A1F9AF087A1AADCF394B48FF283C29B1FFD18832610DA3EC7` |

`FlipperEmulator 11.3.exe` and `FlipperEmulator 11.3.bat` are available in `Public Releases` and `DevBuilds`.

---

## Version 10.6 (previous release)

Version **10.6** turns the helper into a real Windows program and lets you choose the look of the Flipper One. It also includes everything from the development builds 10.0 to 10.5 (none of them was a public release):

- **Real program (10.3):** `FlipperEmulator.exe` with its own icon, installation into the user folder (Start menu, desktop icon, **Apps & features**, no administrator rights), a portable mode and an uninstall command. The `.bat` keeps working as before.
- **Check for updates (10.3, repository set in 10.6):** a button in the window finds the latest release on GitHub and installs it over the program file after several safety checks (see [Program, Start Menu and Updates](#program-start-menu-and-updates)).
- **Colorways (10.0):** choose Stock, Snow, Desert, Eva or Moss for the Flipper One. The choice applies to the FlipCTL preview and to the real Flipper OS.
- **Lossless pictures (10.1):** the colorway pictures keep their full quality, so there is no banding in dark tones.
- **Simpler choice (10.2):** the extra "Default" colorway was removed; **Stock** is the original picture.
- **Complete removal (10.4):** **Uninstall Everything** now also removes the program, its shortcuts and the **Apps & features** entry, and closes the window. Windows' own uninstall entry offers the same.
- **Fix (10.5):** the real Flipper OS could keep showing an old colorway because the browser had saved the device picture. Every colorway now has its own block of local ports, so the browser always loads the right picture.
- **Window:** the new icon is used for the window and the taskbar.

SHA-256 of the release files:

| File | SHA-256 |
|---|---|
| `FlipperEmulator 10.6.exe` | `65076B8C8A8587CAA611CC60262432913F992D3E18539190B00F201F40CC5006` |
| `FlipperEmulator 10.6.bat` | `0C4375E77F3AFC16AB5CBF39B920F57AAD13CC230F58BF4E4FF11DB6CEEEF9BA` |

`FlipperEmulator 10.6.exe` and `FlipperEmulator 10.6.bat` are available in `Public Releases` and `DevBuilds`.

---

## Version 9.1 (previous public release)

Version **9.1** makes the Flipper Zero emulator usable like a real Flipper Zero connected to qFlipper. It also includes everything from the 9.0 development build (9.0 was never a public release):

- **qFlipper-style window:** after **Start** (or **Open Display**) the emulator opens in a window that looks and works like the qFlipper desktop app: live screen and stream view with D-pad, device information, and a file manager. It is a modified, unofficial version of the qFlipper user interface; names, logos and the app icon are replaced and the backend is new (see [License](#license)).
- **SD card file manager:** browse the emulated SD card, **upload** files and folders, **download**, **rename**, **delete** and **create folders**, and make a **Backup** or **Restore** of the whole SD card.
- **Own backend:** the screen is read from the emulator, buttons are sent to it and the SD card image is read and written directly (FAT32), so nothing has to be mounted.
- **Private runtime:** the window runs with a private Python and PySide6, downloaded once (about 100 MB) into the app folder and removed again by **Uninstall Everything**. If it cannot be prepared, the simple display window is used.
- **Firmware version choice (new in 9.1):** the **Version...** button in the launcher selects the Official or Momentum version to emulate. Choose the version of your real Flipper Zero so that your `.fap` apps run; on a newer emulated firmware they stop with *Outdated App*.
- **Fix:** the firmware information in the device page is shown correctly and a long firmware name can no longer push the table out of its frame.
- **Fix:** double-clicking a D-pad button no longer keeps the key pressed. Every click is one press, so two quick clicks go two lines down; holding still scrolls.
- **Fix:** two quick presses of the same key keep a clear gap, so the firmware reads them as two presses.

SHA-256 of `FlipperEmulator 9.1.bat`:

`A2C54FD54E77B90198A0055BC3ED08B55579194EF02F2EF42F29DC47816C9BD5`

`FlipperEmulator 9.1.bat` is available in `Public Releases` and `DevBuilds`.

---

## Version 8.0 (previous public release)

Version **8.0** redesigns the app window and adds a complete removal:

- **New name in the window:** "Flipper Emulator 8.0", because both the Flipper One and the Flipper Zero can now be emulated.
- **Device slider:** top left, with the Flipper One picture on the left and the Flipper Zero picture on the right (both embedded in the file, no extra files needed). Only the elements of the selected device are shown.
- **Dark and light theme:** the Flipper One side is dark grey and orange, the Flipper Zero side is white and orange. The window fades smoothly between them.
- **Flipper One page:** *Real Flipper OS* comes first, with a checkbox to open the File Manager together with the OS. Next to it are *FlipCTL Preview* and *Power Meter Demo*, followed by the Manage and Maintenance rows. The status card and the activity log are unchanged.
- **Flipper Zero page:** a launcher with an installed/not installed badge, **Install / Reinstall Emulator**, a firmware selector (Official, Momentum, Custom file), a **Start / Stop** button, **Open Display**, **Reset Flash** and **Exit App**.
- **Uninstall Everything:** one button on both pages that removes everything the helper installed (QEMU, the Flipper Zero emulator, firmwares, files and temporary data) and frees all of the disk space. Confirmed by typing `DELETE`.
- **Standalone Zero install:** the Flipper Zero emulator no longer needs the Flipper One setup first; the private Linux environment is created automatically.
- **Honest results:** starting or installing the Zero emulator now reports a failure as a failure.
- **Fixes:** the Cancel button works during long operations.

The data folder is still `%LOCALAPPDATA%\FlipperOneDemo`, so existing installations are recognised.

SHA-256 of `FlipperEmulator 8.0.bat`:

`8B12237F7FF54128133118ADE965BE420DD1F5109BFEF762A0595A50395830C7`

`FlipperEmulator 8.0.bat` is available in `Public Releases` and `DevBuilds`.

---

## Version 7.11 (previous public release)

Version **7.11** is a previous public release. It keeps everything from 6.6 and fixes the input timing of the Flipper Zero emulator:

- **Real-time Zero emulation:** the emulated firmware's clock now matches real time (measured ratio 1.00 over minutes, previously up to 7x too fast). Normal clicks are short presses, held keys are long presses, with the same ~300 ms threshold as the real Flipper Zero.
- **Emulator patch:** the helper applies a small, repeatable patch to the Renode emulator before each start. It makes the firmware use plain light sleep and connects and resets the idle timer correctly. The firmware itself is untouched, and the patch can run repeatedly without harm.
- **Reworked display window:** buttons are sent on key/mouse down and released as soon as you let go (50 ms minimum), key auto-repeat is ignored, and frame loading runs on a separate thread so it can no longer delay your input. Buttons are released if the window loses focus.
- **Removed:** the old speed workarounds from earlier development builds.

SHA-256 of `FlipperEmulator 7.11.bat`:

`235CB108BB25AEFD7F058168F51492C838ED36A9CE239C9EFD6481634680C0B5`

`FlipperEmulator 7.11.bat` is available in `Public Releases` and `DevBuilds`.

---
## Version 6.6 (previous public release)

Version **6.6** is a previous public release and is included in `Public Releases` and `DevBuilds`. It keeps every feature of 5.3 (persistent console menu, option 3 that opens the OS and File Manager without restarting a running OS, option 2 reuse, factory reset, app shelf, native test bundle) and adds a **Windows app** on top:

- **Graphical interface:** double-clicking the helper opens a WinForms window with a sidebar status card, nine action cards (Preview, Real Flipper OS, OS + File Manager, Stop, Uninstall, Reinstall, Show Server Log, Reset, Exit), a live activity log, a progress bar and typed confirmations (`YES` / case-sensitive `RESET`).
- **No console window:** the app starts hidden; long operations run in a background child process and report into the activity log.
- **Progress feedback:** each of the three start actions shows an approximate progress bar that fills while the operation runs, so long downloads and QEMU boots are visualised.
- **Corporate identity:** orange / grey / black colour scheme inspired by Flipper Devices (no logos).
- **Option 3 fixed:** when the Flipper OS is already running, the app reopens the OS tab instead of opening a duplicate File Manager tab; the File Manager address is shown without duplicating it.
- **Same command line:** all existing arguments (`start`, `real`, `files`, `stop`, `backup`, `log`, `uninstall`, `reinstall`, `reset`, `install`, `qemu`, `resume`) keep working; the console menu remains available via `menu`.
- **Everything from 5.3 remains:** persistent menu, option 3 reuse, option 2 reuse, factory reset, app shelf, native **Native Hello** test bundle.

SHA-256 of `FlipperEmulator 6.6.bat`:

`D7FC7CA9564896E781320C5AAAF304BDFB933E68EC24B4AD68DD5DA05FBCE59D`

`FlipperEmulator 6.6.bat` is available in `Public Releases` and `DevBuilds`.

---
## Version 5.3 (previous public release)

Version **5.3** is the current public release and is included in `Public Releases` and `DevBuilds`. It keeps the persistent menu, the app shelf and the native test app from 5.2 and adds a complete factory reset for the real Flipper OS:

- **Factory reset in the menu:** option **8** asks you to type `RESET`, then stops QEMU and the File Manager, deletes the real OS image (all apps, settings and files inside it) and the PC file backup. The Windows helper, its downloads and the FlipCTL preview are kept.
- **Fresh Flipper on the next start:** the next option 2 or 3 creates a new Flipper from the stock image. If the compressed stock image is no longer cached, the helper downloads it again, so the next start can take a few minutes.
- **Exit is now option 9:** because option 8 is the reset, the menu numbering changed. Actions 1-8 return to the menu; 9 closes it. A running preview or real OS keeps running in the background after 9.
- **Same command line:** `FlipperEmulator 5.3.bat reset` performs the same factory reset and asks for `RESET` before deleting anything.
- **Everything from 5.2 remains:** persistent menu, option 3 that opens the OS and File Manager without restarting a running OS, option 2 reuse, and the native **Native Hello** test bundle.

Verified before hand-off:

- the reset was tested with the real installation: the OS image and the PC file backup were deleted, the menu stayed usable, and **9 Exit** closed it
- the demo image and its backup were restored afterwards; the restored image boots with shelf version 5.3, keeps **Native Hello**, and `btrfs check --readonly` reports no errors
- the reset also passed in an isolated sandbox, so it does not depend on the current image

SHA-256 of `FlipperEmulator 5.3.bat`:

```
BEA373DB1B4AE2A8D24E8C1BEDE9399F8F99ABB4922BEADEEF1CA49ABF90F408
```

SHA-256 of `TestApps\native-hello-aarch64.fap.AppImage` (unchanged):

```
65AEDF3F93F67885B8C75ED4790D482ED391ADB8DC1378AA071F52047A36218F
```

The `Public Releases` folder contains:

- `FlipperEmulator 5.3.bat` - current public release
- `FlipperEmulator 4.1.bat` - previous public release
- `FlipperEmulator 3.0.bat` - public test build
- `FlipperEmulator 2.3.bat` - previous stable release
- `FlipperEmulator 1.0.bat` - legacy release

`FlipperEmulator 5.0.bat`, `FlipperEmulator 5.1.bat` and `FlipperEmulator 5.2.bat` are available only in `DevBuilds`. The 5.3 source is kept in both folders.

---

## Version 5.2 (previous development build)

Version **5.2** is a development build in `DevBuilds`; it is not part of `Public Releases`. It keeps the unofficial app shelf from 5.1 and makes the helper usable as one persistent console:

- **Persistent menu:** after every action except **8 Exit**, the menu returns. You can stop everything with **4** and then start another mode without running the `.bat` again. The console stays open until you choose **8**.
- **Option 3 is now "Flipper OS + File Manager":** it starts the Flipper OS if it is not running, starts the File Manager, and opens both in two browser tabs. If the OS is already running, it is reused and only the File Manager tab is added - QEMU is not restarted.
- **Option 2 reuses a running OS:** starting the real OS again while it is already running no longer restarts it.
- **No more "press S" prompt:** options 1, 2 and 3 start what is needed and return to the menu. Use **4 Stop everything** or the `stop` argument instead.
- **Native test app:** `TestApps\native-hello-aarch64.fap.AppImage` is a real standalone AppImage, not a browser page. It is an SDL2 Wayland program with a statically linked ARM64 CLI helper started from the same bundle. Installed through the shelf, it appears as **Native Hello** under **Apps** and draws its own screen on the emulated panel.
- **All 5.1 shelf features remain:** install, reinstall and remove from the File Manager, format checks, the Installed badge, PC backup and restore.

Verified before hand-off:

- Native Hello built, installed through the File Manager shelf, started from the App Manager, and rendered in the emulator: `HELLO WORLD`, `A REAL STANDALONE APPIMAGE`, `THIS IS NOT A BROWSER PAGE` and the CLI output `NATIVE AARCH64 PROCESS OK`
- option 4 stopped everything and the menu stayed usable; option 3 then started the OS and File Manager again
- option 3 with a running OS added only the File Manager tab and did not restart QEMU (same PID and start time)
- **8 Exit** closes the menu and leaves a running OS in the background
- clean boot with shelf version 5.2; `btrfs check --readonly` reports no errors

SHA-256 of `FlipperEmulator 5.2.bat`:

```
605A30AA344D7196AE909194C89896E80409B694F073F9AA55745707A3EB6D34
```

SHA-256 of `TestApps\native-hello-aarch64.fap.AppImage`:

```
65AEDF3F93F67885B8C75ED4790D482ED391ADB8DC1378AA071F52047A36218F
```

`FlipperEmulator 5.2.bat` remains available in `DevBuilds`; 5.3 is the current public release.

---

## Version 5.1 (previous development build)

Version **5.1** is a development build in `DevBuilds`; it is not part of `Public Releases`. It turns the File Manager into an unofficial app shelf, so your own Flipper app bundles can be installed and launched like the preinstalled apps:

- **Install from the File Manager**: upload a `.AppImage`, choose **Install**, and the bundle is copied to `/home/user/Apps`. It then appears in Flipper OS under **Apps**.
- **Installed badge and controls**: the File Manager marks installed bundles and offers **Reinstall** and **Remove**. The copy in `/home/user/Files` is kept as the store copy.
- **Format check before installing**: the shelf verifies the ELF header, type-2 AppImage magic and ARM64 machine type, then copies atomically and marks the bundle executable. Wrong-architecture, type-1 and non-AppImage files are rejected with a clear message.
- **Trust banner in the page**: the shelf explains that only trusted Flipper bundles work and that a stock AppImage without `app.toml` is ignored by Flipper OS.
- **App folder prepared in the image**: `/home/user/Apps` is created with mode `0775`, owned by the guest user, and the shelf service runs as `user`.
- **All 5.0 File Manager features remain**: upload, download, folders, rename, delete, Unicode names, drag-and-drop, PC backup and restore.
- **Updated in place**: starting 5.1 patches an existing image without losing installed apps or files. The one-time shelf update is skipped on later starts.

Verified before hand-off:

- install through the File Manager UI and through the local API, including the **Installed** badge and toast
- installed bundle is `0755`; `/home/user/Apps` is `0775`
- the new app appeared as a second **Browser** in the in-OS **Apps** list and started successfully
- **Reinstall** replaces the bundle; **Remove** deletes only the installed copy
- traversal, non-AppImage, type-1, wrong-architecture and non-ELF files are rejected
- existing Browser and Doom apps stayed untouched; the test app and its data were removed afterwards
- `btrfs check --readonly` reports no errors after the tests

SHA-256 of `FlipperEmulator 5.1.bat`:

```
B6A36B79B30B3F4BA993F82DA333A25269A67723108F78733EFFE74D7DE939B4
```

`FlipperEmulator 5.1.bat` remains available in `DevBuilds`; 5.3 is the current public release.

---

## Version 5.0 (development build)

Version **5.0** is a development build in `DevBuilds`; it was removed from `Public Releases`. It keeps both modes of 4.1 and adds a built-in File Manager, so your own files can be imported and tested without SSH, SCP or any manual Linux setup:

- **File Manager as menu option 3**, usable while the real Flipper OS from option 2 is running. No second virtual machine, no restart, same QEMU session.
- **Upload, download, folders, rename and delete** through a small local web page at `http://127.0.0.1:8898/`, with drag-and-drop, Unicode names, progress display and custom in-page dialogs.
- **Guest service** `flipper-files-shelf.service` runs as the unprivileged guest user `user` and writes to `/home/user/Files`. It starts automatically on every boot and needs only the Python standard library that is already in the image.
- **Automatic PC backup** in `%LOCALAPPDATA%\FlipperOneDemoFiles`, refreshed at every real-OS start and before an uninstall.
- **Automatic restore** after a reinstall or a fresh image, including subfolders, empty folders, Unicode names and regular file permissions.
- **Uninstall keeps your files**; the PC backup folder is not removed. Reinstall puts them back.
- **Direct App Manager link** from the File Manager page, so uploaded files can be tested immediately.
- **Updated menu and shortcuts**: File Manager, real OS, preview, PC backup and stop are all one click away.
- **Updated from 4.1 without losing apps or files**: the File Manager is added to the existing image on the next real-OS start. The older 4.1, 3.0, 2.3 and 1.0 releases remain unchanged.

Version 5.0 does not include the app shelf; use 5.3 for installing your own bundles.

SHA-256 of `FlipperEmulator 5.0.bat`:

```
61E2D4789C4006D33DD845A23B606C0BC510D0DFDDD4163221B446E5C377F45B
```

The `DevBuilds` folder keeps every build, including the 5.3, 5.2, 5.1 and 5.0 sources and the previous 4.1, 4.0 and 3.0 test builds. Older files are not modified by the helper.

---

## Version 4.1 (previous public release)

Version **4.1** was the previous public release. It kept both modes and all features of 4.0, with a safer and clearer one-time network setup:

- fully automatic internet access in the real Flipper OS through QEMU user-mode networking (NAT)
- the network profile is written atomically, so closing the window during the one-time setup cannot leave a half-written profile
- a clearer first-start message: the network step takes about 10 seconds and the console window must stay open until it finishes
- the installed copy now records the helper version in `installed.flag` while keeping the original installation date
- no changes to the preview, the app launcher or the QEMU/host networking setup

Version 4.1 remains available in `Public Releases` and `DevBuilds`.

SHA-256 of `FlipperEmulator 4.1.bat`:

```
E4588F88E8E04F65AC901D47E8903D87366EE358FB8E98F4DD7D8B1F8D89F0C1
```

---

## Version 4.0 (previous test build)

Version **4.0** was the test build that introduced fully automatic internet access to the real Flipper OS:

- QEMU user-mode networking (NAT) with a virtio adapter and a fixed MAC address
- automatic DHCP on every boot through a persistent `systemd-networkd` profile
- host reachable at `10.0.2.2`, DNS at `10.0.2.3`, internet through the Windows host
- the profile is written into the image once, idempotently, and matches only `virtio_net`, so real hardware is unaffected
- if the profile cannot be written, the image's built-in DHCP fallback keeps working

The network mechanism in 4.0 is unchanged in 4.1, 5.0, 5.1, 5.2 and 5.3. Version 4.0 remains available as a development test build:

- `DevBuilds\FlipperEmulator 4.0.bat`

---

## Version 3.0 (test build)

Version **3.0** is a public test build. It is based on 2.3 and makes installed apps work in the real Flipper OS mode. It includes:

- installed apps can be started from the Apps page or the in-OS App Manager
- Doom starts and renders on the emulated panel
- a software SDL renderer for hosted apps, because QEMU has no GPU
- a runtime-directory workaround for the missing logind seat in QEMU

The workaround sets `XDG_RUNTIME_DIR` and the SDL renderer through the kernel command line. It does not modify the Flipper OS image, so the image stays compatible with the normal installer and with 2.3.

Release files:

- `Public Releases\FlipperEmulator 3.0.bat`
- `DevBuilds\FlipperEmulator 3.0.bat`

---

## Version 2.3 (previous stable release)

Version **2.3** is an earlier stable release. It includes:

- the stable FlipCTL preview and the experimental real Flipper OS mode
- automatic WSL setup with one-time resume after a required restart
- automatic portable QEMU setup without administrator rights
- complete uninstall and fully automatic reinstall
- automatic restoration of the real-OS mode after a reinstall if it was used before
- refreshed installed copy and Start menu shortcuts when starting either mode

Version 2.3 also fixes the reinstall failure when the helper is started from its installed copy, and the menu no longer loops when console input is closed.

Release files:

- `Public Releases\FlipperEmulator 2.3.bat`
- `DevBuilds\FlipperEmulator 2.3.bat`

Version 1.0 remains available in `Public Releases` and `DevBuilds` as a legacy release.

---

## Contributing

Bug reports, ideas and pull requests are welcome. If you want to contribute:

1. Fork the repository
2. Create a feature branch
3. Commit your changes
4. Open a pull request

---

## License

From version 9.0 on, the helper contains the modified user interface of [qFlipper](https://github.com/flipperdevices/qFlipper) (Copyright Flipper Devices Inc. and contributors, **GPL-3.0**). Therefore the helper script is released under the **GNU General Public License, version 3 (GPL-3.0)**; the new backend of the window (`flipemu.py`, `flipfs.py`) is GPL-3.0-or-later. The license text and a notice with the changes are written to `%LOCALAPPDATA%\FlipperOneDemo\zero-ui` together with the sources of the window (`ui-source.zip`) at the first start of the Flipper Zero window; the `.bat` itself is plain text and contains all of it.

This license covers the helper script in this repository. All downloaded software (Renode, the emulator project, firmwares, Python, PySide6/Qt and so on) remains under the licenses of its respective authors. "Flipper", "Flipper Zero" and "qFlipper" are names or trademarks of their owners, and "GitHub" and the GitHub logo are trademarks of GitHub, Inc.; the project is unofficial and not affiliated with them. The fonts of the window come from the qFlipper repository and keep their own licenses.

---

<sub>Flipper One, Flipper Devices and GitHub are trademarks of their respective owners. This project is not affiliated with them.</sub>
