#!/bin/sh
# Called by the SD script with its HDMI/handheld overlay and RetroArch binary.
cd /sdcard/bin/OrbitUI || exit 1
[ ! -f ui.log ] || mv -f ui.log ui.previous.log
exec >ui.log 2>&1
echo "Orbit 0.12 startup"
date
# Record only compatibility flags, never copy the firmware or Wi-Fi settings.
{
    for init in /etc/init.d/S*; do
        [ -f "$init" ] && [ -r "$init" ] || continue
        for pattern in .useLauncher AGSG_CCF_FE launcher.sh; do
            grep -qF "$pattern" "$init" && echo "${init##*/} references $pattern"
        done
    done
    [ -f /sdcard/.useLauncher ] && echo "marker present"
    [ -e /tmp/orbit-started ] && echo "hook reached"
} > startup-check.txt
# Some boards start in 1970. Let BusyBox sync once if networking is ready.
if [ "$(date +%Y)" -lt 2020 ] && command -v ntpd >/dev/null && command -v timeout >/dev/null; then
    (cd /tmp && timeout 18 ntpd -n -q -p pool.ntp.org) >/dev/null 2>&1 &
fi
rm -f /tmp/orbit-scrape /tmp/orbit-wifi-init-tried
if [ ! -s retroarch-features.txt ]; then "$2" --features > retroarch-features.txt 2>&1; fi
cp preview-armhf /tmp/orbit-preview && chmod +x /tmp/orbit-preview
cp orbit-armhf /tmp/orbit-ui && chmod +x /tmp/orbit-ui || exit 1
export GOMEMLIMIT=32MiB GOMAXPROCS=1
sh scrape.sh arcade all || echo "Arcade scan unavailable"
/tmp/orbit-ui --probe || { echo "probe failed"; exit 1; }
sh scrape.sh wifi-snapshot all > /tmp/orbit-wifi-before
killall -9 game game_720p 2>/dev/null
# Ask the existing network manager to reconnect only if needed.
# Keep startup responsive and never log network credentials.
sh scrape.sh wifi-keep all >wifi-start.log 2>&1 &
sh scrape.sh wifi-watch all >>wifi-start.log 2>&1 &
wifi_watch_pid=$!
trap 'kill "$wifi_watch_pid" 2>/dev/null' 0
export GOMEMLIMIT=32MiB GOMAXPROCS=1 SSL_CERT_FILE=/sdcard/bin/OrbitUI/cacert.pem
if [ ! -e titles.tsv ] && [ ! -e original.names ]; then
    sh scrape.sh titles all || echo "No local title cache"
fi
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
            engine=default
            if [ -f engine ]; then read -r engine <engine; fi
            (cd /sdcard && ORBIT_ENGINE="$engine" ORBIT_PROFILE=yes sh /sdcard/start_local_sd.sh "" "" "" "/sdcard/Games/$game") >game.log 2>&1
            if read -r resume token mouse <session && [ "$resume" = 1 ]; then
                sh scrape.sh snapshot "$game"
            fi
            ;;
        44) continue ;;
        45) sh /sdcard/bin/OrbitNet/net.sh "$1" orbit ;;
        43) "$2" --menu -c /sdcard/bin/Orbit/RetroArch.cfg --appendconfig "$1" >retroarch.log 2>&1 ;;
        *) break ;;
    esac
done
rm -f /tmp/orbit-choice /tmp/orbit-ui /tmp/orbit-preview /tmp/orbit-scrape /tmp/orbit-extra.cfg /tmp/orbit-bezel.cfg
/usr/bin/uiswitch.sh
