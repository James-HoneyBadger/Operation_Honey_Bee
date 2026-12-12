# HB Project Phoenix

An experimental Windows 2000 compatibility project, developed in the Project Phoenix lab (originally named Lazarus). The first milestone is unmodified 32-bit CPython 3.7.9 running on Windows 2000 SP4 with BlackWingCat's extended kernel v3.0e.

![Python qualification](docs/screenshots/python-ucrt-result.png)

Six initial functional tests passed: SQLite, SHA-256, zlib, threading, Unicode file operations and subprocesses.

## Getting started

1. Supply your own licensed English Windows 2000 Professional SP4 installation in an offline VM.
2. Obtain the exact [required inputs](inputs/README.md).
3. On a modern Linux host with Python 3.9+, 7-Zip (7z) and xorriso, run:
   `python3 tools/build_media.py --inputs inputs --output build/phoenix.iso`
4. Attach the resulting ISO and follow the [installation guide](docs/INSTALL.md).

This is a preliminary research release, not an OS distribution or supported security update. No Windows installation media, keys, Microsoft binaries, third-party patch binaries or prebuilt guest disks are distributed. The scripts build installation media locally. Keep the VM offline. Python 3.7 is also end-of-life.

[Qualification evidence](docs/python-qualification.md) | [Installation](docs/INSTALL.md) | [Third-party notices](docs/THIRD-PARTY.md)

Thanks to BlackWingCat, the Windows 2000 preservation community and the CPython project. Phoenix is not affiliated with Microsoft or those projects.

## Experimental native extensions

[Extreme NT 5.0 roadmap](docs/EXTREME-NT5-ROADMAP.md) | [Native synchronization prototype](extensions/README.md)
