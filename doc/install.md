# Installation Guide

The following section provides instructions to set up tools and environment
to work with mspm0-open based projects.

In order to build and flash, you need `arm-none-eabi-gcc` (compiler tools),
`make` and `openocd` installed and on `$PATH`.

Source code editing can be done with any editor of your choice. _Visual Studio
Code_ (or _VSCodium_) allows integrated flashing and debugging through the
_Cortex-Debug_ extension.

## Installation on Windows
A simple way to install everything is to grab the latest
releases from https://github.com/xpack-dev-tools:

* `arm-none-eabi-gcc` is the compiler toolchain including `gdb` and `newlib`.
* `openocd` is the latest release of the open on-chip debugger software.
* `windows-build-tools` includes `make` along with some utilities.

Download each of the release-tagged archives, extract them to a location of your
choice and add their respective `bin` directories to `$PATH`.

__Note__: Choose a location with a simple path, ideally without spaces or 
non-standard characters. Examples: `C:\Tools` or `C:\Users\<your user>\Tools`.

* MSPM0 XDS110 Debug Probe Driver
Download from https://software-dl.ti.com/ccs/esd/cloud/driver_pkg/index.html .
Extract and install via Device Manager.



## Installation on Linux
Install via your distribution's package manager.

### Arch (and derivatives)
```
# pacman -S arm-none-eabi-gcc openocd make
```
Most certainly, `make` is already installed as part of `base-devel`.
VSCode is available from the AUR (`visual-studio-code-bin`).

### Ubuntu
```
# apt install gcc-arm-none-eabi newlib-arm-none-eabi gdb-multiarch openocd make
```

## Installation on Mac OS
TBD.

## Visual Studio Code Extensions

Install the following extensions from the _Extensions_ pane in VSCode.

* Cortex-Debug (marus25.cortex-debug)
* C/C++ (ms-vscode.cpptools)
* ARM Syntax Highlighting (dan-c-underwood.arm)

These provide code completion and analysis, syntax highlighting and integration
of debugging tools for ARM devices.