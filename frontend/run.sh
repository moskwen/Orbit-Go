#!/bin/sh
# Called by the SD script with its HDMI/handheld overlay and RetroArch binary.
cd /sdcard/bin/OrbitUI || exit 1
cp orbit-armhf /tmp/orbit-ui && chmod +x /tmp/orbit-ui || exit 1
killall -9 game game_720p 2>/dev/null
while :; do
    /mnt/sdcard/bin/gsgparm -0 all -1 A,B,X,Y,dpad,L1,R1 -k 18
    LD_LIBRARY_PATH="/sdcard/bin/AGSG_CCF_FE/libs${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" /tmp/orbit-ui >/tmp/orbit-choice 2>ui.log
    case $? in
        42)
            IFS= read -r game </tmp/orbit-choice || break
            case "$game" in /*|../*|*/../*|Orbit/*|Launcher/*) break;; esac
            [ -f "/sdcard/Games/$game" ] || break
            (cd /sdcard && sh /sdcard/start_local_sd.sh "" "" "" "/sdcard/Games/$game") >game.log 2>&1
            ;;
        43) "$2" --menu -c /sdcard/bin/Orbit/RetroArch.cfg --appendconfig "$1" >retroarch.log 2>&1 ;;
        *) break ;;
    esac
done
rm -f /tmp/orbit-choice /tmp/orbit-ui
/usr/bin/uiswitch.sh
