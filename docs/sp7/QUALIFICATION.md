# HB Brassyn SP7 — practical qualification

December 24, 2026 · Acer Debian/KVM · Windows 2000 Professional x86 (NT 5.0)

The following component-level executions were recorded in actual offline NT 5.0 guests, not simulated host tests:

| Component | Result |
| --- | --- |
| Python 2.7.3 | MSI administrative extraction and installation; both runtimes executed assertions, exit 0. |
| GNU utilities | 20/20 exact output or file-operation assertions, exit 0. |
| Perl 5.12.3 | MSI extraction, runtime version, arithmetic, arrays, regex and hashes, exit 0. |
| PHXJS | Arithmetic, closures, arrays, JSON, regex, typed arrays, isolation and bounded interpreter checks, exit 0. |
| Lua 5.5.1 | Base assertions and 8/8 expanded assertions, exit 0. |
| Hardware API | 14/14 selected inventory and disposable-page checks, exit 0. |

## Combined smoke test — PASS

A disposable offline NT 5.0 guest was booted from the restored SP5 baseline and attached to the locally constructed 61 MB SP7 ISO. An initial CD attachment issue was corrected before the installer ran; the actual integrated test then completed in a single run. Python installation and extraction each returned zero; GNU passed 20/20; Perl extraction and runtime passed; PHXJS passed; Lua extended tests passed 8/8; hardware inventory passed 14/14; the earlier SP6 telemetry driver completed three load/publish/unload/publish cycles. Final marker: **SP7_COMBINED_EXIT=0**. No additional endurance campaign was performed. The guest shut down and its disposable QCOW2 passed the structural check. The public build helper also rebuilt the local ISO successfully from all five archived input packages: 37 of 41 payload files matched the lab hashes byte-for-byte; four locally compiled PE files differed. The rebuilt media was not subjected to another guest test.

Local smoke ISO SHA-256: `3cce6fcd6d6a139455e09d7ab9c17e71da43a27a64bf213183b945698d815af9` (not distributed).

[Full native serial output](native-smoke-20261224.txt)

![Combined test exit zero](screenshots/combined-pass.png)

## Screenshots

Actual isolated guest desktop and installer start:

Windows 2000 hardware-wizard opening screen omitted; the original is retained locally.

![Combined installation starting](screenshots/install-start.png)

Earlier component execution evidence (from separate guests):

![Python installation and execution](screenshots/python.png)

![GNU utility results](screenshots/gnu.png)

![Perl runtime results](screenshots/perl.png)

This is hobbyist offline research on an unsupported OS. See [installation and limitations](INSTALL.md).

### Screenshot attribution

Screenshots of Microsoft Windows 2000 Professional are retained as unmodified laboratory documentation only, under Microsoft's published [copyrighted-content guidelines](https://www.microsoft.com/en-us/legal/intellectualproperty/copyright/permissions). The maintainer confirmed that the original captures are unaltered and from his licensed installation. Used with permission from Microsoft. No sponsorship or endorsement is implied. They are excluded from the project source and documentation license grants.
