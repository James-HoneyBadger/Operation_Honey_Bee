# HoneyBadger Windows 2000 SP5 — source release (v0.1.0)

The December 19 reconstruction completed all seven staged installation steps from a checksum-verified archived pristine Windows 2000 SP4 guest. Offline builder preflight matched all eight pinned inputs; synthetic host tests passed 20/20 on each of macOS and Linux. Native compatibility probes passed 36/36 across four runs, and Python 3.7.9 functional checks passed 12/12 across installation and reboot. Pre-kernel checkpoint recovery succeeded; the original baseline, local disc and seven sealed stage checkpoints matched their recorded hashes.

This is a **source, recipe and documentation release**, not a redistribution of Windows, community patch payloads, runtime files, generated media or guest images. GNU tools are separate experiments, not part of this baseline. Known limitations: documented vendor IE6 QFE extraction-path workaround, recurring unidentified virtual hardware wizard, distinct older reference checksum discrepancy, no broad application or bare-metal qualification, and unsupported/insecure operating system. Maintainer approval granted December 19, 2026. SP5 is a project milestone, not an official Microsoft service pack.

See [qualification](docs/sp5/QUALIFICATION.md) and [installation](docs/INSTALL.md).

---

# 0.1.0-alpha.1

First research milestone: CPython 3.7.9 x86 on Windows 2000 SP4 + BWC 3.0e.

Includes offline media builder, staged guest installer, exact source manifest, UCRT checksums, six-test qualification script, original API/debug probes and screenshots. No OS or third-party binaries.

Verified in the existing VM: 6/6 Python tests, exit 0. The combined installer needs a fresh VM rehearsal; post-reboot and wider regression tests remain pending. LibreOffice 6 startup is unresolved; VLC and Money Sunset not qualified. Do not use the environment online.

The offline media builder and consolidated test command have also been exercised successfully.
