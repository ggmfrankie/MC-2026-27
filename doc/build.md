# Flashing, Building and Debugging Guide

## Structure

Projects are individual firmware programs that are built using their respective
sources and the common sources from the repository. The projects live in the
`projects` subdirectory.

## Projects

A project (e.g. `projects/helloworld`) contains at least a `src` subdirectory 
containing all sources and a minimal `Makefile` that at least includes the
top-level `build.mk`.

```Makefile
SDKDIR= ../..
include $(SDKDIR)/build.mk
```

## Building

Building a project is done by executing `make` in the directory where the 
`Makefile` is.

Open a Terminal, navigate to the location of the project and run `make`.

```bash
cd path/to/repo/projects/helloworld
make
```
This will create a `build` subdirectory containing the binary `boot.elf` along
with the object files.

__Note__: If you use VSCode's integrated terminal, it opens already at the 
correct location (you project directory).

To remove build output, either delete the `build` subdirectory or run:

```bash
make clean
```
To do a clean rebuild (build all sources from scratch) in one step, run:

```bash
make clean all
```
## Flashing and Debugging

Flashing and debugging the device works through the GNU debugger (`gdb`) and
`openocd` as debug server. When using VSCode, `openocd` and `gdb` are handled
automatically by the _Cortex-Debug_ extension (see next section). Using it
manually or from within a script is also possible.

### From within VSCode (Cortex-Debug extension)
__Note__: This guide assumes you are using VSCode with the Cortex-Debug
extension, which will handle launching automatically. Instructions how to flash
the device manually are given in the next section.

When the build has succeeded (no compiler errors, verify if `boot.elf` exists),
you can start a debugging session from VSCodes _Debug_ pane which will 
flash `boot.elf` to the device and attach the debugger.

Select 'Cortex-Debug' from the drop-down (it should be selected by default) and
click the little 'Play' symbol.

VSCode's debug UI will then appear and feature the common debug controls (Run,
Pause, Step, ...).

To stop debugging, just hit the Stop icon which will end the session.

### Manually from the command line (OpenOCD and gdb)
You can launch OpenOCD by opening a terminal, navigate to the root directory
of this repo and run:

```bash
openocd -f scripts/mspm0_dbg.cfg
```

Keep this terminal and open another one.

The GDB script `scripts/launch.gdb` already contains a series of GDB
commands that connect to OpenOCD, flash and reset the target. Launch GDB with
the following command from within the project directory:

```
gdb -x ../../scripts/launch.gdb build/boot.elf
```
If you do not have gdb-multiarch installed (commonly the case on Windows) use

```
arm-none-eabi-gdb -x ../../scripts/launch.gdb build/boot.elf
```

For debugging commands, refer to GDB's documentation.

