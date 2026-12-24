# Project Brassyn

**Forged in the millennium.**

*An independent, noncommercial historical computing experiment for Windows 2000, formerly Operation Honey Bee.*

**Project Brassyn is a personal hobby and preservation/research project. It is not a commercial product and will never be sold, monetized, or commercialized by its maintainer.** No payment, subscription, paid support, or commercial distribution is offered. It is not an official Microsoft service pack, a replacement Windows distribution, or a supported operating system. Use it for offline experimentation with your own legally obtained Windows 2000 media and prerequisites.

This statement describes the maintainer's project intentions; it does not add a noncommercial restriction to MIT, GPL-3.0-only or CC BY 4.0 grants, or change any third-party rights. See [licensing and provenance](NOTICE.md) and the [file and dependency inventory](docs/LICENSING.md).

What if the 32-bit Windows 2000 Professional platform had continued evolving long after 2000? Project Brassyn explores that alternative history through original compatibility libraries, native tools and carefully qualified extensions. Its identity takes inspiration from millennial computing and steampunk craftsmanship: solid machinery, familiar interfaces and practical engineering.

[Roadmap](docs/ROADMAP.md) · [Current status](docs/STATUS.md) · [Installation](docs/INSTALL.md) · [Source releases](https://github.com/James-HoneyBadger/Project_Brassyn/releases)

The rename is a continuation of the same project, not a fresh start. Historical source, release tags, screenshots, utility names and qualification records retain their original identifiers where needed for reproducibility.

Bash compiles hello.c with GCC and runs honey.exe beside the Windows 2000 SP4 About dialog (historical evidence retained locally)

**GNU Bash 3.1.23 and GCC 4.6.3 (prerelease) on Windows 2000 Professional SP4.** I compiled a 32-bit Win32 program from Bash and ran it on the Dell’s KVM guest. The program queried Windows for its version. You can see the same build number in the About dialog.

Project Brassyn is my experiment in seeing how far I can take 32-bit Windows 2000 while keeping its existing applications working. I’m a retired application developer, and I do this for fun.

I started with Windows 2000 Professional SP4, community updates and BlackWingCat’s extended kernel. I’m adding my own compatibility libraries and desktop utilities, along with tools I like using on Unix. If a new feature breaks an old Windows application, that’s a bug to investigate.

This is the operating system research project, not the application portfolio. [HB Windows 2000](https://github.com/HoneyBadgerUniverseLLC/HB_Windows_2000) is the companion project for developing and porting native Windows 2000 applications, including Time Warp 2000 and TesseraGrid Classic. Project Brassyn works on the environment those applications run in: compatibility, runtime extensions, system utilities and development tools. The application portfolio retains its Windows 2000 SP4 baseline; Project Brassyn is a separate experimental environment.

> **Because it works.**<br>
> Complaints will be mapped to /dev/null.
>
> — James Temple, Chief Heretic<br>
> Personal historical computing project 🦡

## GitHub over COM1

I cloned [Time Warp 2000](https://github.com/HoneyBadgerUniverseLLC/Time_Warp_2000)
from GitHub on a Windows 2000 VM with no network card. Git 1.7.9 ran
on Windows 2000. The Dell running Debian handled HTTPS over a serial relay.

Git cloning Time Warp 2000 through COM1 on Windows 2000 (historical evidence retained locally)

[How it worked, with the C helper and Python relay](tools/hive/serial-clone/)

## Road to SP7

The SP labels below are Brassyn research milestones, not official Microsoft service packs. SP5 remains the stable source-release baseline; SP6 is a published source-only developer preview. SP7 is the final design milestone: an experimental development toolkit for offline Windows 2000.

| Milestone | Engineering objective |
| --- | --- |
| SP6 | Original Phoenix runtime, diagnostics, servicing and SDK infrastructure |
| SP7 | Hardware and driver research, language tools and web/runtime experiments |

The [full milestone roadmap](docs/ROADMAP.md) defines the scope, ordering and validation requirements. A working prototype or successful host compilation is not equivalent to qualification on an actual Windows 2000 guest.

## Current progress (December 23, 2026)

| Milestone | Recorded results |
| --- | --- |
| SP5 compatibility baseline | Complete staged reinstall from a checksum-verified pristine SP4 baseline; extended kernel v3.0e registered; native probes 9/9 on four runs (including recovery); Python 3.7.9 tests 6/6 twice; final checkpoints verified. Source recipe approved for release. |
| Native development tools | MSYS Bash 3.1.23, GCC 4.6.3 (prerelease), GNU Make and nano 2.5.3 demonstrated on Windows 2000 SP4. A native 32-bit Win32 executable was compiled and run from Bash. Seven additional GNU utilities passed earlier smoke tests. |
| Desktop utilities | [Honey Bee Files, the shell launcher and HB/3090](tools/hive/) ran on the extended-kernel guest. These are optional add-ons. |
| SP6 native runtime | Developer preview; 193/193 earlier regression suite executions across UP/SMP testing, with 800 measured resource-exercise rounds and four simulated recovery groups. Separate December 19 qualification added 500 measured resource rounds, 12/12 I/O contract checks and focused offline installation/reboot/recovery evidence. The December 22 hosted R6 build/package checks passed, including a new isolated build using only 67 maintainer-authorized source paths and compilation of lab-only fixtures. Separate December 20–21 guest qualification expanded the I/O checks to 22/22, repeated the 500-round resource test, and exercised reboot, native Notepad/Calculator, recovery and sandbox fixtures. All 82 engineering paths match the native-tested snapshot by blob and mode. An independent SP5-chain backup restoration passed checksum, disk-structure and virtual-content comparison; restored-copy guest boot is still pending. [SP6 R6 source-only developer preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223) was published December 23 after all source digests and archive integrity were verified. Acer native regression, endurance, reboot/resource, sandbox and exit-status checks independently passed. See the [campaign status](docs/STATUS.md) for exact scope. |
| SP7 experimental toolkit | Python 2.7.3 and Perl 5.12.3 installation/extraction and runtime tests, 20/20 GNU utility checks, bounded JavaScript, Lua 5.5.1 extended 8/8, and 14/14 selected hardware API checks passed in actual offline Windows 2000 guests. See [installation](docs/sp7/INSTALL.md) and [qualification and screenshots](docs/sp7/QUALIFICATION.md). The combined smoke run returned exit 0, including three driver lifecycle cycles. No modern HTML engine or broad driver replacement is included. |

**Stable source release:** [SP5 v0.1.0](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/v0.1.0). **Published prerelease:** [SP6 R6 source-only developer preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223). **SP7:** [corrected source-only experimental toolkit](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp7-20261224-licensing-correction) · [Installation](docs/sp7/INSTALL.md).

[Dedicated SP6 source ZIP](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp6-r6-dev-preview-20261223/Project-Brassyn-SP6-R6-source.zip) and [SHA-256 checksum](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp6-r6-dev-preview-20261223/SHA256SUMS). The dedicated SP6 archive contains 67 authorized GPL-3.0-only project source files and five supporting license, manifest and documentation files. GitHub-generated source archives refer to the public repository baseline, not this payload. No generated binaries, proprietary input packages, Windows media, guest images or private engineering history are distributed.

 The December 19 clean-install rehearsal, reboot, selected version checks and focused checkpoint recovery passed. The historical reference checksum discrepancy remains unresolved for a distinct older disk. The GNU tools are not included in this SP5 recipe.

**December 17 platform update:** An Intel MacBook Pro running MX Linux became an x86_64 laboratory host for recovered Windows 2000 guests. The previous Dell/Debian KVM results and screenshots remain valid historical evidence, not claims about the current host. The offline recovered Phoenix QA-010 guest completed 186 passing five-minute samples, with native probes 9/9 and Python checks 6/6 per sample (2,790 checks in total), over approximately 15 hours 25 minutes of guest elapsed time. It was shut down cleanly by request; the original CleanQA A/B disks were not recovered, and this does not qualify a new SP5 release. See the [canonical status](docs/STATUS.md) and [SP5 qualification log](docs/sp5/QUALIFICATION.md).

**December 19 reconstruction:** All eight archived inputs matched the original manifest; the local ISO was rebuilt and all 20 host tests passed on both macOS and Linux. An isolated Debian/KVM guest recreated all seven stages, including the documented vendor IE6 QFE extraction-path correction. The finished guest and recovery overlay shut down cleanly. All nine final disk/media checksum records matched. An unknown virtual hardware prompt remains a non-blocking lab limitation; the source release does not include bundled GNU tools. See the [reconstruction record](docs/sp5/QUALIFICATION.md#clean-install-reconstruction-2026-12-19).

**Hobby-project QA:** targeted smoke tests and representative application checks; optional future endurance testing is capped at two hours. Prior passing results are reused rather than repeating extensive test campaigns.

[SP5 qualification and screenshots](docs/sp5/QUALIFICATION.md) | Python test evidence (historical evidence retained locally) | [Campaign status](docs/STATUS.md) | [Milestone roadmap](docs/ROADMAP.md)

The [historical native synchronization and clock prototypes](extensions/README.md) are preserved here for research. The approved SP6 source subset is available through its dedicated release archive. Remaining engineering source and private evidence remain outside the publication scope.

The design goal is a qualified, practical 32-bit Windows 2000 environment with the SP7 development tools and compatible native applications. Current qualification is in offline virtual machines.

## Honey Bee desktop tools

I wanted a quick way to see what was filling the disk and to check
that a copied file really matched the original. **Honey Bee Files**
ranks the largest files, searches file contents, compares two files
and verifies a new copy without overwriting an existing destination.

Honey Bee Files ranking eight files by size on Windows 2000 (historical evidence retained locally)

The Honey Bee Console (historical evidence retained locally) opens CMD,
MSYS or Cygwin with a separate search path for each shell. HBVER reports
the Windows build and runtime versions.

For old times' sake, HB/3090 (historical evidence retained locally)
runs a simulated JES job alongside a real clock and memory display.
The Complaint Department accepts input. F4 discards it.

[Source, build instructions and test results](tools/hive/) · File search screenshot (historical evidence retained locally)

## The Unholy Union of Windows and Unix(ish)

**Windows on the desktop. Unix at the command line. Honey Badger under the hood.**

Here’s the build shown above. I used MSYS Bash and a 32-bit MinGW-w64 toolchain.
The resulting executable also runs from CMD. I tested GNU Make separately.
GNU nano 2.5.3 also runs on Windows 2000 SP4 with the extended kernel (historical evidence retained locally).

```bash
cd /c/HBDev/demo
gcc hello.c -o honey.exe
./honey.exe
```

These tools were installed separately on the test VM. The earlier SP7 smoke tests cover seven utilities
on the tools CD (`grep`, `sed`, `sort`, `wc`, `cat`, `ls` and `diff`).
The SP5 installation doesn't include this toolset.

### Where Cygwin fits

The original MSYS runtime grew out of [Cygwin](https://www.cygwin.com/).
In the demo, MSYS gives Bash its Unix-like environment. MinGW-w64 builds
`honey.exe` as a native Win32 program. You can close Bash and run it from CMD.

I installed 32-bit Cygwin 1.7.17-1 with Bash 4.1.10 in its own directory
on the Dell's Windows 2000 SP4 guest. The same machine still runs MSYS
Bash and native CMD. All three passed the launcher check (historical evidence retained locally).

The Cygwin script tested `cat`, `ls`, `grep`, `sed`, `sort`, `diff` and
`wc`, including a Windows path containing a space. One cmd.exe memory
error during installation remains unexplained. The historical package
index lacked a verified signature. [Test details and limitations](tools/hive/README.md#dell-kvm-results-december-14-2026).

Git 1.7.9 now runs on the Windows 2000 guest. I committed a file, cloned the repository and restored it from a Git bundle. [Test and build notes](tools/hive/plus/)

Git on Windows 2000 (historical evidence retained locally)

### DOS and Unix commands, side by side

**Why? HB said so.**

The goal is a practical Unix-like command set alongside native Windows commands.
Keep `dir`, `copy`, `del`, `type`, `findstr` and existing batch files working.
Add the full GNU Coreutils suite wherever Windows 2000 supports the
operation, plus the familiar tools around it. The examples below are a
starting point for compatibility testing.

| Task | Unix commands planned |
| --- | --- |
| Files and directories | `ls cp mv rm mkdir rmdir touch ln pwd basename dirname realpath stat file tree` |
| Search and pipelines | `find xargs locate grep sed awk cut paste tr sort uniq tee wc head tail strings` |
| Reading and editing | `cat less more nano pico vi diff cmp patch dos2unix unix2dos` |
| Disks and archives | `df du tar gzip gunzip bzip2 xz zip unzip` |
| Shell and scripting | `bash sh env printenv which whereis alias history man printf test seq date sleep time watch` |
| Processes and system information | `ps top kill nice uptime uname hostname whoami id free` |
| Networking and transfers | `ping traceroute nslookup dig netstat curl wget ssh scp sftp rsync` |
| Checksums and encoding | `cksum md5sum sha1sum sha256sum base64 od hexdump` |
| Development | `make gcc g++ gdb ar as ld nm objdump strip git` |

For commands tied to Linux internals, document the Windows behavior
and any unsupported options. A permissions command such as `chmod`
must report when it cannot apply the requested change.

### Planned standard installation

- Install the utilities in `C:\GNU\bin` and append it to the system
  `PATH`. Keep Windows commands such as `find` and `sort` first in CMD.
  Let Bash prefer the Unix versions. In CMD, provide explicit names
  such as `gfind` and `gsort` for the Unix tools. For example, keep
  `find "error" build.log` working and use `gfind . -name "*.c"` to
  list C sources. Test both commands in an ordinary batch file.
- Include nano with a `pico` shortcut, plus less, which, awk, wget,
  tar, gzip, zip and unzip.
- Provide Bash alongside CMD, Make and a 32-bit GCC toolchain for native
  Win32 programs. Include Python, Perl, Lua and JavaScript as each runtime
  passes its compatibility tests.

Before calling the tools built in, test a clean install and an upgrade.
Eject the CD, reboot, check all three shells, save a file with the editor
and run the build above. Repeat after updates and verify that removing
the tools preserves the user's existing PATH entries.

## Getting started

1. Supply your own licensed English Windows 2000 Professional SP4 installation in an offline VM.
2. Obtain the [required inputs](inputs/README.md).
3. On a modern Linux host with Python 3.9+, 7-Zip (7z) and xorriso, build the installation media:
   `python3 tools/build_media.py --inputs inputs --output build/honey-bee.iso`
4. Attach the ISO and follow the [installation guide](docs/INSTALL.md).

## A word of caution

Project Brassyn is experimental, unfinished and intended for hobbyists. Compatibility is not guaranteed, and updates may cause instability or data loss. Use an offline VM or expendable test machine, keep backups, and do not use it for production systems or sensitive data. Windows 2000 remains unsupported and insecure by modern standards.

Bring your own licensed copy of Windows 2000. No Windows installation media, keys, Microsoft binaries, third-party patch binaries or prebuilt guest disks are distributed. Third-party materials remain subject to their own terms.

[Installation](docs/INSTALL.md) | [Qualification results](docs/python-qualification.md) | [Third-party notices](docs/THIRD-PARTY.md) | [Milestone roadmap](docs/ROADMAP.md) | [Campaign status](docs/STATUS.md)

## Acknowledgments

Project Brassyn depends on the years of work put into unofficial updates, extended kernels, service packs and preservation by the Windows 2000 community.

Special thanks to [BlackWingCat](https://win2k.org/blog/category/english-version/) for the extended kernel, [Tomasz W. (tomasz86)](https://twilczynski.com/windows/updates/) for Windows 2000 update and preservation work, and everyone behind the unofficial service packs, update rollups and compatibility projects that have kept NT 5.0 useful long after official support ended. Thanks also to the CPython project and the maintainers of historical software archives.

Thanks to the [Cygwin developers](https://www.cygwin.com/) for bringing a POSIX environment to Windows and to the MSYS maintainers for adapting that work for use with native Windows tools. The [GNU](https://www.gnu.org/) and [MinGW-w64](https://www.mingw-w64.org/) teams made the Bash and GCC demonstration possible.

The [required inputs](inputs/README.md) identify the third-party packages used in the current experiments. Project Brassyn is independent of Microsoft and the projects acknowledged here.

## Complaint Department

Historical discussion image omitted; the project exists for fun, not commercial purposes.

## Licensing

Original public lab scripts and tests are MIT; original research documentation is CC BY 4.0, subject to the scoped exclusions. See [NOTICE.md](NOTICE.md).
