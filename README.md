# Orbit Go

A lightweight game launcher for the Atari GameStation Go. Built for the handheld's 512 MB of RAM and community SD-card setup.

![Orbit library with original sample titles](frontend/orbit-preview.png)

## Features

- Game library with favorites, recent games, T9 search and controller profiles
- Five library layouts, 25 fonts, coordinated visual presets and three list densities
- Video Studio with stretched, 4:3, 8:7, vertical 3:4 and 16:9 options, plus original graphite, neon and amber bezels
- Expanded menu translations in five languages, with English, Spanish, French and German options
- Arcade Explorer filters for spinner, paddle, trackball, vertical and pinball
- Compact MAME control lookup covering 454 machine identifiers, including clones
- Wi-Fi recovery attempts using the existing firmware configuration
- Local artwork and video previews, with original system illustrations when covers are missing
- RetroArch Net routing, ARMv7 core catalog, FBNeo and pinball collections
- On-device media tools and ScreenScraper account entry

## Status

Experimental. Desktop rendering and automated navigation tests pass. Hardware validation of the latest visual update is pending. ScreenScraper application credentials have been requested and are not yet available. The existing Libretro media tools remain available.

## Installation

The complete local distribution includes the RetroArch Net 1.22.2 ARMv7 payload and its corresponding source. Extract the archive on your computer and run

```sh
python3 install-collection.py /Volumes/atari
```

To restore the previous RetroArch configuration and frontend executable, run

```sh
python3 install-collection.py /Volumes/atari --restore
```

Back up the card first. The installer checks the payload checksum and supported frontend version. It preserves games, saves and existing cores. A fresh frontend restore reverts the launch script and removes its launch trigger, while retaining the OrbitUI backup files. The repository contains source and installer scripts. A separately supplied payload directory containing `retroarch-net` and `SHA256SUMS.json` is required to install from source. See `source/BUILD.md` in the complete distribution for build instructions.

The RetroArch core downloader uses a community ARMv7 catalog. Availability and ABI compatibility vary by core. The bundled executable and gamepad mappings still need validation on the device. See [frontend documentation](frontend/README.md) for other installation paths and limitations.

The project requires the compatible community SD layout. Direct boot depends on the firmware patch. See [boot notes](BOOT.md).

## Development

The frontend uses SDL2 and C. The media helper uses Go. Build the native frontend with an SDL2 development environment and run `python3 frontend/check.py /path/to/orbit` from the frontend directory. The ARM executable targets 32-bit hard-float Linux.

Community context and compatibility notes are in the [frontend documentation](frontend/README.md). Please report the firmware revision, display mode and steps to reproduce any issues. Remove credentials and personal data from logs before sharing.

## Controls and network

L/R switches library sections, including Settings. Up/down changes the selection. Within dialogs and Appearance, L/R retains the contextual controls shown on screen. Recent games
shows the most recently launched titles. Open Settings → Arcade Explorer to
filter the library, or use Control Studio to override a game’s controls.

The control lookup was generated from a legacy MAME listxml file. It contains
machine identifiers and control/orientation facts. Matching requires MAME
short filenames. A MAME control type is a hint and does not guarantee FBNeo
compatibility or the correct physical mapping. Regenerate the table with
`python3 frontend/build-arcade-controls.py /path/to/mame.xml`. See the
[MAME input documentation](https://docs.mamedev.org/techspecs/inputsystem.html).

Orbit attempts Wi-Fi recovery when wlan0 has no link and IPv4 address. It
reuses the firmware’s saved configuration when available and checks again
once per minute while Orbit is running. Create `wifi-watch.off` in
`bin/OrbitUI` to disable automatic recovery. The status icon indicates a local
link, not internet access. Hardware validation is still required.

For boot-time Wi-Fi, Orbit waits for wlan0 and can invoke the firmware's
S66load_wifi_modules script once if the interface is absent. Recovery
also checks for a default route. This is experimental and requires testing
on the device. No firmware files are modified on the SD.

Video Studio applies gameplay settings when launching through Orbit. Bezel support depends on the RetroArch video and overlay drivers and the device firmware. Hardware validation is pending.
