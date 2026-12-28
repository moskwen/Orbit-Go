# Orbit Go 0.1
case "$4" in
  /sdcard/Games/Orbit/RetroArch.zip|/sdcard/Games/Orbit/Aurora.zip|/sdcard/Games/Orbit/Sunset.zip)
    orbit_name=$(basename "$4" .zip)
    orbit_dir=/sdcard/bin/Orbit
    orbit_cfg="$orbit_dir/$orbit_name.cfg"
    if [ -x "$RETRO_BINARY" ] && [ -s "$orbit_cfg" ] && [ -r "$APPEND_CFG" ]; then
      /mnt/sdcard/bin/gsgparm -0 all -1 A,B,X,Y,dpad,L1,R1,1,3,7,9 -k 18
      killall -9 game game_720p 2>/dev/null
      "$RETRO_BINARY" --menu -c "$orbit_cfg" --appendconfig "$APPEND_CFG" >"$orbit_dir/last.log" 2>&1
      echo "exit=$?" >>"$orbit_dir/last.log"
      /usr/bin/uiswitch.sh
    fi
    exit 0
    ;;
esac
