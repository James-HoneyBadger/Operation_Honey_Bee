# Operation Honey Bee: Extreme NT 5.0 research roadmap

Mission: extend the real 32-bit x86 Windows 2000 environment as far as practical, preserving its desktop and identity. Do not convert it to a 64-bit Windows kernel or replace it with Wine or another OS. A modern host can build tools and provide explicitly labeled services. Native compatibility results and host-assisted results are distinct.

## Architecture
- Stable track: exact published SP4 / Rollup 1 / IE6 / BWC baseline and reproducible offline media.
- Native track: original application-local libraries targeting PE32 / NT 5.0. No global DLL overrides, version lies, security-check bypasses or fake successful API returns. Prefer independent implementations with documented semantics and narrow contracts.
- Experimental system track: only reversible, separately branched driver/kernel experiments on disposable guests. Never stack incompatible extended kernels.
- Evidence track: original application hashes, dependency audit, functional results, boot/recovery tests, comparative tests against SP4 and XP, source/license provenance. Public artifacts contain no proprietary OS images or unauthorized third-party binaries.

## Workstreams and release gates

| Track | Target | Evidence required |
|---|---|---|
| 0.1 baseline | Reproduce Python 3.7.9 from clean SP4, restart, test | Exact recipe, two independent installations, no unresolved regressions |
| 0.2 native compatibility SDK | PHXSYNC, monotonic clock, condition variables, file/Unicode API adapters; API availability/behavior scanner and import diagnostics | ABI contracts, native tests, SMP/timeout/handle-stress tests; no placeholder returns |
| 0.3 runtime ladder | CPython 3.8-3.12+ as stretch targets, Tcl/Tk, SQLite, modern C/C++ toolchain and Rust cross-target feasibility | Test exact builds, package imports, GUI, persistence, subprocesses; document blocked APIs |
| 0.4 application compatibility | VLC, LibreOffice, Money Sunset; progressively newer applications based on measured loader/runtime barriers | Launch plus document/media/workflow round trips and reboot repeats |
| 0.5 native shell tools | Operation Honey Bee Control Center, offline package manager with verified manifests, uninstall/recovery, process inspector, search/checksums, terminal and file manager | Real Win32 desktop GUI, failure rollback, no external runtime required for core tools |
| 0.6 HB integration | Restricted serial/virtual serial bridge to HB Link and host-side builds, Git and file exchange; Time Warp and HB BASIC | Allowlisted protocol, explicit user control, no general remote shell by default, no network in guest |
| 0.7 driver lab | VirtIO storage/network only in isolated lab, display acceleration, USB/storage, ACPI, multicore, PAE memory limits | Versioned drivers, source/license review, verifier/recovery tests, data integrity and benchmark results; no unsupported security claims |
| 0.8 workstation | Native IDE, database, media, document tools, classic desktop extensions | Practical workflow suite, installer, recovery and extended uptime |
| 0.9 qualification | Physical hardware vs VM, different x86 CPU instruction sets, memory and SMP, filesystem durability | Repeated independently reproducible tests and documented limitations |
| 1.0 | Integrated Operation Honey Bee environment | Stable installer, dependency inventory, verified rollback, qualification report and explicit unsupported security status |

## Immediate implementation backlog
1. Finish independent installation qualification without changing the reference guest.
2. Extend PHXSYNC stress tests to multiple vCPUs, timeout races, allocation failure and teardown; audit API contracts against Microsoft documentation.
3. Build an export/behavior inventory of stock NT 5.0, BWC and XP; use actual application import and dynamic-loader traces to choose missing APIs.
4. Make a native system inspector and offline package manifest format, then a classic Win32 graphical control center.
5. Trial the Python runtime ladder and Tcl/Tk; maintain original binary hashes, isolate app-local UCRT and any adapters.
6. Revisit LibreOffice first-chance traces, compare with XP and identify the actual fatal condition.
7. Separate the driver lab from user-mode releases; prove filesystem integrity and rollback before adding kernel-mode code.

## Non-goals and limits
The NT 5.0 kernel and historical third-party components remain unsupported and insecure by current standards. Never advertise modern security, universal application compatibility or arbitrary physical memory support. Client/server SKU and PAE limits need explicit qualification. Keep all guests offline unless a tightly isolated experimental network is deliberately required. Use synthetic documents, no real credentials. The initial research release does not imply that the roadmap has been implemented.

Existing work: BlackWingCat extended kernel, One-Core-API, ReactOS/Wine and older Windows update projects should be studied for interoperability and license compatibility, not silently copied. Attribute contributions. Select a project license before claiming open-source reuse rights.
