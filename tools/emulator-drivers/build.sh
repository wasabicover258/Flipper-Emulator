#!/bin/bash
# Flipper Emulator: builds the drivers the emulator needs for the exact kernel of the
# Flipper OS image: simulated Wi-Fi (mac80211_hwsim, 16.0) and the QEMU sound card
# (virtio_snd, 16.1). The kernel of the image has neither, so they are compiled from
# Flipper Devices' own kernel source at the commit the image was built from (git checks
# every file against that commit), with the image's own kernel configuration. Only the
# two drivers are built, not the kernel. The sound driver goes next to the Wi-Fi driver.
# 18.3: also the drivers of the hardware simulator: flipper_emu (the battery and charger of the
# Flipper One, source below, from this project) and veth (the virtual cable, from the kernel
# source); they are optional - without them the emulator only lacks battery and laptop cable.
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
  # 18.3: the drivers of the hardware simulator, where the project has them
  for f in flipper_emu.ko veth.ko; do
    grep -Eq "^[0-9a-f]{64}  $f\$" "$t/SHA256SUMS" || continue
    "${C[@]}" -o "$t/$f" "$PREBASE/$REL/$f" 2>/dev/null || continue
    (cd "$t" && grep -E "^[0-9a-f]{64}  $f\$" SHA256SUMS | sha256sum -c --quiet -) >/dev/null 2>&1 || continue
    grep -aq "vermagic=$REL " "$t/$f" || continue
    cp -f "$t/$f" "$d/$f.part" && mv -f "$d/$f.part" "$d/$f"
  done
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
  '/drivers/net/wireless/virtual/' '/drivers/net/veth.c' '/sound/virtio/' '/lib/vdso/' '/tools/include/' '/tools/arch/arm64/' '/tools/lib/' \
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
# --- 18.3: the drivers of the hardware simulator (optional)
EMU="$WORK/emu"
mkdir -p "$EMU"
cat > "$EMU/flipper_emu.c" <<'FLIPPER_EMU_C'
// SPDX-License-Identifier: GPL-2.0-only
/*
 * flipper_emu - emulated hardware of the Flipper One for the Flipper Emulator.
 *
 * The emulator runs Flipper OS in QEMU's "virt" machine, which has no battery and no
 * charger. This module gives Flipper OS the two power supplies of the real device, by
 * the names the device uses and flipctl looks for:
 *
 *   bq28z620-0        the battery's fuel gauge (type Battery)
 *   bq257xx-charger   the charger (type USB): battery voltage and battery current,
 *                     positive into the pack, from which flipctl shows the power flow
 *
 * Nothing is measured: the values come from the emulator's simulator service, which
 * writes them as one line of key=value pairs to /sys/module/flipper_emu/parameters/state
 * (root only), for example
 *
 *   cap=73 status=discharging vbat=7612000 ibat=-412000 temp=286 online=0
 *
 * and every write is announced as a power_supply change (uevent), as a real gauge does.
 * Reading the parameter gives the current values in the same form.
 *
 * The module refuses to load anywhere but in QEMU's "virt" machine (device tree
 * "linux,dummy-virt"), so it can never pretend a battery on a real Flipper One.
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/power_supply.h>
#include <linux/spinlock.h>
#include <linux/string.h>

#define DESIGN_UAH	3200000	/* 3200 mAh, 2 cells: about 24 Wh */
#define VMIN_UV		6000000
#define VMAX_UV		8400000

struct emu_state {
	int cap;		/* % */
	int status;		/* POWER_SUPPLY_STATUS_* */
	int vbat;		/* uV */
	int ibat;		/* uA, positive into the pack */
	int temp;		/* tenths of a degree C */
	int full;		/* uAh */
	int tte;		/* s, 0 = unknown */
	int ttf;		/* s, 0 = unknown */
	int cycles;
	int health;		/* POWER_SUPPLY_HEALTH_* */
	int online;		/* charger: something supplies power */
	int ilim;		/* charger input current limit, uA */
};

static DEFINE_SPINLOCK(emu_lock);
static DEFINE_MUTEX(emu_psy_mutex);	/* emu_bat and emu_chg against unload */
static struct emu_state emu = {
	.cap = 50,
	.status = POWER_SUPPLY_STATUS_DISCHARGING,
	.vbat = 7600000,
	.ibat = -400000,
	.temp = 280,
	.full = DESIGN_UAH,
	.cycles = 12,
	.health = POWER_SUPPLY_HEALTH_GOOD,
	.online = 0,
	.ilim = 3000000,
};

static struct platform_device *emu_pdev;
static struct power_supply *emu_bat, *emu_chg;

static const struct {
	const char *name;
	int status;
} status_names[] = {
	{ "charging", POWER_SUPPLY_STATUS_CHARGING },
	{ "discharging", POWER_SUPPLY_STATUS_DISCHARGING },
	{ "notcharging", POWER_SUPPLY_STATUS_NOT_CHARGING },
	{ "full", POWER_SUPPLY_STATUS_FULL },
	{ "unknown", POWER_SUPPLY_STATUS_UNKNOWN },
};

static const struct {
	const char *name;
	int health;
} health_names[] = {
	{ "good", POWER_SUPPLY_HEALTH_GOOD },
	{ "overheat", POWER_SUPPLY_HEALTH_OVERHEAT },
	{ "cold", POWER_SUPPLY_HEALTH_COLD },
	{ "dead", POWER_SUPPLY_HEALTH_DEAD },
};

static int emu_get(int v, int lo, int hi)
{
	return clamp(v, lo, hi);
}

static enum power_supply_property bat_props[] = {
	POWER_SUPPLY_PROP_STATUS,
	POWER_SUPPLY_PROP_PRESENT,
	POWER_SUPPLY_PROP_TECHNOLOGY,
	POWER_SUPPLY_PROP_HEALTH,
	POWER_SUPPLY_PROP_CAPACITY,
	POWER_SUPPLY_PROP_CAPACITY_LEVEL,
	POWER_SUPPLY_PROP_VOLTAGE_NOW,
	POWER_SUPPLY_PROP_VOLTAGE_MIN_DESIGN,
	POWER_SUPPLY_PROP_VOLTAGE_MAX_DESIGN,
	POWER_SUPPLY_PROP_CURRENT_NOW,
	POWER_SUPPLY_PROP_POWER_NOW,
	POWER_SUPPLY_PROP_CHARGE_NOW,
	POWER_SUPPLY_PROP_CHARGE_FULL,
	POWER_SUPPLY_PROP_CHARGE_FULL_DESIGN,
	POWER_SUPPLY_PROP_TIME_TO_EMPTY_NOW,
	POWER_SUPPLY_PROP_TIME_TO_FULL_NOW,
	POWER_SUPPLY_PROP_TEMP,
	POWER_SUPPLY_PROP_CYCLE_COUNT,
	POWER_SUPPLY_PROP_MANUFACTURER,
	POWER_SUPPLY_PROP_MODEL_NAME,
};

static int bat_get_property(struct power_supply *psy, enum power_supply_property psp,
			    union power_supply_propval *val)
{
	struct emu_state s;
	unsigned long flags;

	spin_lock_irqsave(&emu_lock, flags);
	s = emu;
	spin_unlock_irqrestore(&emu_lock, flags);

	switch (psp) {
	case POWER_SUPPLY_PROP_STATUS:
		val->intval = s.status;
		break;
	case POWER_SUPPLY_PROP_PRESENT:
		val->intval = 1;
		break;
	case POWER_SUPPLY_PROP_TECHNOLOGY:
		val->intval = POWER_SUPPLY_TECHNOLOGY_LION;
		break;
	case POWER_SUPPLY_PROP_HEALTH:
		val->intval = s.health;
		break;
	case POWER_SUPPLY_PROP_CAPACITY:
		val->intval = s.cap;
		break;
	case POWER_SUPPLY_PROP_CAPACITY_LEVEL:
		if (s.status == POWER_SUPPLY_STATUS_FULL || s.cap >= 100)
			val->intval = POWER_SUPPLY_CAPACITY_LEVEL_FULL;
		else if (s.cap <= 2)
			val->intval = POWER_SUPPLY_CAPACITY_LEVEL_CRITICAL;
		else if (s.cap <= 10)
			val->intval = POWER_SUPPLY_CAPACITY_LEVEL_LOW;
		else
			val->intval = POWER_SUPPLY_CAPACITY_LEVEL_NORMAL;
		break;
	case POWER_SUPPLY_PROP_VOLTAGE_NOW:
		val->intval = s.vbat;
		break;
	case POWER_SUPPLY_PROP_VOLTAGE_MIN_DESIGN:
		val->intval = VMIN_UV;
		break;
	case POWER_SUPPLY_PROP_VOLTAGE_MAX_DESIGN:
		val->intval = VMAX_UV;
		break;
	case POWER_SUPPLY_PROP_CURRENT_NOW:
		val->intval = s.ibat;
		break;
	case POWER_SUPPLY_PROP_POWER_NOW:
		/* uV * uA / 10^6 = uW, without overflowing 32 bits */
		val->intval = (int)div_s64((s64)s.vbat * s.ibat, 1000000);
		break;
	case POWER_SUPPLY_PROP_CHARGE_NOW:
		val->intval = (int)div_s64((s64)s.full * s.cap, 100);
		break;
	case POWER_SUPPLY_PROP_CHARGE_FULL:
		val->intval = s.full;
		break;
	case POWER_SUPPLY_PROP_CHARGE_FULL_DESIGN:
		val->intval = DESIGN_UAH;
		break;
	case POWER_SUPPLY_PROP_TIME_TO_EMPTY_NOW:
		if (s.status != POWER_SUPPLY_STATUS_DISCHARGING || s.tte <= 0)
			return -ENODATA;
		val->intval = s.tte;
		break;
	case POWER_SUPPLY_PROP_TIME_TO_FULL_NOW:
		if (s.status != POWER_SUPPLY_STATUS_CHARGING || s.ttf <= 0)
			return -ENODATA;
		val->intval = s.ttf;
		break;
	case POWER_SUPPLY_PROP_TEMP:
		val->intval = s.temp;
		break;
	case POWER_SUPPLY_PROP_CYCLE_COUNT:
		val->intval = s.cycles;
		break;
	case POWER_SUPPLY_PROP_MANUFACTURER:
		val->strval = "Flipper Emulator";
		break;
	case POWER_SUPPLY_PROP_MODEL_NAME:
		val->strval = "emulated bq28z620";
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static enum power_supply_property chg_props[] = {
	POWER_SUPPLY_PROP_ONLINE,
	POWER_SUPPLY_PROP_STATUS,
	POWER_SUPPLY_PROP_VOLTAGE_NOW,
	POWER_SUPPLY_PROP_CURRENT_NOW,
	POWER_SUPPLY_PROP_INPUT_CURRENT_LIMIT,
	POWER_SUPPLY_PROP_MANUFACTURER,
	POWER_SUPPLY_PROP_MODEL_NAME,
};

static int chg_get_property(struct power_supply *psy, enum power_supply_property psp,
			    union power_supply_propval *val)
{
	struct emu_state s;
	unsigned long flags;

	spin_lock_irqsave(&emu_lock, flags);
	s = emu;
	spin_unlock_irqrestore(&emu_lock, flags);

	switch (psp) {
	case POWER_SUPPLY_PROP_ONLINE:
		val->intval = s.online;
		break;
	case POWER_SUPPLY_PROP_STATUS:
		val->intval = s.status;
		break;
	case POWER_SUPPLY_PROP_VOLTAGE_NOW:
		val->intval = s.vbat;
		break;
	case POWER_SUPPLY_PROP_CURRENT_NOW:
		val->intval = s.ibat;
		break;
	case POWER_SUPPLY_PROP_INPUT_CURRENT_LIMIT:
		val->intval = s.ilim;
		break;
	case POWER_SUPPLY_PROP_MANUFACTURER:
		val->strval = "Flipper Emulator";
		break;
	case POWER_SUPPLY_PROP_MODEL_NAME:
		val->strval = "emulated bq257xx";
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static const struct power_supply_desc bat_desc = {
	.name = "bq28z620-0",
	.type = POWER_SUPPLY_TYPE_BATTERY,
	.properties = bat_props,
	.num_properties = ARRAY_SIZE(bat_props),
	.get_property = bat_get_property,
};

static const struct power_supply_desc chg_desc = {
	.name = "bq257xx-charger",
	.type = POWER_SUPPLY_TYPE_USB,
	.properties = chg_props,
	.num_properties = ARRAY_SIZE(chg_props),
	.get_property = chg_get_property,
};

/* One key=value pair into *s. Unknown keys and bad values are refused. */
static int emu_apply(struct emu_state *s, char *key, char *val)
{
	int i, n;

	if (!strcmp(key, "status")) {
		for (i = 0; i < ARRAY_SIZE(status_names); i++)
			if (!strcmp(val, status_names[i].name)) {
				s->status = status_names[i].status;
				return 0;
			}
		return -EINVAL;
	}
	if (!strcmp(key, "health")) {
		for (i = 0; i < ARRAY_SIZE(health_names); i++)
			if (!strcmp(val, health_names[i].name)) {
				s->health = health_names[i].health;
				return 0;
			}
		return -EINVAL;
	}
	if (kstrtoint(val, 10, &n))
		return -EINVAL;
	if (!strcmp(key, "cap"))
		s->cap = emu_get(n, 0, 100);
	else if (!strcmp(key, "vbat"))
		s->vbat = emu_get(n, 0, 20000000);
	else if (!strcmp(key, "ibat"))
		s->ibat = emu_get(n, -20000000, 20000000);
	else if (!strcmp(key, "temp"))
		s->temp = emu_get(n, -400, 1200);
	else if (!strcmp(key, "full"))
		s->full = emu_get(n, 100000, 20000000);
	else if (!strcmp(key, "tte"))
		s->tte = emu_get(n, 0, 30 * 24 * 3600);
	else if (!strcmp(key, "ttf"))
		s->ttf = emu_get(n, 0, 30 * 24 * 3600);
	else if (!strcmp(key, "cycles"))
		s->cycles = emu_get(n, 0, 100000);
	else if (!strcmp(key, "online"))
		s->online = !!n;
	else if (!strcmp(key, "ilim"))
		s->ilim = emu_get(n, 0, 10000000);
	else
		return -EINVAL;
	return 0;
}

static int emu_state_set(const char *buf, const struct kernel_param *kp)
{
	struct emu_state s;
	unsigned long flags;
	char *copy, *p, *tok, *eq;
	int ret = 0;

	copy = kstrndup(buf, 512, GFP_KERNEL);
	if (!copy)
		return -ENOMEM;
	spin_lock_irqsave(&emu_lock, flags);
	s = emu;
	spin_unlock_irqrestore(&emu_lock, flags);

	p = strim(copy);
	while ((tok = strsep(&p, " \t\n")) != NULL) {
		if (!*tok)
			continue;
		eq = strchr(tok, '=');
		if (!eq) {
			ret = -EINVAL;
			break;
		}
		*eq = '\0';
		ret = emu_apply(&s, tok, eq + 1);
		if (ret)
			break;
	}
	kfree(copy);
	if (ret)
		return ret;	/* nothing is changed by a line with an error */

	spin_lock_irqsave(&emu_lock, flags);
	emu = s;
	spin_unlock_irqrestore(&emu_lock, flags);
	mutex_lock(&emu_psy_mutex);
	if (emu_chg)
		power_supply_changed(emu_chg);
	if (emu_bat)
		power_supply_changed(emu_bat);
	mutex_unlock(&emu_psy_mutex);
	return 0;
}

static int emu_state_get(char *buf, const struct kernel_param *kp)
{
	struct emu_state s;
	unsigned long flags;
	const char *st = "unknown";
	int i;

	spin_lock_irqsave(&emu_lock, flags);
	s = emu;
	spin_unlock_irqrestore(&emu_lock, flags);
	for (i = 0; i < ARRAY_SIZE(status_names); i++)
		if (status_names[i].status == s.status)
			st = status_names[i].name;
	return sysfs_emit(buf, "cap=%d status=%s vbat=%d ibat=%d temp=%d full=%d tte=%d ttf=%d cycles=%d online=%d ilim=%d\n",
			  s.cap, st, s.vbat, s.ibat, s.temp, s.full, s.tte, s.ttf, s.cycles, s.online, s.ilim);
}

static const struct kernel_param_ops emu_state_ops = {
	.set = emu_state_set,
	.get = emu_state_get,
};
module_param_cb(state, &emu_state_ops, NULL, 0644);
MODULE_PARM_DESC(state, "battery and charger values, as key=value pairs (written by the emulator)");

static int __init flipper_emu_init(void)
{
	struct power_supply_config cfg = {};

	if (!of_machine_is_compatible("linux,dummy-virt")) {
		pr_info("flipper_emu: not QEMU's virt machine, nothing emulated\n");
		return -ENODEV;
	}
	emu_pdev = platform_device_register_simple("flipper-emu", -1, NULL, 0);
	if (IS_ERR(emu_pdev))
		return PTR_ERR(emu_pdev);

	emu_chg = power_supply_register(&emu_pdev->dev, &chg_desc, &cfg);
	if (IS_ERR(emu_chg)) {
		int ret = PTR_ERR(emu_chg);

		emu_chg = NULL;
		platform_device_unregister(emu_pdev);
		return ret;
	}
	emu_bat = power_supply_register(&emu_pdev->dev, &bat_desc, &cfg);
	if (IS_ERR(emu_bat)) {
		int ret = PTR_ERR(emu_bat);

		emu_bat = NULL;
		power_supply_unregister(emu_chg);
		emu_chg = NULL;
		platform_device_unregister(emu_pdev);
		return ret;
	}
	pr_info("flipper_emu: emulated battery and charger of the Flipper One\n");
	return 0;
}

static void __exit flipper_emu_exit(void)
{
	struct power_supply *b, *c;

	mutex_lock(&emu_psy_mutex);
	b = emu_bat;
	c = emu_chg;
	emu_bat = NULL;
	emu_chg = NULL;
	mutex_unlock(&emu_psy_mutex);
	if (b)
		power_supply_unregister(b);
	if (c)
		power_supply_unregister(c);
	platform_device_unregister(emu_pdev);
}

module_init(flipper_emu_init);
module_exit(flipper_emu_exit);

MODULE_DESCRIPTION("Emulated battery and charger of the Flipper One (Flipper Emulator, QEMU only)");
MODULE_AUTHOR("Flipper Emulator");
MODULE_LICENSE("GPL");
FLIPPER_EMU_C
cp -f drivers/net/veth.c "$EMU/veth.c" 2>/dev/null || true
if [ -s "$EMU/veth.c" ]; then echo 'obj-m := flipper_emu.o veth.o' > "$EMU/Kbuild"; else echo 'obj-m := flipper_emu.o' > "$EMU/Kbuild"; fi
if "${M[@]}" KBUILD_MODPOST_WARN=1 M="$EMU" modules >>"$WORK/build.log" 2>&1; then
  for f in flipper_emu veth; do
    if [ -s "$EMU/$f.ko" ] && grep -aq "vermagic=$REL " "$EMU/$f.ko"; then
      cp -f "$EMU/$f.ko" "$(dirname "$OUT")/$f.ko.part" && mv -f "$(dirname "$OUT")/$f.ko.part" "$(dirname "$OUT")/$f.ko"
    fi
  done
  log "The drivers of the hardware simulator (battery, cable) are ready."
else
  echo "!!  The drivers of the hardware simulator could not be built; the battery and the laptop cable are missing."
fi
cp -f "$KO" "$OUT.part"
mv -f "$OUT.part" "$OUT"
log "The simulated Wi-Fi driver is ready."
