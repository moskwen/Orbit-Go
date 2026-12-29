# Sourced only when a game was selected in Orbit UI. Original per-game scripts run next.
orbit_profile() {
    [ -r /sdcard/bin/OrbitUI/launch ] || return
    read -r turn flip control tags < /sdcard/bin/OrbitUI/launch || return
    case "$GAME_LIB" in *_libretro.so) ;; *) return;; esac
    orbit_extra=/tmp/orbit-extra.cfg
    printf 'config_save_on_exit = "false"\n' > "$orbit_extra" || return
    case "$turn" in
        1) rotation=1; directions="31 30 29 32" ;;
        2) rotation=3; directions="30 31 32 29" ;;
        *) rotation=0 ;;
    esac
    if [ "$rotation" != 0 ]; then
        printf 'video_rotation = "%s"\nvideo_scale_integer = "false"\nvideo_force_aspect = "true"\n' "$rotation" >> "$orbit_extra"
        set -- $directions
        for key in up down left right; do
            printf 'input_player1_%s_btn = "%s"\n' "$key" "$1" >> "$orbit_extra"
            shift
        done
    fi
    case "$flip" in
        1) pair="l r";; 2) pair="left right";; 3) pair="b a";;
        4) pair="r l";; 5) pair="right left";; 6) pair="a b";;
        7) pair="left a";; 8) pair="a left";; *) pair="";;
    esac
    if [ -n "$pair" ]; then
        set -- $pair
        printf 'input_player1_y_btn = "nul"\ninput_player1_%s_btn = "4"\ninput_player1_%s_btn = "23"\n' "$1" "$2" >> "$orbit_extra"
        /mnt/sdcard/bin/gsgparm -0 all -1 Y,0,A,B,dpad -k 18
    elif [ "$control" = 1 ] || [ "$control" = 2 ]; then
        /mnt/sdcard/bin/gsgparm -0 all -1 spin,A,B,dpad -k 20
        printf 'input_player1_mouse_index = "0"\ninput_player2_mouse_index = "0"\n' >> "$orbit_extra"
    elif [ "$control" = 3 ]; then
        /mnt/sdcard/bin/gsgparm -0 all -1 tball,A,B,X,dpad -k 18
    else
        case "$GAME_LIB:$tags" in
            mame2003_libretro.so:9|mame2003_libretro.so:1) /mnt/sdcard/bin/gsgparm -0 all -1 spin,A,B,dpad -k 22 ;;
            mame2003_libretro.so:4|mame2003_libretro.so:12) /mnt/sdcard/bin/gsgparm -0 all -1 tball,A,B,X,dpad -k 22 ;;
        esac
    fi
    session_file=/sdcard/bin/OrbitUI/session
    if [ -r "$session_file" ]; then
        read -r resume token mouse < "$session_file"
        case "$mouse" in
          1|2|3) printf 'input_player1_mouse_index = "%s"\ninput_player2_mouse_index = "%s"\n' "$((mouse-1))" "$((mouse-1))" >> "$orbit_extra" ;;
        esac
        case "$token" in *[!0-9a-f]*|"") resume=0 ;; esac
        case "$GAME_LIB" in
          fceumm_libretro.so|snes9x2005_plus_libretro.so|gambatte_libretro.so|mgba_libretro.so|picodrive_libretro.so|stella2014_libretro.so)
            state_dir="/sdcard/bin/OrbitUI/sessions/$token"
            if [ "$resume" = 1 ] && [ "${#token}" = 8 ] && mkdir -p "$state_dir"; then
                printf 'savestate_directory = "%s"\n' "$state_dir" >> "$orbit_extra"
                printf 'savestate_auto_save = "true"\nsavestate_auto_load = "true"\nsavestate_thumbnail_enable = "true"\nsort_savestates_enable = "false"\nsort_savestates_by_content_enable = "false"\nsavestates_in_content_dir = "false"\n' >> "$orbit_extra"
            fi ;;
        esac
    fi
    APPEND_CFG="$APPEND_CFG|$orbit_extra"
}
orbit_profile
