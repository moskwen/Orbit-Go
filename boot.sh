#!/bin/sh
# Only for firmware that invokes launcher.sh via .useLauncher.
sd=/mnt/sdcard
dir=$sd/bin/Orbit
fallback() { exec sh "$dir/launcher.original" "$@"; }
[ -f "$sd/.useLauncher" ] || fallback "$@"
[ -z "$ORBIT_MANUAL" ] || fallback "$@"
[ -s "$dir/RetroArch.cfg" ] && [ -s "$sd/bin/retroarch-1.22.2" ] || fallback "$@"
mode=handheld
if grep -qs '^connected$' /sys/class/drm/card0-HDMI-A-1/status; then
    mode=HDMI
    export AUDIODEV=hdmi ALSA_CARD=0 ALSA_DEVICE=1
fi
profile="$sd/retroarch/config/${mode}_mode.cfg"
[ -r "$profile" ] || fallback "$@"
mkdir /tmp/orbit-started 2>/dev/null || fallback "$@"
export HOME=/sdcard XDG_CONFIG_HOME=/sdcard XDG_RUNTIME_DIR=/sdcard
"$sd/bin/gsgparm" -0 all -1 A,B,X,Y,dpad,L1,R1,1,3,7,9 -k 18
"$sd/bin/retroarch-1.22.2" --menu -c "$dir/RetroArch.cfg" --appendconfig "$profile" >"$dir/boot.log" 2>&1
echo "exit=$?" >>"$dir/boot.log"
fallback "$@"
