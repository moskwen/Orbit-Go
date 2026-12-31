# Orbit Go

A lightweight game launcher for the Atari GameStation Go. Built for the handheld's 512 MB of RAM and community SD-card setup.

![Orbit library with original sample titles](frontend/orbit-preview.png)

## Features

- Game library with favorites, recent games, T9 search and controller profiles
- Five library layouts, 25 fonts and coordinated visual presets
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
