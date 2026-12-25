# Security Policy

Flipper Emulator is an unofficial community project. It sets up emulators and downloads large third-party components, so it is written to keep the PC it runs on safe. This file describes what is protected, what is not, and how to report a problem.

## Supported versions

| Version | Security fixes |
|---|---|
| 18.2 (development build) and newer | yes |
| 18.1 (development build) | yes |
| 18.0 (development build) | yes |
| 17.2 | yes |
| 17.1 (development build) | yes (Bluetooth only with a USB stick) |
| 17.0 (development build) | no - can leave Windows without Bluetooth, update to 17.2 |
| 16.9 (development build) | no - can leave Windows without Bluetooth, update to 17.2 |
| 16.8 (development build) | no, update to 17.2 |
| 16.7 (development build) | no - can leave Windows without Bluetooth, update to 17.2 |
| 16.6 (development build) | no, update to 17.2 |
| 16.5 (development build) | no, update to 17.2 |
| 16.4 (development build) | no, update to 17.2 |
| 16.3 (development build) | no, update to 17.2 |
| 16.2 (development build) | yes |
| 16.1 (development build) | yes |
| 16.0 (development build) | yes |
| 15.1 (development build) | yes |
| 15.0 (development build) | yes, but the first installation fails with Flipper OS images from 18 December 2026 on - please update |
| 14.5 (development build) | yes |
| 14.4 (development build) | yes, but on Windows QEMU (for the real Flipper OS) cannot be downloaded any more - please update |
| 14.1 to 14.3 (development builds) | yes, but the Flipper OS images since build 2519 (11 December 2026) do not start there - please update |
| 14.0, 13.8 (development builds) | no - the Windows files do not start, please use 14.1 |
| 13.7 and older | no - please update |

## Reporting a vulnerability

Please **do not open a public issue** for a security problem. Use GitHub's private reporting instead: **Security > Report a vulnerability** in this repository (Private vulnerability reporting). If that is not available, open an issue that only says "security contact please" without details.

Please include the version, Windows, Linux (distribution, x86_64 / ARM64) or macOS (version, Apple silicon / Intel), the steps to reproduce and what an attacker would gain. You get an answer as soon as possible; fixes are published as a new version in `DevBuilds` and in the next release.

## Security model (since 13.8)

What the program protects against:

| Threat | Protection |
|---|---|
| Web pages in your browser that talk to the local services in the background (CSRF, DNS rebinding, cross-site WebSocket) | File Manager: every change needs a secret that only the File Manager page carries (`X-Flipper-Token`), JSON requests must be `application/json`, a foreign `Origin` / `Sec-Fetch-Site` is refused, no CORS, only local `Host` names. FlipCTL preview: a guard (`node --require`) forces `127.0.0.1`, refuses foreign `Host`, foreign `Origin` and cross-site requests (also WebSockets). |
| Other computers in the network | Every service listens on `127.0.0.1` only. The Flipper Zero emulator (Renode) used to open its monitor (which can run Python) and console on all interfaces; a small preload library (`flipper-localhost.so`, source `flipper-localhost.c`) now binds them to `127.0.0.1`. |
| Programs inside the emulated Flipper One (for example an app you installed) | They can reach `127.0.0.1` of the PC through QEMU's `10.0.2.2`. The Renode monitor and console therefore also need a secret per emulator start (`FLIPPER-AUTH`); everything else is disconnected. |
| Malicious files in the Flipper OS (HTML, SVG, scripts) | The File Manager never shows them as active pages: only harmless types are shown inline, everything is sent with `nosniff` and a sandboxing Content-Security-Policy. The page itself has a strict CSP with a nonce and cannot be framed. |
| Damaged or replaced downloads | See the table below. A download that fails its check is deleted and not used. |
| Terminal (SSH into the emulated Flipper OS, since 15.0) | The SSH port of the guest is forwarded to `127.0.0.1` only (8960-8969), never to the network. The program logs in with its own Ed25519 key (no password stored anywhere); the host key of each image is remembered in its own `ssh_known_hosts` file (accepted on the first connection, checked afterwards, deleted together with the image). The key is added to `/home/user/.ssh/authorized_keys` inside the image: the public key is checked against a strict pattern, links inside the image (`.ssh`, `authorized_keys`) are refused, other keys are kept. The guest's built-in account `user` / `user` is from Flipper OS and also works locally. |
| Wi-Fi of the PC in the emulator (since 16.0) | The PC's Wi-Fi name and (Windows/Linux, if the system gives it out) password are read only to set up the virtual network inside the user's own Flipper OS image. The password is stored there only as the derived WPA key in a root-only file (`/usr/local/lib/flipper-one-demo/wifi/ap.conf`, mode 0600); on the PC it exists only for the moment of writing (temporary file, deleted right away). The access point lives in a separate network namespace inside the emulator and can not reach the real Wi-Fi. Writing into the image refuses links that leave it. Turn it off with `wifi off`. |
| PC Bluetooth adapter over USB/IP (Windows, since 16.1, opt-in) | Only after the user chooses a device in the `bluetooth` dialog. usbipd-win (installed with `winget`, which checks the package hash) shares only that device; the emulated Flipper attaches it through QEMU's user network at `10.0.2.2:3240`. While shared, usbipd-win listens on port 3240 of the PC (depending on the Windows firewall also reachable from the local network); `bluetooth off` unshares it. The bus id written into the image is checked against a strict pattern. |
| Hardware tab switches (since 16.2) | The File Manager (user `user`, token-protected like every change) writes one line `<wifi|sound|bt|net> <on|off>` to `~/.local/state/flipper-emulator/hw-request`. A root service of the emulator (only on the QEMU `virt` machine) reads at most 64 bytes, accepts only that exact pattern (links are ignored) and switches; nothing from the request is executed or echoed. |
| Bluetooth "Set up" button (since 16.4, Windows) | The tab only sets a flag in the File Manager (token-protected). The app window on the PC asks `GET /api/hw/pc` on `127.0.0.1` for this flag; it never runs anything the page sends. It then runs the same steps as `FlipperEmulator.exe bluetooth` (winget package `dorssel.usbipd-win`, `usbipd bind` with a Windows administrator prompt) and answers with the token of the page (`POST /api/hw/pc-bt`). The File Manager accepts only a USB bus id matching `^[0-9]{1,3}-[0-9]{1,3}(\.[0-9]{1,3}){0,5}$` and passes it on as `btid <busid>`; the root service checks the same pattern again. |
| Flipper window: screen, keys and touchpad (since 18.0) | The File Manager service passes flipctl's screen stream through (`GET /api/flip/stream`, read-only, same rules as every other File Manager address: local host names only, no requests from other web sites) and forwards key events (`POST /api/flip/input`) only for the 13 keys of the Flipper One, with the page's secret. Touchpad positions (`POST /api/touch`, with the secret) are checked as three numbers each and sent to the touchpad service through `/run/flipper-emulator/touchpad.sock` (directory `root:user 0750`, socket `0660`). The touchpad service (root, inside the emulated Flipper OS only) creates one uinput device named `Flipper One Touchpad` and reads nothing but `x y pressure` lines; anything else is ignored. On Windows the window is an Edge/Chrome app window with its own profile under `%LOCALAPPDATA%\FlipperOneDemo\app-window`, opened only for `http://127.0.0.1:<port>/` addresses. |
| Official app catalogue in the Apps tab (since 18.1) | The File Manager service forwards only to flipctl's own app manager inside the emulated Flipper OS (`127.0.0.1:8899`): the list (`GET`), app icons (PNG only), the names of `.part` files under `~/Apps` with their size (progress), and install / remove / run with one catalogue path or app key (at most 300 characters, no control characters), each change only with the page's secret. flipctl downloads from the catalogue of Flipper Devices and checks every file against its SHA-256 before it is installed, and refuses catalogue paths outside `~/Apps`. |
| App YouTube (since 17.0, AppCatalogue) | Runs as user `user` like every Flipper app, with no rights of its own. It starts the Python 3 of Flipper OS with its own copy of yt-dlp 2026.12.12 (no shell; requests are JSON lines over a pipe) and, only if YouTube needs it, the QuickJS-ng 0.18.0 inside the app to run yt-dlp's own solver script on YouTube's player JavaScript (QuickJS itself opens no network connections). It only connects to YouTube (`www.youtube.com`, `i.ytimg.com`, `*.googlevideo.com`), over IPv4, and writes only to `~/.cache/flipper-youtube` (pictures, at most 800, and the video being played, deleted afterwards). No account, no login, no cookies are used or stored. |
| Apps MP4 Player and Bluetooth (since 16.5, AppCatalogue) | Run as user `user` like every Flipper app, with no rights of their own. MP4 Player only reads files and plays them (FFmpeg decoders only, no network). Bluetooth runs the BlueZ tool `bluetoothctl` of Flipper OS directly (no shell); a device address from BlueZ is only passed on after it is checked to have the form `XX:XX:XX:XX:XX:XX`. Sources and build scripts are in `AppCatalogue-Quellen`. |
| Save diagnostics (since 16.6) | The Hardware tab (token-protected) writes the single word `diag` into the request file; the root service of the emulator then writes a text file with system state and service logs of the emulated Flipper into `/home/user/Files` (owned by `user`). It contains no passwords, but the saved Wi-Fi network name of the PC and local addresses: look at it before sharing it. Before each start on Windows, the emulator checks its usbipd share (`usbipd list`, `detach`, and `bind` or starting the usbipd service with a Windows administrator prompt). |
| Bluetooth hand-over (since 16.7, Windows; 17.2) | Only a click of the user in the Hardware tab (or the Start menu) starts it; the page only sets a flag that the app window on the PC reads. One elevated PowerShell (Windows prompt) runs a fixed script passed inline with `-EncodedCommand` (no script file that another program could change); the only values put into it are the mode (`take`/`give`), a USB bus id checked against `^[0-9]{1,3}-[0-9]{1,3}(\.[0-9]{1,3}){0,5}$`, a device id checked against `^USB\\VID_[0-9A-Fa-f]{4}&PID_[0-9A-Fa-f]{4}\\[A-Za-z0-9&_.-]{1,80}$` and the path of its result file. `take` installs usbipd-win with winget if missing (package `dorssel.usbipd-win`) and runs `usbipd bind --force`; `give` runs `usbipd unbind`, then checks the device in the device manager and restarts it once (`pnputil /restart-device`). Since 17.2 the adapter is only given back after the Flipper has released it (token-protected `POST /api/hw/pc-btrelease` to the File Manager: BlueZ off, USB/IP detach; then usbipd must show it free), so Windows can start it again. Whether something is handed over is read from usbipd and the device manager, not from a file. Undo by hand: `usbipd unbind --all` as administrator. |
| Ready-made emulator drivers (since 16.8) | The kernel modules `mac80211_hwsim.ko` and `virtio_snd.ko` are loaded as root into the emulated Flipper OS only (never into the PC). The emulator downloads them from this repository (`drivers/<kernel release>/`, built from github.com/flipperdevices/flipper-linux-kernel at the image's commit with `tools/emulator-drivers/build.sh` and the image's configuration) and uses them only if every file matches `SHA256SUMS` next to it and carries the image's exact kernel release (vermagic); otherwise it builds them itself as before. You can rebuild them with `tools/emulator-drivers/update.sh` and compare. Since 18.2 Windows downloads them itself (`raw.githubusercontent.com`, mirror `cdn.jsdelivr.net` of the same repository) with the same two checks, into a temporary folder that is deleted afterwards; a file is only moved into place after both checks passed. A new install reads `drivers/index.json` (which Flipper OS build has which kernel here) only to choose the order in which builds are tried; the image itself is still checked against the SHA-256 published by Flipper Devices. |
| Simulated hardware (since 18.3) | A service of the emulator (`flipper-demo-sim`, root, only in the emulated Flipper OS; it refuses to run outside QEMU's `virt` machine, and so does its kernel module `flipper_emu.ko`) simulates the battery and charger, the cables and the Wi-Fi networks around the Flipper. The page talks to it only through the token-protected File Manager (`/api/sim/status`, `POST /api/sim/cmd`); the File Manager passes on only the commands it knows (`level`, `speed`, `usbc`, `gpio5v`, `eth0`, `eth1`, `nets`, `laptop_run`), at most 6000 bytes, over a socket that only root and the Flipper's user can open (`/run/flipper-emulator/sim.sock`, 0660, folder 0750). Every value is checked again by the service (names at most 32 bytes, passwords empty or 8-63 printable characters, at most 4 networks, fixed lists for everything else). `flipper_emu.ko` and `veth.ko` come from `drivers/<kernel release>/` with the same two checks as the other drivers (SHA-256 from `SHA256SUMS`, exact kernel release); without them only the battery and the laptop are missing. |
| Laptop on ETH1 (since 18.3) | *Run* in the Hardware tab runs the typed command as root **inside the simulated laptop**: a separate network namespace (`flipdemo-laptop`) of the emulated Flipper OS, with `/bin/bash -c`, at most 25 seconds and 64 KB of output, one command at a time. It is not a sandbox against Flipper OS (same file system); it is root inside the emulator, never on the PC, and only reachable with the File Manager's token like the Terminal. The laptop's network goes through the Flipper's ETH1 (NetworkManager *shared*, or a small dnsmasq if that fails) and out through the emulator's NAT. |
| Wi-Fi networks around the Flipper (since 18.3) | Up to four access points with the names and passwords set in the Hardware tab, on simulated radios inside a separate network namespace of the emulated Flipper (`flipdemo-wifi`); they reach the internet only through the emulator's NAT. The passwords are stored in plain text in the emulated Flipper OS (`/var/lib/flipper-demo-hw/sim.json`, root only since 18.4) and shown in the Hardware tab, because they are test networks; do not use real passwords there. Since 18.4 there are none unless they are added in the Hardware tab. |
| YouTube app self-update (1.1) | When a video cannot be played, the app checks the newest release of `yt-dlp/yt-dlp-nightly-builds` on GitHub (once a day at most in the background) and downloads `yt-dlp.zip` only if its SHA-256 matches `SHA2-256SUMS` of the same release; the file stays in the app's cache of the Flipper's user (`~/.cache/flipper-youtube`), never runs as root, and is ignored (back to the version inside the app) if it does not load. |
| Self-update | Only release files of this repository (`github.com/<repo>/releases/download/...`), and only with the SHA-256 that GitHub publishes for the file. Without a published checksum the update is refused. |
| Linux administrator helper | See below. |

### Download verification

| Component | Check |
|---|---|
| Ubuntu WSL base system (Windows) | SHA-256 from `SHA256SUMS` next to the file on `cloud-images.ubuntu.com` (fail-closed) |
| Node.js (Windows and Linux) | SHA-256 from `SHASUMS256.txt` on `nodejs.org` (fail-closed; otherwise the system package is used) |
| zstd for Windows | fixed SHA-256 |
| 7-Zip MSI | fixed SHA-256 |
| QEMU for Windows | SHA-512 file that the mirror publishes next to the installer (`qemu-w64-setup-<date>.sha512`; fail-closed since 13.8) and a valid Windows signature if the installer is signed |
| Python (Flipper Zero window, Windows) | SHA-256 from `windows-<version>.json` on `python.org`, plus a valid Python Software Foundation signature on `python.exe`, `pythonw.exe` and `python3xx.dll` |
| PySide6 / shiboken6 (Windows) | fixed SHA-256 of the exact files and the SHA-256 PyPI publishes |
| PySide6, shiboken6, heatshrink2, pip (Linux) | `pip --require-hashes` with fixed versions and checksums, wheels only for Qt |
| Visual C++ runtime | valid Microsoft signature before it is started |
| Flipper Zero emulator source | fixed Git commit (`6b2443fc0065f102ea3045024b1d5e65f4d4c68c`), checked after the download |
| Flipper Zero firmware | Momentum: `sha256:` digest of the GitHub release asset; official: SHA-256 from `directory.json` of the update server. Without a published checksum the file is used with a warning (it only runs inside the emulator). |
| App store (File Manager) | git blob SHA-1 from the GitHub API or SHA-256 from jsDelivr, checked in the browser before the app is installed |
| Python 3.12 runtime (macOS installer) | python-build-standalone `20261021`, fixed SHA-256 per architecture, checked by the installer before it is unpacked (fail-closed) |
| PySide6 / shiboken6 6.12.0 (macOS installer) | fixed SHA-256 of the exact universal2 wheels from PyPI (fail-closed) |
| Multipass 1.17.0 (macOS) | fixed SHA-256 **and** Apple Developer ID signature of Canonical Group Limited (`X4QN7LTP59`, checked with `pkgutil --check-signature`) before macOS installs it |
| FlipCTL preview (since 15.1, only if the Flipper OS image no longer contains it) | GitHub archive of `flipperdevices/rk3576-linux-tests` at the fixed commit `e65a8526dea477131f461cc83ba81aaf16600eef`; links in it are removed and a SHA-256 over all its files (`5b10b86f...`) must match the value in the program (fail-closed) |
| Kernel source for the simulated Wi-Fi driver (since 16.0) and the sound driver (since 16.1) | `git fetch` of the exact commit from `github.com/flipperdevices/flipper-linux-kernel` (git verifies every object against the commit hash). The commit comes from the kernel version of the image (`-g<commit>`, completed through the GitHub API or, since 18.2, through `git ls-remote` of the kernel repository, and it must start with the same characters) or from the build's `manifest.json`; the source version must match the image's kernel, and the built driver must carry the image's exact `vermagic` |
| Flipper OS image | HTTPS from `dl-linux-images.flipp.dev`; since 14.4 the SHA-256 that Flipper Devices lists for every file in the `manifest.json` of the build (a download that does not match is deleted). Builds without a listed checksum are used with a warning, as before (only the zstd frame checksum). |

Archives are unpacked with path checks (no "zip slip").

### Linux administrator helper

`/usr/local/lib/flipper-emulator/flipper-root` is the only part that runs as root.

- The sudo rule (`/etc/sudoers.d/flipper-emulator-<user>`) lists **exactly** the allowed commands and arguments (`version`, `deps`, `install-preview`, `extract-boot`, `guest-net`, `guest-shelf`, `guest-files Export|Import`, `guest-color [key]`, `guest-ssh`, `wifi-info`, `wifi-deps`, `guest-wifi on|off`, `guest-sound on|off`, `guest-hw on`, `remove-self`); nothing else can be run through it. The helper checks the number and form of the arguments again.
- It only works with the calling user's own image `~/.local/share/FlipperOneDemo/realos/flipper-os.img`. The image is opened once and from then on only used through that open file (a swapped path or a link to a system file is refused). While root works with it, the image belongs to root with mode `0600`; if any other program still has it open or mapped, the helper refuses to start. Afterwards the user gets the file back unchanged (also after a crash: the next start repairs it). Only one helper runs at a time.
- If the image is still open in another program, the helper refuses and names that program (process ID and command). The search for such programs finishes before its hits are checked again (GNU `find` keeps the file open while it searches), and a memory mapping only counts if `/proc/<pid>/map_files` shows the very same file.
- The image is mounted `nosuid,nodev` in a folder only root can enter, links that point out of the image are refused, and everything read from or written to the user's folders is done with the user's own rights.
- **Default ("quick" mode):** the listed commands run without a password, so the app keeps working with one click. **Password mode:** `flipper-emulator --helper-mode password` (or `FLIPPER_HELPER_MODE=password` for the installer) makes sudo ask for the password every time the helper is needed; the app shows a password window. `--helper-mode quick` switches back.

**Remaining risk:** mounting a file system image is done by the Linux kernel. A deliberately broken image could try to attack a bug in the kernel's btrfs code. The helper reduces this (only the user's own image, nobody may change it while it is mounted, exact command list), but it cannot remove it completely. If this matters to you, use password mode: then no root step can happen without your password.

### Windows

- The `.bat` runs its PowerShell part as a script block of itself (no `Invoke-Expression`) with `-ExecutionPolicy RemoteSigned` for that process only. Execution policy is not a security boundary; the content that runs is exactly the file you started.
- The `.exe` is a small launcher that contains the same `.bat`. It is **not code-signed** yet, so SmartScreen may warn. Check the SHA-256 against `SHA256SUMS.txt` in the build folder and the release notes. Signing is planned (SignPath Foundation for open-source projects or Azure Trusted Signing).
- Windows needs administrator rights only to enable WSL and, if missing, to install the Microsoft Visual C++ runtime.

### macOS (since 14.0, experimental)

- `FlipperEmulator-<version>.pkg` is **not signed or notarized** (that needs a paid Apple Developer account). macOS therefore blocks it at the first double-click and you allow it once under *System Settings > Privacy & Security > Open Anyway*. Check the SHA-256 against `SHA256SUMS.txt` first: `shasum -a 256 FlipperEmulator-17.0.pkg`.
- The package contains only the program files (Python code, pictures, fonts, the Linux installer for the virtual machine) and an install script, no Mac programs. The script runs as root during the installation: it downloads Python and Qt for Python with fixed checksums, puts `Flipper Emulator.app` into `/Applications`, a link on the desktop of the logged-in user, and logs every step to `/var/log/flipper-emulator-install.log`. Nothing is installed as a background service.
- The Linux parts run in a private Ubuntu virtual machine ("flipperone") managed by Multipass, the Mac counterpart of WSL. The app talks to it only over SSH with its own key (`~/Library/Application Support/FlipperOneDemo/vm/id_ed25519`, created on the Mac) and forwards the local ports to `127.0.0.1` on the Mac. The virtual machine's network is only reachable from this Mac. Inside it the same Linux version of Flipper Emulator runs with all protections listed above.
- To clean up after an interrupted run, the app stops its own unfinished actions and the administrator helper inside the virtual machine (as the VM's default user `ubuntu`, which has administrator rights there) and may restart the virtual machine once. Nothing on the Mac itself is touched.
- Multipass needs administrator rights once (macOS password dialog) and stays installed after *Uninstall Everything*, like WSL on Windows.

### Known limits

- Software inside the emulators (Flipper OS, firmware, apps from the store or your own) is not reviewed by this project. Apps run inside the emulated Flipper One with the rights of its user and can use its internet connection.
- The FlipCTL preview server (`server.js`) and the Flipper Zero emulator are third-party code. They are protected from the network and from other web sites by the guard and the preload library, not changed.
- The third-party installer of the Flipper Zero emulator (`install.sh` at the fixed commit) installs its own Python packages and .NET SDK from PyPI and Microsoft.

## Recommended checks for contributors

Semgrep (`semgrep --config auto`), CodeQL (JavaScript/Python), ShellCheck for the shell scripts and PSScriptAnalyzer for the PowerShell part.
