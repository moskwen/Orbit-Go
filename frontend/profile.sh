# Sourced only when a game was selected in Orbit UI. Original per-game scripts run next.
if [ "$ORBIT_ENGINE" = fbneo ]; then
    GAME_LIB=fbneo_libretro.so
    /mnt/sdcard/bin/gsgparm -0 all -1 A,B,X,Y,dpad,L1,R1,1,3,4,5 -k 18
fi
orbit_path=$(printf '%s' "$4" | tr '[:upper:]' '[:lower:]')
case "$orbit_path" in
    /sdcard/games/pinball/*|/sdcard/games/ports/*)
        case "$(printf '%s' "${4##*.}" | tr '[:upper:]' '[:lower:]')" in
            dosz|zip) GAME_LIB=dosbox_pure_libretro.so ;;
            nes) GAME_LIB=fceumm_libretro.so ;;
            gb|gbc) GAME_LIB=gambatte_libretro.so ;;
            gba) GAME_LIB=mgba_libretro.so ;;
            sfc|smc) GAME_LIB=snes9x2005_plus_libretro.so ;;
            md|gen) GAME_LIB=genesis_plus_gx_libretro.so ;;
            wad) GAME_LIB=prboom_libretro.so ;;
            wl1|wl6|sod|sdm) GAME_LIB=ecwolf_libretro.so ;;
        esac
        case "$orbit_path" in
            /sdcard/games/pinball/pbaction.zip|/sdcard/games/pinball/pbactio2.zip|/sdcard/games/pinball/pinbo.zip|/sdcard/games/pinball/pinbos.zip)
                GAME_LIB=mame2003_libretro.so
                if [ ! -e /sdcard/bin/OrbitUI/classic.mode ] && [ -s /sdcard/bin/OrbitNet/cores/mame2000_libretro.so ]; then
                    GAME_LIB=mame2000_libretro.so
                fi ;;
        esac
        /mnt/sdcard/bin/gsgparm -0 all -1 A,B,X,Y,dpad,L1,R1,0 -k 18
        ;;
esac
orbit_profile() {
    [ -r /sdcard/bin/OrbitUI/launch ] || return
    read -r turn flip control tags < /sdcard/bin/OrbitUI/launch || return
    case "$GAME_LIB" in *_libretro.so) ;; *) return;; esac
    orbit_extra=/tmp/orbit-extra.cfg
    printf 'config_save_on_exit = "false"\n' > "$orbit_extra" || return
    # Apply Orbit's video choices to both RetroArch engines.
    video_file=/sdcard/bin/OrbitUI/video.cfg
    if [ -r "$video_file" ] && read -r aspect bezel < "$video_file"; then
        ratio=
        shape=
        case "$aspect" in
          1) ratio=23 ;;
          2) ratio=0; shape=4x3 ;;
          3) ratio=15; shape=8x7 ;;
          4) ratio=8; shape=3x4 ;;
          5) ratio=1 ;;
          6) ratio=21 ;;
        esac
        if [ -n "$ratio" ]; then
            printf 'aspect_ratio_index = "%s"\nvideo_force_aspect = "true"\nvideo_scale_integer = "false"\n' "$ratio" >> "$orbit_extra"
            case "$bezel" in
              1) finish=graphite ;; 2) finish=neon ;; 3) finish=amber ;; *) finish= ;;
            esac
            image="/sdcard/bin/OrbitUI/bezel-${finish}-${shape}.png"
            if [ -n "$finish" ] && [ -n "$shape" ] && [ -r "$image" ]; then
                overlay=/tmp/orbit-bezel.cfg
                printf 'overlays = 1\noverlay0_overlay = "%s"\noverlay0_full_screen = true\noverlay0_descs = 0\n' "$image" > "$overlay"
                printf 'input_overlay_enable = "true"\ninput_overlay_enable_autopreferred = "false"\ninput_overlay_opacity = "1.0"\ninput_overlay = "%s"\n' "$overlay" >> "$orbit_extra"
            else
                printf 'input_overlay_enable = "false"\n' >> "$orbit_extra"
            fi
        fi
    fi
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
        # MAME/FBNeo control hints are bit flags and can include rotation.
        case "$GAME_LIB" in
          mame*libretro.so|fbneo_libretro.so)
            case "$tags" in ''|*[!0-9]*) tags=0 ;; esac
            if [ "$((tags & 4))" -ne 0 ]; then
              /mnt/sdcard/bin/gsgparm -0 all -1 tball,A,B,X,dpad -k 22
              printf 'input_player1_mouse_index = "0"\ninput_player2_mouse_index = "0"\n' >> "$orbit_extra"
            elif [ "$((tags & 3))" -ne 0 ]; then
              /mnt/sdcard/bin/gsgparm -0 all -1 spin,A,B,dpad -k 22
              printf 'input_player1_mouse_index = "0"\ninput_player2_mouse_index = "0"\n' >> "$orbit_extra"
            fi ;;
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

# The SD script invokes $RETRO_BINARY -c cfg -L core [content] --appendconfig overlay.
# Route only Orbit launches of libretro cores, leaving standalone emulators alone.
orbit_net_game() (
    shift 4
    export HOME="$orbit_net" XDG_CONFIG_HOME="$orbit_net"
    export LIBRETRO_DIRECTORY="$orbit_net/cores"
    export LIBRETRO_INFO_PATH="$orbit_net/info"
    export LIBRETRO_ASSETS_DIRECTORY="$orbit_net/assets"
    export LIBRETRO_VIDEO_SHADER_DIRECTORY="$orbit_net/shaders"
    echo "Orbit engine=Net core=$GAME_LIB"
    /tmp/orbit-net-game -c "$orbit_net/config/net.cfg" -L "$orbit_net/cores/$GAME_LIB" "$@"
    rc=$?
    rm -f /tmp/orbit-net-game
    exit "$rc"
)
orbit_net=/sdcard/bin/OrbitNet
case "$GAME_LIB" in
    *_libretro.so)
        if [ ! -e /sdcard/bin/OrbitUI/classic.mode ] &&
           [ -s "$orbit_net/cores/$GAME_LIB" ] && [ -s "$orbit_net/config/net.cfg" ] &&
           [ -s "$orbit_net/retroarch-net" ] &&
           cp "$orbit_net/retroarch-net" /tmp/orbit-net-game && chmod +x /tmp/orbit-net-game; then
            # Only the Net build reads the built-in pad using SDL numbering.
            printf '%s\n' 'input_exit_emulator_btn = "28"' 'quit_press_twice = "true"' >> "$orbit_extra"
            RETRO_BINARY=orbit_net_game
        else
            echo "Orbit engine=Classic core=$GAME_LIB" >&2
        fi ;;
esac
