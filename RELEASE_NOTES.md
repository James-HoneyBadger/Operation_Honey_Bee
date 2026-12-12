# 0.1.0-alpha.1

First research milestone: CPython 3.7.9 x86 on Windows 2000 SP4 + BWC 3.0e.

Includes offline media builder, staged guest installer, exact source manifest, UCRT checksums, six-test qualification script, original API/debug probes and screenshots. No OS or third-party binaries.

Verified in the existing VM: 6/6 Python tests, exit 0. The combined installer needs a fresh VM rehearsal; post-reboot and wider regression tests remain pending. LibreOffice 6 startup is unresolved; VLC and Money Sunset not qualified. Do not use the environment online.

The offline media builder and consolidated test command have also been exercised successfully.
