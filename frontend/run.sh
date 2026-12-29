#!/bin/sh
# Called by the SD script with its HDMI/handheld overlay and RetroArch binary.
cd /sdcard/bin/OrbitUI || exit 1
cp orbit-armhf /tmp/orbit-ui && chmod +x /tmp/orbit-ui || exit 1
killall -9 game game_720p 2>/dev/null
export GOMEMLIMIT=32MiB GOMAXPROCS=1 SSL_CERT_FILE=/sdcard/bin/OrbitUI/cacert.pem
while :; do
    ball=0; dial=0
    if [ -r state ]; then read -r skin tab system pos anim ball dial filter <state; fi
    leds=A,B,X,Y,dpad,L1,R1
    mode=18
    if [ "$ball" = 1 ]; then leds="$leds,tball"; fi
    if [ "$dial" = 1 ]; then leds="$leds,spin"; mode=20; fi
    /mnt/sdcard/bin/gsgparm -0 all -1 "$leds" -k "$mode"
    LD_LIBRARY_PATH="/sdcard/bin/AGSG_CCF_FE/libs${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" /tmp/orbit-ui >/tmp/orbit-choice 2>ui.log
    case $? in
        42)
            IFS= read -r game </tmp/orbit-choice || break
            case "$game" in /*|../*|*/../*|Orbit/*|Launcher/*) break;; esac
            [ -f "/sdcard/Games/$game" ] || break
            (cd /sdcard && ORBIT_PROFILE=yes sh /sdcard/start_local_sd.sh "" "" "" "/sdcard/Games/$game") >game.log 2>&1
            ;;
        44) continue ;;
        43) "$2" --menu -c /sdcard/bin/Orbit/RetroArch.cfg --appendconfig "$1" >retroarch.log 2>&1 ;;
        *) break ;;
    esac
done
rm -f /tmp/orbit-choice /tmp/orbit-ui /tmp/orbit-scrape /tmp/orbit-extra.cfg
/usr/bin/uiswitch.sh
