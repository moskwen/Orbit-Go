#!/bin/sh
# Optional SD hook for the script-based launcher patch only.
sd=/mnt/sdcard
ui=$sd/bin/OrbitUI
echo "launcher.sh invoked" >"$ui/boot-attempt.log"
fallback(){ echo "fallback" >>"$ui/boot-attempt.log"; exec sh "$ui/launcher.original" "$@"; }
[ -f "$sd/.useLauncher" ] && [ ! -e "$sd/.orbit-off" ] || fallback "$@"
for delay in 1 2 3; do
    [ -s /sdcard/bin/OrbitUI/run.sh ] && break
    sleep 1
done
[ -s /sdcard/bin/OrbitUI/run.sh ] && [ -s "$ui/orbit-armhf" ] || fallback "$@"
mkdir /tmp/orbit-started 2>/dev/null || fallback "$@"
mode=handheld
if grep -qs '^connected$' /sys/class/drm/card0-HDMI-A-1/status; then
    mode=HDMI
    export AUDIODEV=hdmi ALSA_CARD=0 ALSA_DEVICE=1
fi
cfg=/sdcard/retroarch/config/${mode}_mode.cfg
[ -s "$cfg" ] || fallback "$@"
export HOME=/sdcard XDG_CONFIG_HOME=/sdcard XDG_RUNTIME_DIR=/sdcard
cp "$sd/bin/retroarch-1.22.2" /tmp/retroarch-1.22.2 && chmod +x /tmp/retroarch-1.22.2 || fallback "$@"
date >"$ui/boot.log"
sh "$ui/run.sh" "$cfg" /tmp/retroarch-1.22.2 || fallback "$@"
