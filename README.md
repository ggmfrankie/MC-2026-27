# mspm0-open - A framework for the TI MSPM0G microcontroller

mspm0-open provides necessary files and infrastructure to develop embedded
applications on TI's Tiva MSPM0G series microcontrollers. It follows a keep-it-simple
paradigm, trying to avoid unneccesary abstraction.

* Make-based build process
* Custom linkerfile
* Custom device header with CMSIS-style register definitions
* Custom per-project startup code
* Syscall stubs for newlib (`--specs=nosys.specs`)
* System clock configuration API
* LSP and Debug configuration for code editors and IDEs

## Documentation

-> An installation guide is available in [`doc/install.md`](doc/install.md).

-> Explanation of projects and instructions for building, flashing and
debugging can be found in [`doc/build.md`](doc/build.md).