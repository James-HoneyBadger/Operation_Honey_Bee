# HB Brassyn

<!-- hbu-portfolio-badges -->
[![Release](https://img.shields.io/github/v/release/James-HoneyBadger/Project_Brassyn?include_prereleases)](https://github.com/James-HoneyBadger/Project_Brassyn/releases) [![License](https://img.shields.io/github/license/James-HoneyBadger/Project_Brassyn)](https://github.com/James-HoneyBadger/Project_Brassyn/blob/main/LICENSE-CC-BY-4.0)
<!-- /hbu-portfolio-badges -->

[Project Wiki](https://github.com/James-HoneyBadger/Project_Brassyn/wiki)

**Forged in the millennium.**

An independent, noncommercial historical computing experiment for **Microsoft Windows 2000 Professional (32-bit, NT 5.0)**.

[Latest SP7 source release](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp7-20261224-licensing-correction) · [Get started](docs/sp7/INSTALL.md) · [Test results](docs/sp7/QUALIFICATION.md) · [Licensing](docs/LICENSING.md)


**[Watch the SP7 showcase on YouTube](https://youtu.be/sG0MQ_wI6y8)** · **[Download the SP7 video showcase (MP4, 8:30, 1080p)](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp7-20261224-licensing-correction/Project-Brassyn-SP7-Showcase.mp4)** — the direct MP4 download is ad-free; the showcase features actual offline Windows 2000 screen recordings featuring Lua terrain, standalone JavaScript, Python ray tracing, numerical models, fractals, image processing and GNU tools. The original demonstration programs were built separately for the showcase and are not bundled SP7 features. No account required.
![HB Brassyn desktop with the HB/3090 operator station, native Win32 Mandelbrot Explorer, file utility and system panel](docs/sp7/screenshots/desktop-applications.png)

*HB Brassyn in action on December 24, 2026: live HB utilities and a native Win32 graphics demo running on Windows 2000.*

## What is HB Brassyn?

I'm a retired application developer who still enjoys tinkering with old computers. HB Brassyn asks a simple question: how far can I extend Windows 2000 as a useful programming and experimentation environment without turning it into something else?

It starts with a licensed Windows 2000 Professional SP4 installation, independently obtained community compatibility updates and BlackWingCat's extended kernel. I add my own compatibility research, small native utilities and a toolkit of separately licensed programming languages and Unix-style tools.

**HB Brassyn is a personal hobby and historical preservation/research project. Brassyn itself will always remain free and noncommercial.** As its maintainer, I will never sell the project, charge for its source releases or documentation, offer paid editions or subscriptions, or provide paid support.

Videos and other educational material about Brassyn are separate from the software project. They may earn YouTube advertising revenue or other platform-provided creator revenue. That does not commercialize Brassyn itself, change its licensing, or place any of the project's source, documentation or releases behind a paywall.

Brassyn is not a replacement Windows distribution, an official Microsoft service pack or an attempt to make an unsupported operating system safe for modern internet use.

## What's available

| Milestone | What it does | Release |
| --- | --- | --- |
| SP5 | Reconstructs the experimental compatibility baseline on a licensed SP4 guest, including the separately obtained extended kernel and a Python 3.7.9 compatibility probe | [v0.1.0 source recipe](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/v0.1.0) |
| SP6 | Original Phoenix runtime and compatibility research, synchronization and clock prototypes, API inventory, diagnostics and temporary telemetry driver | [R6 source-only developer preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223) |
| SP7 | A practical offline development toolkit: Python, Perl, Lua, standalone JavaScript, Unix-style utilities and hardware API research | [SP7 source release](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp7-20261224-licensing-correction) |

The SP numbers are HB Brassyn research milestones, not Microsoft service packs. SP7 completes the original experimental toolkit milestone. SP6 remains a developer preview; neither is a production-grade operating system or a complete kernel replacement.

## SP7: a programming toolbox for NT 5.0

| Component | What works in the test guest |
| --- | --- |
| Python 2.7.3 | x86 MSI installation and administrative extraction; both runtimes execute language assertions |
| Strawberry Perl 5.12.3.0 | Runtime extraction; arithmetic, arrays, regular expressions and hashes |
| Lua 5.5.1 | Cross-built native executable; arithmetic, tables, closures and pattern matching |
| Duktape 2.7.0 / PHXJS | Standalone bounded JavaScript evaluation with JSON, arrays, closures, regex and typed arrays |
| GNU-style command-line tools | 20 selected utilities, checked for representative output or file operations |
| Hardware and driver research | 14 selected API checks and three temporary SP6 telemetry-driver lifecycle cycles |

Duktape provides a standalone JavaScript API, **not a browser or a modern HTML engine**. Its resource bounds are experimental, not an untrusted-code security sandbox.

The GNU utility set is `cat`, `cut`, `diff`, `find`, `grep`, `head`, `ls`, `mkdir`, `mv`, `rm`, `sed`, `sort`, `tail`, `tee`, `tr`, `uniq`, `wc`, `xargs`, `gzip` and `tar`. Use explicit paths alongside native Windows commands rather than overwriting system utilities.

These are historical, separately licensed tools selected for compatibility, not newly written ports of the languages themselves.

## Other experiments worth exploring

- **Native Win32 programming:** historical MSYS Bash, GCC 4.6.3 prerelease, GNU Make and nano 2.5.3 ran on Windows 2000. A native 32-bit executable was built from Bash and run from CMD.
- **Multiple shells:** earlier demonstrations used native CMD, MSYS and separately installed Cygwin, with isolated search paths and a native launcher. See [tools and test notes](tools/hive/README.md), including the unresolved historical Cygwin installation error.
- **Honey Bee desktop utilities:** file search, size ranking, verified copying, shell launcher, version reporting and a little simulated JES console called HB/3090. [Source and build instructions](tools/hive/).
- **Git over COM1:** Git 1.7.9 on an offline guest cloned a repository using a serial relay to a Linux host that handled HTTPS. No guest network card required. [Serial relay experiment](tools/hive/serial-clone/).
- **Phoenix prototypes:** app-local synchronization and monotonic clock APIs, along with native API inventory. [Historical source](extensions/README.md).

These earlier demonstrations are separate from the SP7 installation. They are not bundled in its local toolkit ISO and are not claims that every GNU or Win32 application works.

## Getting started

You need a **licensed English Windows 2000 Professional SP4 installation**, an offline disposable VM with a clean snapshot, and a modern Linux build host.

1. Obtain the SP5 source recipe and its separately supplied [prerequisites](inputs/README.md). Follow the [SP5 installation guide](docs/INSTALL.md) to establish the compatibility baseline.
2. Download the [SP6 R6 source preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223) and build its temporary telemetry driver and test utility using the included instructions.
3. Download the [SP7 source ZIP](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp7-20261224-licensing-correction/Project-Brassyn-SP7-source.zip) and [SHA256SUMS](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp7-20261224-licensing-correction/SHA256SUMS). Verify the archive, then extract it.
4. Obtain the five external SP7 inputs listed in the [SP7 installation guide](docs/sp7/INSTALL.md). Install the documented host build tools.
5. Build your local toolkit ISO, attach it to the offline guest, and run the provided batch file. The guide explains each step, where the tools are installed and how to use them.

On the Linux host:

```sh
sha256sum -c SHA256SUMS
# From the extracted SP7 source directory, after obtaining the inputs:
./sp7/build-local.sh /path/to/inputs /path/to/sp6/build /path/to/brassyn-sp7.iso
```

In the guest, run `D:\SP7RUN.BAT` (adjust the CD drive letter if necessary) on a clean snapshot. Look for `SP7_COMBINED_EXIT=0`.

Follow the full instructions rather than installing onto a live or previously modified system. Do not redistribute the locally assembled ISO.

## What was actually tested?

The combined SP7 smoke test ran on actual 32-bit Windows 2000 Professional in an offline KVM guest hosted by the Acer Debian machine. The results were:

- Python installation, extraction and runtime assertions: **PASS**
- GNU utilities: **20/20 PASS**
- Perl installation/extraction and runtime checks: **PASS**
- Bounded standalone JavaScript: **PASS**
- Extended Lua assertions: **8/8 PASS**
- Hardware API probes: **14/14 PASS**
- Three temporary telemetry-driver lifecycle cycles: **PASS**
- Combined exit status: **0**

[Combined smoke-test screenshot](docs/sp7/screenshots/combined-pass.png) · [GNU utility checks](docs/sp7/screenshots/gnu.png)

## A little life on the desktop

![Windows 2000 WordPad alongside a zoomed native Win32 Mandelbrot rendering](docs/sp7/screenshots/wordpad-fractal.png)

*WordPad alongside the native Mandelbrot Explorer demonstration. The graphics demo was built separately to illustrate live Win32 applications; it is not part of the SP7 source package.*

The source build recipe was also exercised successfully. Compiler-dependent binaries may differ from the original lab payload; reproducibility and bit-identical output are not claimed. The rebuilt media was not given a second guest test. No new functional testing was needed for the documentation-only update.

[Full SP7 qualification and serial log](docs/sp7/QUALIFICATION.md) · [SP5 reconstruction and results](docs/sp5/QUALIFICATION.md) · [Detailed research status](docs/STATUS.md) · [Research roadmap](docs/ROADMAP.md)

## Limitations and safety

Windows 2000 is long unsupported. Use a disposable offline VM, keep snapshots, and do not use it for production, sensitive information or modern internet browsing.

- No modern browser engine, comprehensive driver pack, replacement kernel or broad bare-metal qualification.
- No guarantee of compatibility with contemporary applications or hardware.
- No claim that the historical tools meet current security standards.
- Keep the original Windows installation and application environment intact; test on copies.

## Licensing and distribution

This is a **source-only project**. Its maintainer's noncommercial commitment is not an added restriction on existing open-source grants.

- Original public lab scripts, tests and independently authored SP7 source: scoped **MIT** grant.
- Identified original historical Phoenix/SP6 source and the separate 67-file SP6 R6 source subset: **GPL-3.0-only**, as detailed in the inventory.
- Original explanatory documentation: **CC BY 4.0**, with documented exclusions.
- Screenshots, trademarks, third-party materials and historical artwork are not part of the project license grants.

See [NOTICE](NOTICE.md), the [file-level license and dependency inventory](docs/LICENSING.md), and [image provenance](docs/MEDIA-PROVENANCE.md).

**No Microsoft Windows media, product keys, Microsoft binaries, BlackWingCat patch payloads, third-party installers, generated binary media or VM disk images are distributed.** Obtain authorized copies separately under the relevant terms. The SP7 ZIP is deliberately curated to actual SP7 source and documentation; the original release tag is retained as historical reference.

## Community

For informal discussion of this independent personal project, join the [Honey Badger Universe Discord](https://discord.gg/Vu2sq8WYbN) and visit `#project-brassyn`. GitHub remains the source of record for issues, code and releases; the community server does not change project ownership or licensing.

## Acknowledgments

HB Brassyn builds upon the work of the Windows 2000 preservation community. Thanks to [BlackWingCat](https://win2k.org/blog/category/english-version/), [Tomasz W. (tomasz86)](https://twilczynski.com/windows/updates/), and the maintainers of the historical software and compatibility projects.

Thanks also to the Python, Perl, Lua, Duktape, GNU, MinGW-w64, MSYS and Cygwin developers. Their work makes this experiment possible; HB Brassyn is independent of, and not endorsed by, Microsoft or the upstream projects.

---

I'm doing this because it's fun. No more, no less.

**Because it works… ’nuff said.**

— James Temple, retired application developer and incurable computer tinkerer
