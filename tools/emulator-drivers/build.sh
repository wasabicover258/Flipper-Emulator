#!/bin/bash
# Flipper Emulator: builds the drivers the emulator needs for the exact kernel of the
# Flipper OS image: simulated Wi-Fi (mac80211_hwsim, 16.0) and the QEMU sound card
# (virtio_snd, 16.1). The kernel of the image has neither, so they are compiled from
# Flipper Devices' own kernel source at the commit the image was built from (git checks
# every file against that commit), with the image's own kernel configuration. Only the
# two drivers are built, not the kernel. The sound driver goes next to the Wi-Fi driver.
#   $1 = kernel configuration of the image   $2 = kernel release (uname -r of the image)
#   $3 = output file (mac80211_hwsim.ko)      $4 = work folder (deleted afterwards)
#   $5 = optional: manifest.json URL of the Flipper OS build (if the release has no -g<commit>)
#   $6 = optional: file that receives the reason if the build fails (shown in the Hardware tab)
set -Eeuo pipefail
CFG="${1:?config}"; REL="${2:?release}"; OUT="${3:?output}"; WORK="${4:?work folder}"; MAN="${5:-}"; ERRF="${6:-}"
REPO=flipperdevices/flipper-linux-kernel
log()  { echo "==> $*"; }
die()  { echo "XX  $*"; [ -z "$ERRF" ] || printf '%s\n' "$*" > "$ERRF" 2>/dev/null || true; exit 1; }
# any other failure: say where it happened (shown in the File Manager's Hardware tab)
trap 'rc=$?; [ -z "$ERRF" ] || [ -s "$ERRF" ] || printf "The driver build stopped unexpectedly (code %s, line %s).\n" "$rc" "$LINENO" > "$ERRF" 2>/dev/null || true' ERR

printf '%s\n' "$REL" | grep -Eq '^[0-9]+\.[0-9]+[A-Za-z0-9._+-]*$' || die "Unexpected kernel release: $REL"
[ -s "$CFG" ] || die "The kernel configuration of the image is missing."
grep -q '^CONFIG_MAC80211=[ym]$' "$CFG" || die "The kernel of this Flipper OS has no Wi-Fi stack (CONFIG_MAC80211)."
grep -q '^CONFIG_MODULE_SIG_FORCE=y$' "$CFG" && die "The kernel of this Flipper OS only loads signed drivers."

# --- 16.8: ready-made drivers first. The project builds them for each new Flipper OS
# build (same source, same configuration as below) and publishes them with SHA-256 sums;
# with them nothing has to be installed or compiled. Only if there are none for this
# kernel, they are built here.
PREBASE="${FLIP_DRIVERS_URL:-https://raw.githubusercontent.com/wasabicover258/Flipper-Emulator/main/drivers}"
prebuilt() {
  local d t f
  command -v curl >/dev/null 2>&1 && command -v sha256sum >/dev/null 2>&1 || return 1
  d="$(dirname "$OUT")"; t="$(mktemp -d)"
  local C=(curl -fsSL --connect-timeout 15 --max-time 180 --retry 4 --retry-delay 3 --retry-all-errors -H 'User-Agent: FlipperEmulator')
  "${C[@]}" -o "$t/SHA256SUMS" "$PREBASE/$REL/SHA256SUMS" 2>/dev/null || { rm -rf "$t"; return 1; }
  grep -Eq '^[0-9a-f]{64}  mac80211_hwsim\.ko$' "$t/SHA256SUMS" || { rm -rf "$t"; return 1; }
  for f in mac80211_hwsim.ko virtio_snd.ko; do
    grep -Eq "^[0-9a-f]{64}  $f\$" "$t/SHA256SUMS" || continue
    "${C[@]}" -o "$t/$f" "$PREBASE/$REL/$f" 2>/dev/null || { rm -rf "$t"; return 1; }
  done
  (cd "$t" && grep -E '^[0-9a-f]{64}  (mac80211_hwsim|virtio_snd)\.ko$' SHA256SUMS | sha256sum -c --quiet -) || { rm -rf "$t"; return 1; }
  grep -aq "vermagic=$REL " "$t/mac80211_hwsim.ko" || { rm -rf "$t"; return 1; }
  mkdir -p "$d"
  if [ -s "$t/virtio_snd.ko" ] && grep -aq "vermagic=$REL " "$t/virtio_snd.ko"; then
    cp -f "$t/virtio_snd.ko" "$d/virtio_snd.ko.part" && mv -f "$d/virtio_snd.ko.part" "$d/virtio_snd.ko"
  else
    : > "$d/virtio_snd.none"
  fi
  cp -f "$t/mac80211_hwsim.ko" "$OUT.part" && mv -f "$OUT.part" "$OUT"
  rm -rf "$t"
  return 0
}
log "Looking for ready-made emulator drivers for $REL ..."
if prebuilt; then log "Ready-made drivers for $REL downloaded and checked (SHA-256)."; exit 0; fi
if [ "${FLIP_PREBUILT_ONLY:-}" = 1 ]; then log "No ready-made drivers for $REL - they are built on this computer."; exit 3; fi

# --- which commit of the kernel source?
SHA=""
SHORT="$(printf '%s\n' "$REL" | sed -n 's/.*-g\([0-9a-f]\{12,40\}\)\([-+].*\)\{0,1\}$/\1/p')"
if [ -n "$SHORT" ]; then
  log "Kernel $REL: looking up commit $SHORT of the Flipper kernel source"
  SHA="$(curl -fsSL --retry 4 --retry-all-errors --connect-timeout 20 --max-time 60 -H 'Accept: application/vnd.github+json' -H 'User-Agent: FlipperEmulator' \
         "https://api.github.com/repos/$REPO/commits/$SHORT" | python3 -c 'import json,sys; print(json.load(sys.stdin)["sha"])' 2>/dev/null || true)"
fi
if [ -z "$SHA" ] && [ -n "$SHORT" ] && command -v git >/dev/null 2>&1; then
  # 18.2: without the GitHub API (it answers only 60 requests an hour per address): the
  # commit of a Flipper OS build is usually the tip of a branch or a tag of the kernel source
  log "Looking for commit $SHORT among the branches of the Flipper kernel source"
  SHA="$(timeout 180 git ls-remote "https://github.com/$REPO" 2>/dev/null | awk -v s="$SHORT" 'index($1, s) == 1 { print $1; exit }' || true)"
fi
if [ -z "$SHA" ] && [ -n "$MAN" ]; then
  log "Reading the kernel commit from the Flipper OS build manifest"
  SHA="$(curl -fsSL --retry 4 --retry-all-errors --connect-timeout 20 --max-time 60 "$MAN" | python3 -c '
import json, sys, re
def walk(o):
    if isinstance(o, dict):
        text = json.dumps(o)
        if "flipper-linux-kernel" in text and not any(isinstance(v, (dict, list)) and "flipper-linux-kernel" in json.dumps(v) for v in o.values()):
            for v in o.values():
                if isinstance(v, str) and re.fullmatch(r"[0-9a-f]{40}", v):
                    print(v); sys.exit(0)
        for v in o.values(): walk(v)
    elif isinstance(o, list):
        for v in o: walk(v)
walk(json.load(sys.stdin))' 2>/dev/null || true)"
fi
printf '%s\n' "$SHA" | grep -Eq '^[0-9a-f]{40}$' || die "The kernel source of this Flipper OS build could not be found."
[ -z "$SHORT" ] || case "$SHA" in "$SHORT"*) ;; *) die "GitHub returned an unexpected commit." ;; esac
log "Kernel source: github.com/$REPO commit $SHA"

# --- compiler
ARCH="$(uname -m)"
CROSS=""
if [ "$ARCH" != aarch64 ] && [ "$ARCH" != arm64 ]; then CROSS=aarch64-linux-gnu-; fi
command -v "${CROSS}gcc" >/dev/null 2>&1 || die "The compiler ${CROSS}gcc is missing."
# the kernel build also compiles small helper programs for this computer (host compiler)
for t in gcc make git flex bison bc python3; do command -v "$t" >/dev/null 2>&1 || die "The program $t is missing."; done
printf 'int main(void){return 0;}\n' > "/tmp/flipcc.$$.c"
gcc -o "/tmp/flipcc.$$" "/tmp/flipcc.$$.c" >/dev/null 2>&1 || { rm -f "/tmp/flipcc.$$" "/tmp/flipcc.$$.c"; die "The compiler gcc of this computer cannot build programs (C library headers missing)."; }
rm -f "/tmp/flipcc.$$" "/tmp/flipcc.$$.c"

# --- only the parts of the source that are needed to build one driver (about 40 MB)
rm -rf "$WORK"
mkdir -p "$WORK"
trap 'rm -rf "$WORK"' EXIT
cd "$WORK"
git init -q src
cd src
git remote add origin "https://github.com/$REPO.git"
git config core.sparseCheckout true
# 16.8: a connection to GitHub that stalls is given up after 30 s and tried again (some
# networks let single connections hang forever; that made the first start hang)
git config http.lowSpeedLimit 1000
git config http.lowSpeedTime 30
retry() { local i; for i in 1 2 3 4; do timeout 900 "$@" && return 0; log "GitHub did not answer in time - trying again ($i of 3) ..."; sleep 5; done; return 1; }
printf '%s\n' '/*' '!/*/' '/arch/arm64/' '/arch/x86/entry/syscalls/' '/scripts/' '/include/' '/kernel/' \
  '/drivers/net/wireless/virtual/' '/sound/virtio/' '/lib/vdso/' '/tools/include/' '/tools/arch/arm64/' '/tools/lib/' \
  '/tools/scripts/' '/tools/build/' '/tools/objtool/' 'Kconfig*' > .git/info/sparse-checkout
log "Downloading the needed part of the kernel source (about 40 MB) ..."
retry git fetch -q --depth 1 --filter=blob:none origin "$SHA" || die "The kernel source could not be downloaded from GitHub (no answer)."
retry git -c advice.detachedHead=false checkout -q FETCH_HEAD || die "The kernel source could not be downloaded completely from GitHub (no answer)."
[ "$(git rev-parse HEAD)" = "$SHA" ] || die "The kernel source does not match the commit."
KVER="$(make -s ARCH=arm64 kernelversion 2>/dev/null)" || die "The kernel source could not be read (make kernelversion)."
case "$REL" in "$KVER"*) ;; *) die "The kernel source ($KVER) does not match the kernel of the image ($REL)." ;; esac

log "Building the emulator drivers (Wi-Fi, sound) for $REL (one to three minutes) ..."
cp -f "$CFG" .config
./scripts/config --module MAC80211_HWSIM
SOUND=0
if grep -q '^CONFIG_SND=[ym]$' "$CFG" && grep -q '^CONFIG_VIRTIO=[ym]$' "$CFG"; then ./scripts/config --module SND_VIRTIO; SOUND=1; fi
M=(make -s ARCH=arm64 "CROSS_COMPILE=$CROSS" "KERNELRELEASE=$REL" "-j$(nproc)")
"${M[@]}" olddefconfig >"$WORK/build.log" 2>&1 || { tail -n 20 "$WORK/build.log"; die "Configuring the kernel source failed: $(grep -m1 -iE 'error|not found' "$WORK/build.log" | cut -c1-140)"; }
grep -q '^CONFIG_MAC80211_HWSIM=m$' .config || die "The driver cannot be enabled for this kernel."
"${M[@]}" modules_prepare >>"$WORK/build.log" 2>&1 || { tail -n 20 "$WORK/build.log"; die "Preparing the kernel source failed: $(grep -m1 -iE 'error|not found' "$WORK/build.log" | cut -c1-140)"; }
"${M[@]}" KBUILD_MODPOST_WARN=1 M=drivers/net/wireless/virtual modules >>"$WORK/build.log" 2>&1 || { tail -n 20 "$WORK/build.log"; die "Building the driver failed: $(grep -m1 -iE 'error' "$WORK/build.log" | cut -c1-140)"; }
KO=drivers/net/wireless/virtual/mac80211_hwsim.ko
[ -s "$KO" ] || die "The driver was not built."
grep -aq "vermagic=$REL " "$KO" || die "The driver does not match the kernel ($REL)."
mkdir -p "$(dirname "$OUT")"
if [ "$SOUND" = 1 ] && grep -q '^CONFIG_SND_VIRTIO=m$' .config && \
   "${M[@]}" KBUILD_MODPOST_WARN=1 M=sound/virtio modules >>"$WORK/build.log" 2>&1 && \
   [ -s sound/virtio/virtio_snd.ko ] && grep -aq "vermagic=$REL " sound/virtio/virtio_snd.ko; then
  cp -f sound/virtio/virtio_snd.ko "$(dirname "$OUT")/virtio_snd.ko.part"
  mv -f "$(dirname "$OUT")/virtio_snd.ko.part" "$(dirname "$OUT")/virtio_snd.ko"
  log "The sound driver is ready."
else
  echo "!!  The sound driver could not be built for this kernel; the Flipper stays silent."
  : > "$(dirname "$OUT")/virtio_snd.none"
fi
cp -f "$KO" "$OUT.part"
mv -f "$OUT.part" "$OUT"
log "The simulated Wi-Fi driver is ready."
