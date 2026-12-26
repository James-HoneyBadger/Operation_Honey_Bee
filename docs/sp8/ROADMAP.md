# HB Brassyn SP8 — application compatibility research (draft)

Assessment: 2026-12-26. Proposed next milestone, not a release or claim of guest qualification. SP7 remains unchanged. Personal, free, noncommercial historical computing research for licensed Windows 2000 Professional x86; no paid edition/support, no modern security claim. Existing license grants remain intact.

## Baseline and lab

- Public main at assessment: `123706e84490d273e80d0ef09ef2e207281c14e5`. Current [SP7 source release](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp7-20261224-licensing-correction). December 24 recorded native combined exit 0: Python 2.7.3, Perl 5.12.3, GNU 20/20, PHXJS, Lua 8/8, hardware 14/14, three temporary driver cycles. Rebuilt media not guest-tested again; no web engine claim.
- Existing roadmap calls SP7 the final design milestone; this draft proposes SP8 as a distinct follow-on, not a change to the published milestone history.
- Acer Debian/KVM host inspected: SSE2, four cores, 15 GiB RAM, KVM device access, 807 GiB external SSD free, i686 MinGW cross compiler. Restored read-only standalone SP5 qcow2 (12 GiB virtual) passed a fresh structural check; no guest boot claimed from that check. Existing offline showcase is a live 512 MiB/one-vCPU guest; do not modify or stop it.
- Establish two separate disposable overlays: stock licensed SP4 (+ documented applicable updates) and reconstructed Brassyn SP5–SP7 extended-kernel environment. Record exact kernel version, base hashes, CPU and guest configuration. Start browser testing at 2 GiB and two vCPUs with SSE2 exposed; verify guest memory and CPU. Reuse existing offline build and serial evidence patterns. No direct public-network exposure; use host-side acquisitions and an isolated local fixture network only where necessary.

## Candidate browser research — not locally qualified

| Candidate | Reported upstream compatibility | Decision |
| --- | --- | --- |
| [Chromium 150.0.7871.253](https://github.com/mjd7989/Chromium-for-windows-2000/releases/tag/150.0.7871.253) | Stock RTM–SP4; release notes explicitly warn of crashes under extended kernel | Do not use on Brassyn; optional historical stock comparison |
| [Chromium 150.0.7871.256](https://github.com/mjd7989/Chromium-for-windows-2000/releases/tag/150.0.7871.256) | Reports extended-kernel v3.1l support, SSE2, sandbox and WebGL software rendering; known audio/stutter issues | First 150-series comparison; independently verify |
| [Chromium 160.0.8166.0](https://github.com/mjd7989/Chromium-for-windows-2000/releases/tag/160.0.8166.0) | Upstream now points to this newer build, reports stock SP0–SP4, extended kernel v3.1l and UURollup v11 | Optional newer comparison; not a security or stability endorsement |
| [Supermium 144 R5 W2K RC1](https://github.com/Somehowfreename/windows-2000-supermium/releases/tag/v144-r5-w2k-rc1) | Native SP4 with all applicable post-SP4 updates and roots; upstream reports sandbox, TLS 1.3, local web features, PDFs, audio/video, WebGL; hardware dependent | First portable browser candidate; test ZIP and separate certificate fixture, no global root changes by default |

Pinned upstream SHA-256 values (all four downloads subsequently verified on the host; see qualification log):
- Chromium 150.0.7871.256 mini_installer.exe: `8dec3f325bdb53c47b55971f8e48a226bc3ec93083ead977368b37f9cef50e39`
- Chromium 160.0.8166.0 chrome.packed.7z: `f413c6fbcb253f528cfc9c80aefbab9706114fa62c97fb2e45a4b90f4ed10a21`
- Supermium RC1 browser ZIP: `8a2dd0cb44711210a458e2f1d4b04038f98091845d8e491001fbc70bc7b42cda`
- Supermium RC1 certificate ZIP: `ba6c68e4ff3915f722b32474d1b5f028e89dbd3b928cc1e62eeb6aaa132bccab`

Licensing: preserve existing scoped MIT, GPL-3.0-only and CC BY 4.0 inventories. Supermium backport repository declares BSD-3-Clause and identifies MPL-2.0 certificate data; review exact upstream revision and full third-party notices. Chromium-for-windows-2000 root has no detected repository license or LICENSE file; build instructions refer to upstream patches, compatibility code, D3D and DirectWrite DLLs, and proprietary codec configuration. Audit each component's provenance/rights, including those patches and DLLs; do not infer blanket permission from Chromium's upstream BSD license. Hashes establish integrity against pinned values, not publisher trust or security. No browser or certificate binaries redistributed even if individual permission exists, unless separate maintainer policy and artifact review explicitly clear it. No Microsoft media/keys/binaries, BWC patches, third-party installers, generated ISOs or guest images distributed. Use source-only recipes and links to authorized upstream downloads.

## SP8 priorities

1. **Foundation:** separate research branch, exact clean baseline, host PE import/version inventory, install and run simple original x86 Win32 test app. Use existing tools/api-probe.c, extensions API inventory, SP5 host tests and SP7 serial smoke patterns. Bring-your-own licensed inputs.
2. **Browser lab:** acquire exact upstream packages on modern host, verify hash and review archive contents and provenance before execution; scan and stage read-only local media. Test each version in fresh stock and Brassyn overlays where prerequisites are satisfied. Never disable sandbox or certificate verification to make a test pass. Use local HTML/JS/CSS/media/PDF/WebGL/download fixtures and local TLS endpoints with valid, expired and untrusted cert cases; verify chrome://version and sandbox status, missing imports, exit/crash behavior, profile persistence and resource use. No accounts, real credentials, personal data or public web access. Restore overlay and any temporary test trust changes. Support claims only for tested conditions.
3. **Brassyn Package Manager (proposed):** small original C/Win32 x86 NT 5.0 utility using native common controls, system colors/fonts, resizable list view, readable text; no web UI, telemetry, service, or background updater. Tabs/list filters for Available, Installed, and Experimental; package details, license, provenance, SHA-256, dependencies, installation scope and test status. CLI list/info/install/remove/verify for automation. Curated offline manifest; modern host retrieves external packages, no automatic guest web fetch. Install portable files under an app-local directory, stage and validate paths/hashes, atomic local manifest commit, file ownership journal, explicit confirmation for changes, preserve user files and rollback from a backup on failure. Reject traversal, device paths, duplicate/conflicting paths, unapproved executables, missing dependencies, hash mismatch and unsafe symlink/reparse traversal; do not overwrite system DLLs or global PATH. No automatic MSI/driver/untrusted scripts in v1. Start with a separately authored or synthetic package, then already-qualified SP7 tools; browsers remain experimental until passed. Proposed MIT for new independent code, subject to maintainer confirmation and file-level notice.
4. **Compatibility catalog:** version-specific JSON/CSV manifest and readable report with package ID, pinned source URL/hash, exact guest/kernel/build, OS/CPU prerequisites, licenses, install mode, assertions, logs and verdict PASS/FAIL/BLOCKED/NOT RUN. Separate upstream claims from actual guest checks. Host-run deterministic fixtures and guest batch/native probe emitting a serial result; preserve evidence. First test Notepad, Calculator, WordPad, native Honey Bee utility; SP7 Python, Perl, Lua, GNU, PHXJS smoke; then candidate browsers, Git/MSYS/nano as separate historical candidates. No claim of general hardware support.
5. **SP8 RC**: source-only archive, installer/rollback docs and known limitations, per-file provenance and checksums, exact artifact guest smoke test. Release only after qualification and explicit maintainer approval.

## Focused qualification gates

- Host: build with strict warnings, inspect PE32 NT5.0 imports, check manifest schema, hashes, licenses, no excluded files. Cross-build is not native execution.
- Native: one normal boot and boot after installing candidate if appropriate; run representative baseline apps; test package add/list/verify/remove/reinstall and rollback on bad hash, path escape, disk full/interrupted staging; ensure files outside package directory unchanged.
- Browser: native launch without disabling sandbox, local page rendering and JS, controlled TLS valid/invalid handling, local downloads, profiles/restart, and local media/WebGL where supported. Test two tabs and focused 30-minute stability only if useful; cap soak at two hours per existing project practice. Record failures honestly and quarantine unresolved candidates.
- Recheck clean base hashes and overlay structural status; store actual logs, version matrix and source-only release digest. No publication or tag until maintainership sign-off; optional failed browser remains excluded rather than holding unrelated package manager improvements indefinitely.

## Current development status

See [dated qualification evidence](QUALIFICATION-20261226.md) for actual results and outstanding gates. Native catalog and single-payload transaction prototypes passed; standalone SHA-256 and manifest validation passed native smoke tests. Chromium 150 portable payload rendered a local HTML/JS fixture; installer failed to establish an installation and exact runtime version/sandbox status are still unverified. Supermium first-run startup passed; further tests incomplete. Chromium 160 is staged. No SP8 release or general package-manager qualification. Keep personal project separate from LLC commercial products.


## Expanded multi-milestone roadmap (approved direction, not fixed dates)

Preserve native Windows 2000 conventions: system fonts/colors, menus, standard controls, keyboard access, classic appearance; no shell replacement, telemetry, ads or mandatory online services. All milestones are incremental research on licensed Windows 2000, not a promise of hardware compatibility or modern security.

| Milestone | Focus and proposed deliverables |
| --- | --- |
| SP8 — immediate priority | Native Package Manager and Software Compatibility Center: strict manifests, pinned SHA-256, safe install/remove/reinstall, ownership records, dependency checks, interruption/recovery tests, curated catalog and browser qualification. |
| SP9 | System Inspector: CPU/memory/storage, hardware and driver inventory, API probes; isolated AHCI, SATA/USB and driver experiments, with opt-in drivers only after native evidence. |
| SP10 | Integrated developer workstation: native tabbed Brassyn Terminal (DOS/GNU/Python/Perl/Lua); Developer Studio (lightweight editor, syntax highlighting, build/run output); Workbench (SQLite/SQL, CSV import/export); offline Documentation Center and example projects; Pico/ESP32 developer track below. |
| SP11 | Network Tools (optional SSH/SFTP, FTP only for isolated legacy use, DNS diagnostics, LAN tools); controlled Guest Agent for explicit host/guest transfers, with local-only transport, least privilege, no always-on remote control or telemetry. |
| SP12 | Recovery Center: package rollback, verified configuration backups, restoration and recovery documentation, repeatable installation recipes and long-term preservation. |

### SP8 priority and sequencing

P0: establish exact SP7 guest baseline; finish browser runtime version/sandbox/TLS/media/restart evidence; integrate strict manifest and checksum verification into a bounded package transaction, add ownership and dependency metadata, GUI actions and explicit confirmation. Test invalid input, tamper, interrupted writes, collision, dependency failure, rollback and preservation of files outside the package root. Qualify a small set of original or legally obtainable packages. Keep other browser candidates experimental if they fail gates; report exclusions. SP8 release remains blocked until every included component passes applicable tests and the maintainer explicitly approves.

P1: establish the Software Compatibility Center schema and evidence workflow (version, OS/kernel, prerequisites, package hash, source/license, test assertions and outcome). A lightweight hardware/API diagnostic and offline documentation index may help SP8 qualification only if they do not delay P0.

P2: future features above are tracked, not SP8 requirements. Embedded development is a preferred SP10 workstream; allow bounded feasibility research after P0 evidence is in hand, without making SP8 dependent on native cross-compilers or flashing.

### Embedded development track — Pico and ESP32 (preferred future workstream)

Objective: edit, build and inspect original small firmware projects from the classic Windows 2000 workstation. Support the user's existing RP2040/RP2350 and ESP32/ESP32-S3 hobby targets through individually qualified toolchain profiles, not by assuming modern SDKs run on NT 5.0. This is a personal research environment; keep LLC firmware projects and licenses separately owned, and use independent synthetic examples first.

1. Inventory upstream SDKs, compiler/assembler/linker executables, CMake/Make, Python dependencies, flashing and serial utilities; identify licenses, redistribution grants, minimum host OS and PE imports. Use pinned authorized downloads and reproducible host builds.
2. Start with offline editor, sample project and compiler output integration; use modern host-side builds as a clearly labeled fallback with explicit, user-approved transfer of source and artifacts. Host-assisted builds are useful but not native compiler compatibility.
3. Evaluate candidate native Win32 toolchain versions for ARM Cortex-M (RP2040/RP2350 as appropriate), RISC-V (where target/profile requires it), and Xtensa or RISC-V for the selected ESP32 variants. Build and check simple original programs; record toolchain version, linker map and output hashes, exact guest/CPU/SDK profile, and failures. Cross-compilation on Windows 2000 is distinct from native execution of target firmware.
4. Exercise Pico UF2 generation and staged file transfer; verify device identification, USB mass-storage/serial compatibility and a harmless LED or serial hello-world on spare hardware. Keep direct flashing optional, with explicit confirmation and backup/recovery instructions; no unattended flashing of existing devices.
5. ESP32: test SDK/build profiles and compiler availability, then serial communication and firmware image validation; qualify a supported flashing method separately. Modern-host flashing is an acceptable fallback until safe native USB/serial/flasher support passes. Do not promise Wi-Fi, USB/driver support or any specific board until tested.
6. Later: package manager toolchain profiles, terminal build commands, SDK examples, documentation, serial monitor and board-specific developer templates. Consider optional host-side AI assistance only with user-controlled file exchange and no mandatory external service.

Release acceptance for embedded tools: repeatable clean builds of original minimal fixtures, correct target binary/UF2 or ESP32 image, verified toolchain provenance, native guest or explicitly identified host execution, safe transfer, on-device test and recovery path. Record limitations rather than silently falling back or redistributing unapproved proprietary files.
