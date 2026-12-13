# Operation Honey Bee

Operation Honey Bee coordinates the Phoenix engineering effort, an attempt to develop a modernized 32-bit Windows 2000 through customizations built on top of existing unofficial patches and service packs.

This is a non-commercial hobby project by a retired software developer. The idea is to extend Windows 2000 rather than replace it. Phoenix builds on the work of BlackWingCat and the Windows 2000 community, adding original compatibility libraries, system utilities, development tools and, eventually, a Honey Badger desktop environment.

## Current progress

The first milestone was running unmodified 32-bit CPython 3.7.9 on Windows 2000 SP4 with BlackWingCat's extended kernel v3.0e. Six functional tests passed, including SQLite, threading and subprocesses.

![Python qualification](docs/screenshots/python-ucrt-result.png)

All public compatibility work is now coordinated here. The [campaign status](docs/STATUS.md) records SP5–SP10 progress, limitations and next qualification gates. The [SP5 qualification record](docs/sp5/QUALIFICATION.md) contains the independent baseline tests and installation evidence.

The [historical native synchronization and clock prototypes](extensions/README.md) are preserved here for research. The newer Phoenix/OS runtime and engineering experiments remain in a separate private source repository pending release review.

The long-term goal is a 32-bit Honey Badger/OS environment that runs Windows and Mellivora applications side by side, with a shared Burrows desktop. Physical PC installation is a goal; current qualification is in virtual machines.

## Getting started

1. Supply your own licensed English Windows 2000 Professional SP4 installation in an offline VM.
2. Obtain the [required inputs](inputs/README.md).
3. On a modern Linux host with Python 3.9+, 7-Zip (7z) and xorriso, build the installation media:
   `python3 tools/build_media.py --inputs inputs --output build/phoenix.iso`
4. Attach the ISO and follow the [installation guide](docs/INSTALL.md).

## A word of caution

Phoenix is experimental, unfinished and intended for hobbyists. Compatibility is not guaranteed, and updates may cause instability or data loss. Use an offline VM or expendable test machine, keep backups, and do not use it for production systems or sensitive data. Windows 2000 remains unsupported and insecure by modern standards.

Bring your own licensed copy of Windows 2000. No Windows installation media, keys, Microsoft binaries, third-party patch binaries or prebuilt guest disks are distributed. Third-party materials remain subject to their own terms.

[Installation](docs/INSTALL.md) | [Qualification results](docs/python-qualification.md) | [Third-party notices](docs/THIRD-PARTY.md) | [Milestone roadmap](docs/ROADMAP.md) | [Historical research roadmap](docs/EXTREME-NT5-ROADMAP.md) | [Campaign status](docs/STATUS.md)

## Acknowledgments

Credit where it is due. Phoenix would not be possible without the years of work put into unofficial updates, extended kernels, service packs and preservation by the Windows 2000 community.

Special thanks to [BlackWingCat](https://win2k.org/blog/category/english-version/) for the extended kernel, [Tomasz W. (tomasz86)](https://twilczynski.com/windows/updates/) for Windows 2000 update and preservation work, and everyone behind the unofficial service packs, update rollups and compatibility projects that have kept NT 5.0 useful long after official support ended. Thanks also to the CPython project and the maintainers of historical software archives.

Phoenix builds on that work; it does not claim it as its own. The [required inputs](inputs/README.md) identify the third-party packages used in the current experiments. Phoenix is independent and is not affiliated with Microsoft or the projects acknowledged here.
