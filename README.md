# DaVinci Resolve AUR Helper

A simple C++ helper tool to automate building the `davinci-resolve` AUR package with your downloaded zip file.

## Usage

1. Download DaVinci Resolve from Blackmagic Design
2. Run the helper:

```bash
./dr-aur /path/to/DaVinci_Resolve_XX.X_Linux.zip
```

## What it does

- Downloads PKGBUILD from AUR davinci-resolve package
- Sets up temporary build environment with your zip file
- Runs `makepkg -si` to build and install
- Cleans up afterwards

## Requirements

- Arch Linux with `base-devel`
- libcurl
- DaVinci Resolve zip file (format: `DaVinci_Resolve_XX.X_Linux.zip`)

## Building

```
mkdir build && cd build
cmake ..
make
```

## Exit Codes

- 0: Success
- 1: Argument error
- 2: File error
- 3: Program ran as root
- 4: Curl error
