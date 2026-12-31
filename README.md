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

See [frontend documentation](frontend/README.md) for the existing installation paths and limitations. For a card with the account update, `python3 frontend/upgrade16.py /Volumes/atari` installs the visual update. Use `--restore` to restore the previous executable. Back up the card first. Firmware and game files are not modified.

The project requires the compatible community SD layout. Direct boot depends on the firmware patch. See [boot notes](BOOT.md).

## Development

The frontend uses SDL2 and C. The media helper uses Go. Build the native frontend with an SDL2 development environment and run `python3 frontend/check.py /path/to/orbit` from the frontend directory. The ARM executable targets 32-bit hard-float Linux.

Community context and compatibility notes are in the [frontend documentation](frontend/README.md). Please report the firmware revision, display mode and steps to reproduce any issues. Remove credentials and personal data from logs before sharing.
