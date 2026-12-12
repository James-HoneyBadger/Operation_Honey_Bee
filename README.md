# HB Project Phoenix

Project Phoenix is an effort to develop a modernized 32-bit Windows 2000 through customizations built on top of existing unofficial patches and service packs.

The idea is to extend Windows 2000 rather than replace it. Phoenix builds on the work of BlackWingCat and the Windows 2000 community, adding original compatibility libraries, system utilities, development tools and, eventually, a Honey Badger desktop environment.

## Current progress

The first milestone was running unmodified 32-bit CPython 3.7.9 on Windows 2000 SP4 with BlackWingCat's extended kernel v3.0e. Six functional tests passed, including SQLite, threading and subprocesses.

![Python qualification](docs/screenshots/python-ucrt-result.png)

Original Phoenix synchronization and clock libraries, along with an API inspector, are being developed and tested on the [research branch](https://github.com/James-HoneyBadger/HB_Project_Phoenix/tree/research/extreme-nt5).

The long-term goal is a 32-bit Honey Badger/OS environment that runs Windows and Mellivora applications side by side, with a shared Burrows desktop. Physical PC installation is a goal; current qualification is in virtual machines.

## Getting started

1. Supply your own licensed English Windows 2000 Professional SP4 installation in an offline VM.
2. Obtain the [required inputs](inputs/README.md).
3. On a modern Linux host with Python 3.9+, 7-Zip (7z) and xorriso, build the installation media:
   `python3 tools/build_media.py --inputs inputs --output build/phoenix.iso`
4. Attach the ISO and follow the [installation guide](docs/INSTALL.md).

Phoenix is experimental. It does not make Windows 2000 a supported or secure modern operating system. Keep the test environment offline. No Windows installation media, keys, Microsoft binaries, third-party patch binaries or prebuilt guest disks are distributed.

[Installation](docs/INSTALL.md) | [Qualification results](docs/python-qualification.md) | [Third-party notices](docs/THIRD-PARTY.md) | [Development roadmap](https://github.com/James-HoneyBadger/HB_Project_Phoenix/blob/research/extreme-nt5/docs/EXTREME-NT5-ROADMAP.md)

Thanks to BlackWingCat, the Windows 2000 preservation community and the CPython project. Phoenix is not affiliated with Microsoft or those projects.
