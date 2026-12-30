"""Generate an isolated profile from the user's existing, working XMB profile."""
import re
ROOT='/mnt/sdcard/bin/OrbitNet'
URL='https://zoltanvb.github.io/armv7-hf-neon/'
def profile(text):
    text=text.replace('/mnt/sdcard/retroarch/',ROOT+'/').replace('/sdcard/retroarch/',ROOT+'/')
    opts=dict(core_updater_buildbot_cores_url=URL,core_updater_buildbot_assets_url='https://buildbot.libretro.com/assets/',
        input_exit_emulator_btn='28',quit_press_twice='true',
        menu_driver='xmb',libretro_directory=ROOT+'/cores',libretro_info_path=ROOT+'/info',
        core_assets_directory=ROOT+'/downloads',assets_directory=ROOT+'/assets',
        rgui_config_directory=ROOT+'/config',core_options_path=ROOT+'/config/orbit-options.cfg',
        savefile_directory=ROOT+'/saves',savestate_directory=ROOT+'/states',screenshot_directory=ROOT+'/screenshots',
        menu_show_online_updater='true',menu_show_core_updater='true',menu_show_load_core='true',
        menu_show_load_content='true',menu_show_advanced_settings='true',settings_show_network='true',
        settings_show_core='true',settings_show_directory='true',kiosk_mode_enable='false',
        core_updater_show_experimental_cores='true',core_info_cache_enable='false',
        core_updater_auto_backup='true',core_updater_auto_backup_history_size='2',
        core_updater_auto_extract_archive='true',network_cmd_enable='false',network_remote_enable='false',
        sort_savefiles_enable='true',sort_savestates_enable='true',config_save_on_exit='true',
        menu_show_information='true',menu_show_quit_retroarch='true',menu_show_restart_retroarch='false')
    keep=[line for line in text.splitlines() if line.partition('=')[0].strip() not in opts]
    return '\n'.join(keep+[f'{k} = "{v}"' for k,v in opts.items()])+'\n'
