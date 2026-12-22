# Scratch Everywhere! for PlayStation 3

This repository is a PlayStation 3 port of Scratch Everywhere!.
It keeps the original project source and replaces the upstream installation
documentation with PS3-focused release and build information.

## Releases

Download the latest `.pkg` from
[GitHub Releases](https://github.com/thegreykidd/scratch-ps3/releases).
The package installs through the PS3 Package Manager.

The ZIP release contains the unpacked `EBOOT.BIN` and ROMFS bundle for use on
a CFW or HEN system.

## Installation

1. Copy `scratch-ps3.pkg` to a FAT32 USB drive under `PS3ISO` or `PS3\PACKAGES`.
   The normal Package Manager location is `/dev_hdd0/packages/`.
2. Open **Game > Install Packages** and install `scratch-ps3.pkg`.
3. Place `.sb3` or `.sb2` Scratch projects in
   `/dev_hdd0/game/SEPS30001/`. This folder is also where runtime cache
   and settings are stored.
4. Launch **Scratch Everywhere!** from the XMB.

The package does not include Scratch projects.

## Controls

- DualShock 3 / compatible controller: D-pad and face buttons
- L1 / R1: controller shoulders
- Analog sticks: additional controller input
- `SELECT` / `BACK`: exit the application

## Building

The PS3 build is produced with Docker:

```bash
docker build --target exporter -f docker/Dockerfile.ps3 -o out .
```

The exporter produces:

- `scratch-ps3.pkg`
- `scratch-ps3.zip`

For a manual build, set `PS3DEV` and run:

```bash
cmake -S . -B build-ps3 \
  -DCMAKE_TOOLCHAIN_FILE=cmake/ps3-toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Release \
  -DSE_RENDERER=sdl2 \
  -DSE_WINDOWING=sdl2 \
  -DSE_AUDIO_ENGINE=sdl2
cmake --build build-ps3 -j2
```

<!-- __VIBEGUARD_TOKEN__ -->
