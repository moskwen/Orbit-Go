#!/bin/sh
# Keep the stock RetroArch binary, cores, config and saves untouched.
base=/sdcard/bin/OrbitNet
cd "$base" || exit 1
overlay="$1"
[ -r "$overlay" ] && [ -s config/net.cfg ] || exit 2
[ ! -f last.log ] || mv -f last.log previous.log
exec >last.log 2>&1
echo "Orbit Net 0.7 / 1.22.2 • ARMv7"
date -u
cp retroarch-net /tmp/orbit-net && chmod +x /tmp/orbit-net || exit 3
export HOME="$base" XDG_CONFIG_HOME="$base"
export LIBRETRO_DIRECTORY="$base/cores"
export LIBRETRO_INFO_PATH="$base/info"
export LIBRETRO_ASSETS_DIRECTORY="$base/assets"
export LIBRETRO_VIDEO_SHADER_DIRECTORY="$base/shaders"
/tmp/orbit-net --features >features.txt 2>&1 || { cat features.txt; exit 4; }
/mnt/sdcard/bin/gsgparm -0 all -1 A,B,X,Y,dpad,L1,R1,kpad -k 18
if [ "$2" != orbit ]; then killall -9 game game_720p 2>/dev/null; fi
if [ "$(date +%Y)" -lt 2020 ] && command -v ntpd >/dev/null && command -v timeout >/dev/null; then
    (cd /tmp && timeout 18 ntpd -n -q -p pool.ntp.org) >/dev/null 2>&1 &
fi
/tmp/orbit-net --verbose --menu -c "$base/config/net.cfg" --appendconfig "$overlay"
status=$?
echo "RetroArch exit=$status"
rm -f /tmp/orbit-net
if [ "$2" != orbit ]; then /usr/bin/uiswitch.sh; fi
exit "$status"
