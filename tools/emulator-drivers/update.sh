#!/bin/bash
# Builds the emulator drivers (simulated Wi-Fi mac80211_hwsim, QEMU sound card virtio_snd)
# for the newest Flipper OS builds and puts them into drivers/<kernel release>/ with
# SHA-256 sums. Flipper Emulator (16.8 and newer) downloads them from there, so a user does
# not have to install build tools or compile anything. Run it by hand (as root, on Linux)
# and commit the new drivers/ folders like any other change.
# Needs root (loop mount of the image, read-only), curl, python3, zstd, git, make,
# gcc-aarch64-linux-gnu, flex, bison, bc, libssl-dev, libelf-dev.
set -Eeuo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(cd "$HERE/../.." && pwd)"
BASE=https://dl-linux-images.flipp.dev/full-img/
STEM=debian-512-sige5
COUNT="${1:-3}"
W="$(mktemp -d /tmp/flipdrv.XXXXXX)"
M="$W/mnt"; mkdir -p "$M"
cleanup() { set +e; umount "$M" 2>/dev/null; [ -n "${LOOP:-}" ] && losetup -d "$LOOP" 2>/dev/null; rm -rf "$W"; }
trap cleanup EXIT
# drivers/index.json: Flipper OS build -> kernel release with ready-made drivers. New installs of
# the emulator (18.2 and newer) prefer the newest build that is listed here.
index_add() {
  python3 - "$REPO_ROOT/drivers/index.json" "$1" "$2" <<'PY'
import json, sys
p, build, rel = sys.argv[1], sys.argv[2], sys.argv[3]
try:
    d = json.load(open(p))
except (OSError, ValueError):
    d = {}
d.setdefault("format", 1)
d.setdefault("about", "Flipper OS build -> kernel release with ready-made emulator drivers in drivers/<release>/ (maintained by tools/emulator-drivers/update.sh)")
b = d.setdefault("builds", {})
b[str(int(build))] = rel
d["builds"] = dict(sorted(b.items(), key=lambda kv: int(kv[0])))
open(p, "w").write(json.dumps(d, indent=2) + "\n")
PY
}
C=(curl -fsSL --connect-timeout 20 --max-time 120 --retry 4 --retry-all-errors -H 'User-Agent: FlipperEmulator-drivers')
BUILDS="$("${C[@]}" "${BASE}manifest.json" | python3 -c '
import json, re, sys
m = json.load(sys.stdin)
b = sorted({int(re.match(r"([0-9]+)", d["name"]).group(1)) for d in m.get("directories", []) if re.match(r"[0-9]+/?$", d.get("name", ""))}, reverse=True)
print(" ".join(str(x) for x in b[:int(sys.argv[1])]))' "$COUNT")"
echo "newest builds: $BUILDS"
for b in $BUILDS; do
  url="${BASE}${b}/${STEM}-${b}.img.zst"
  sha="$("${C[@]}" "${BASE}${b}/manifest.json" | python3 -c '
import json, sys
m = json.load(sys.stdin)
for f in m.get("files", []):
    if f.get("path") == sys.argv[1]: print(f.get("sha256", ""))' "${STEM}-${b}.img.zst" || true)"
  [[ "$sha" =~ ^[0-9a-fA-F]{64}$ ]] || { echo "build $b: no image / no SHA-256, skipped"; continue; }
  echo "== build $b: $url"
  curl -fL --connect-timeout 20 --retry 4 --retry-all-errors -o "$W/img.zst" "$url"
  echo "$sha  $W/img.zst" | sha256sum -c --quiet -
  zstd -dq --rm -f "$W/img.zst" -o "$W/img"
  LOOP="$(losetup -fP -r --show "$W/img")"; sleep 2
  REL=""
  for p in "${LOOP}"p*; do
    mount -o ro,subvolid=5 "$p" "$M" 2>/dev/null || continue
    for sv in @Basic @Minimal; do
      d="$(ls -1d "$M/$sv/usr/lib/modules/"*/ 2>/dev/null | sort -V | tail -n 1 || true)"
      if [ -n "$d" ] && [ -f "$d/config" ]; then REL="$(basename "$d")"; cp "$d/config" "$W/config"; break; fi
    done
    umount "$M"
    [ -n "$REL" ] && break
  done
  losetup -d "$LOOP"; LOOP=""; rm -f "$W/img"
  [ -n "$REL" ] || { echo "build $b: kernel not found"; continue; }
  printf '%s\n' "$REL" | grep -Eq '^[0-9]+\.[0-9]+[A-Za-z0-9._+-]*$' || { echo "build $b: unexpected release"; continue; }
  OUTD="$REPO_ROOT/drivers/$REL"
  if [ -s "$OUTD/SHA256SUMS" ]; then echo "build $b: drivers for $REL exist"; index_add "$b" "$REL"; continue; fi
  mkdir -p "$W/out/$REL"
  if FLIP_DRIVERS_URL=file:///nonexistent bash "$HERE/build.sh" "$W/config" "$REL" "$W/out/$REL/mac80211_hwsim.ko" "$W/work" "${BASE}${b}/manifest.json" "$W/err"; then
    mkdir -p "$OUTD"
    cp "$W/out/$REL/mac80211_hwsim.ko" "$OUTD/"
    [ -s "$W/out/$REL/virtio_snd.ko" ] && cp "$W/out/$REL/virtio_snd.ko" "$OUTD/"
    (cd "$OUTD" && sha256sum *.ko > SHA256SUMS)
    printf 'Flipper OS build %s (%s)\nkernel %s\nbuilt %s with tools/emulator-drivers/build.sh\n' "$b" "$url" "$REL" "$(date -u +%FT%TZ)" > "$OUTD/BUILD.txt"
    index_add "$b" "$REL"
    echo "build $b: drivers for $REL built"
  else
    echo "build $b: building failed: $(cat "$W/err" 2>/dev/null)"
  fi
  rm -rf "$W/out" "$W/config"
done
