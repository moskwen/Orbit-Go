#!/bin/sh
# Called by the SD script with its HDMI/handheld overlay and RetroArch binary.
cd /sdcard/bin/OrbitUI || exit 1
[ ! -f ui.log ] || mv -f ui.log ui.previous.log
exec >ui.log 2>&1
echo "Orbit 0.9 startup"
date
if [ -r /etc/init.d/S50ui ]; then
    for item in .useLauncher launcher.sh AGSG_CCF_FE; do
        grep -qF "$item" /etc/init.d/S50ui && echo "Startup reference: $item"
    done
fi
# Some boards start in 1970. Let BusyBox sync once if networking is ready.
if [ "$(date +%Y)" -lt 2020 ] && command -v ntpd >/dev/null && command -v timeout >/dev/null; then
    (cd /tmp && timeout 18 ntpd -n -q -p pool.ntp.org) >/dev/null 2>&1 &
fi
rm -f /tmp/orbit-scrape
if [ ! -s retroarch-features.txt ]; then "$2" --features > retroarch-features.txt 2>&1; fi
cp preview-armhf /tmp/orbit-preview && chmod +x /tmp/orbit-preview
cp orbit-armhf /tmp/orbit-ui && chmod +x /tmp/orbit-ui || exit 1
/tmp/orbit-ui --probe || { echo "probe failed"; exit 1; }
killall -9 game game_720p 2>/dev/null
export GOMEMLIMIT=32MiB GOMAXPROCS=1 SSL_CERT_FILE=/sdcard/bin/OrbitUI/cacert.pem
while :; do
    ball=0; dial=0
    if [ -r state ]; then read -r skin tab system pos anim ball dial filter <state; fi
    leds=A,B,X,Y,dpad,L1,R1,kpad
    mode=18
    if [ "$ball" = 1 ]; then leds="$leds,tball"; fi
    if [ "$dial" = 1 ]; then leds="$leds,spin"; mode=20; fi
    preset=0
    if [ -r lights ]; then read -r preset <lights; fi
    case "$preset" in
      1) leds=A,B,dpad ;;
      2) leds=A,B,X,Y,dpad,tball,spin ;;
      3) leds=Y,0 ;;
      4) leds=A,B,X,Y,dpad,L1,R1,L2,R2,kpad,tball,spin ;;
    esac
    /mnt/sdcard/bin/gsgparm -0 all -1 "$leds" -k "$mode"
    rm -f /tmp/orbit-choice
    LD_LIBRARY_PATH="/sdcard/bin/AGSG_CCF_FE/libs:$LD_LIBRARY_PATH" /tmp/orbit-ui
    status=$?
    echo "UI exit=$status"
    if [ "$status" = 139 ] || [ "$status" = 2 ]; then
        echo "Retrying with software rendering"
        ORBIT_SOFTWARE=1 /tmp/orbit-ui
        status=$?
        echo "Retry exit=$status"
    fi
    case "$status" in
        42)
            IFS= read -r game </tmp/orbit-choice || break
            case "$game" in /*|../*|*/../*|Orbit/*|Launcher/*) break;; esac
            [ -f "/sdcard/Games/$game" ] || break
            (cd /sdcard && ORBIT_PROFILE=yes sh /sdcard/start_local_sd.sh "" "" "" "/sdcard/Games/$game") >game.log 2>&1
            if read -r resume token mouse <session && [ "$resume" = 1 ]; then
                sh scrape.sh snapshot "$game"
            fi
            ;;
        44) continue ;;
        46)
            printf '%s\n' 'cheevos_enable = "true"' 'cheevos_hardcore_mode_enable = "false"' 'settings_show_achievements = "true"' 'cheevos_richpresence_enable = "false"' >/tmp/orbit-achievements.cfg
            cat "$1" >>/tmp/orbit-achievements.cfg && sh /sdcard/bin/OrbitNet/net.sh /tmp/orbit-achievements.cfg orbit
            rm -f /tmp/orbit-achievements.cfg ;;
        45) sh /sdcard/bin/OrbitNet/net.sh "$1" orbit ;;
        43) "$2" --menu -c /sdcard/bin/Orbit/RetroArch.cfg --appendconfig "$1" >retroarch.log 2>&1 ;;
        *) break ;;
    esac
done
rm -f /tmp/orbit-choice /tmp/orbit-ui /tmp/orbit-preview /tmp/orbit-scrape /tmp/orbit-extra.cfg
/usr/bin/uiswitch.sh
