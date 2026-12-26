# SP8 qualification log — 2026-12-26

Research branch only; SP7 remains published. This updates the initial roadmap assessment, not the release history.

## Native prototype

Acer/KVM, disposable Windows 2000 Professional x86 overlay backed by the read-only restored SP5 image. One vCPU, 2 GiB RAM, no NIC. Exact full SP7 reconstruction and extended-kernel version still need confirmation. Native OS version assertion 5.0 passed in both executables. CD drive E: was used, not D:.

Strict host cross-compilation succeeded (PE subsystem 5.0; fixture imports KERNEL32 and msvcrt only).
Native COM1 results observed:
```
SP8_CATALOG_NATIVE_PASS
SP8_FIXTURE_NATIVE_PASS
```

Executable SHA-256:
- Catalog: 256572d62ab6f364e28ce819b2b52f70a48220b5289156a2182aed76e1921539
- Fixture: 645d9bffd89fa779ba8247e00ffbda22ca3e0da4fa158c3a4491066b316a1112

The GUI test validates common-control initialization and eight catalog rows. CLI self-test covers rejection of wrong input, install, byte verification, duplicate rejection, preservation of extra user file, removal, reinstall and removal. General package operations, dependency tracking, SHA-256, interruption recovery, adversarial paths and GUI actions remain pending. Do not claim release readiness.

## Browser artifacts

Four pinned acquisitions verified against the previously recorded SHA-256 values. No binary distribution. Chromium 160 outer and nested archive integrity tests pass; 150 installer has a nested archive (not yet guest-tested). Supermium archive staged in a separate two-vCPU/2 GiB offline overlay; 316 files copied to its local storage. Exact browser version, sandbox, JS, TLS, media, profile and endurance tests required before acceptance. No browser qualification claimed on acquisition or copy alone.

Evidence maintained privately on the Acer under the dated SP8 QA workspace; no guest images/screens with personal information or binaries added to GitHub. No release, tag, or merge.

## Follow-up browser lab

- Supermium RC1 launched natively: the upstream first-run Supermium sign-in window rendered on the Windows 2000 desktop. No sign-in, no NIC and no sandbox-disabling argument used. This is a launch/first-run screen result only, not verified page rendering, actual sandbox state or full qualification.
- The VM exited during an attempted second launch; the monitor disconnected before capture. Cause not established. Local JS fixture, restart stability and other gates remain pending. After exit, Supermium overlay structural check passed; the original read-only base SHA-256 recheck passed.
- Chromium 160: both archive layers passed integrity testing. All 262 listed paths validated for expected root, duplicate case paths and prohibited path characters; no reported links. Test ISO staged, guest execution not yet observed.
- Chromium 150: test ISO staged and separate networkless 2 GiB/two-vCPU guest booted. Installation attempt underway; no success claimed.
- Supplemental certificate archive was not installed. License/provenance review remains open for Chromium; no browser binaries committed or approved for distribution.

Release gate stays CLOSED. Keep all browser candidates experimental until the applicable native, security-awareness, license, and stability checks are complete.

### Chromium 150 installation attempt

The fresh offline guest accepted the launch request for E:\CH150.EXE. No installer success UI or browser launch was observed after 30 seconds. Program Files showed no Chromium directory; a recursive drive C: search for chrome.exe returned "File Not Found." Mark installation/launch **BLOCKED** (cause and exit code unverified). Next: inspect installer logs and exact prerequisites, or test a reviewed native portable extraction separately. Do not infer a Chromium compatibility failure solely from this installer attempt.

## Portable Chromium 150 and package integrity follow-up

- Extracted the nested Chromium 150 archive without executing the installer on the host: archive integrity passed, all 264 listed paths validated, no reported links, 255 files copied to its offline guest. Started the portable executable with a clean local QA profile and --no-first-run, no sandbox-disabling argument.
- Native browser window displayed the local file E:/TEST.HTM and the expected SP8_JS_PASS marker (HTML and JavaScript smoke PASS). Runtime version and sandbox status were not confirmed: attempted internal-page navigation did not complete in the captures. Do not claim either gate passed; TLS, downloads, media, restart and stability likewise remain pending. Installer route remains blocked; portable is promising but experimental.
- Standalone SHA-256 tool: host standard four-vector selftest, real browser artifact match and mismatch passed. NT5.0 x86 strict cross-build; COM1 SP8_DIGEST_SELFTEST_PASS observed in the guest; hashing FIXTURE.EXE in guest matched host SHA-256 645d9bffd89fa779ba8247e00ffbda22ca3e0da4fa158c3a4491066b316a1112.
- Standalone manifest tool: strict host build and selftest passed; matching and tampered payloads correctly distinguished on host. NT5.0 x86 native COM1 SP8_MANIFEST_SELFTEST_PASS observed; valid manifest + payload verification displayed MANIFEST PAYLOAD MATCH. Negative native file verification still to run. Parser selftest covers CRLF/LF, unsafe path/device names, duplicate/extra fields, malformed digests. This is read-only validation, not integration into install transactions.
- Executable digests: DIGEST.EXE 39ddae792c4a97d4353edef0370b50ddc4d16b8ec932aac05ccf2fa26280c418; MANIFEST.EXE f8978321d4c1e9984cf083b212a9a4be9c9175dec60b7b6ff5538b4475c7d571.
- Pico/ESP32, terminal, editor, system inspector, network, agent, recovery, SQL workbench and documentation roadmap expanded; no new milestone qualified by planning. SP8 remains priority and no release is authorized before qualification.

## Integrated native package manager and browser follow-up

- BRPKG.EXE strict NT5.0 x86 build and native integrated selftest PASS, SHA-256 fe26bc5e1602ea5d8cecb134ab98b425672274a3b86e0a66e6f7f5975fc3a9b2. Two original pinned single-file fixtures; approved manifest, SHA-256 staged copy, ownership receipt, atomic directory move, lock, dependency and reverse dependency, duplicate rejection, simulated complete stage and tombstone recovery, incomplete-stage refusal, tampered payload/extra user-file protection and reinstall all exercised. Not a general multi-file installer, not actual power-cut/disk-full test.
- BRPKGUI.EXE strict NT5.0 build and native control initialization + shared backend selftest PASS (second SP8_PM_NATIVE_PASS serial marker). SHA-256 a38ea05e9eb4789bd92e1f77d31bd303bc0e937839087b05552f448411ffc78a. Visible classic GUI and native manifest selection dialog observed; end-to-end interaction tests remain pending. Source-only research branch.
- Chromium portable runtime version display: 150.0.7871.256, 32-bit, OS version 5.0. Local HTML/JS previously passed. chrome://sandbox now rendered: renderer reports Lockdown/Untrusted, GPU Limited, network service Not Sandboxed, some mitigation fields zero. This is observed reported status, not security certification or full sandbox parity on NT5.0. No NIC and no disabling argument in the initial launch. TLS, download, media, restart/profile and endurance gates remain.
- Supermium RC1 existing isolated overlay passed structural check and rebooted; restarted upstream launcher using clean local QA profile, --no-first-run and local fixture; screenshot shows SP8_JS_PASS. No sign-in or public network. Initial launch and subsequent local HTML/JS PASS; current exact runtime version and sandbox status still pending, as are TLS, media, downloads, profile and endurance.
- Chromium 160 staged, not yet guest-run. Exact fully reconstructed SP7 baseline still pending. No system or certificate changes, no release, merge or tag. Every included component still requires applicable qualification; no public-network security promise.

### GUI interaction follow-up

In a separate private workspace C:\BSP8UIQA, the visible GUI selected fixture 1.0, accepted the pinned manifest and payload through both native file dialogs, prompted for confirmation (default No), accepted explicit Yes, and displayed Installed/Operation completed. Actual GUI install interaction PASS for this synthetic fixture. Other dialog paths remain separately gated. No release.

## Expanded package recovery and browser tests

- Revised CLI and GUI strict NT5.0 builds passed; distinct native selftest markers observed for both. Added exclusive lock contention rejection and simulated interrupted removal after payload deletion; receipt-only tombstone recovery completes only after verifying pinned receipt and absence of any unknown file. Extra user file prevents cleanup. No real power-cut/disk-full or general multi-file package qualification. GUI added keyboard mnemonics, clearer per-action status and focus restoration; revised interaction tests pending. New binary digests: BRPKG.EXE 94b61ef53e8a190c3c59e3f676efd9d1a6cc9c9a13026c4d168e06a5959eb325; BRPKGUI.EXE 2193f99fc0019174d574848d1b456f0c956b35b0e42c24c59b604fb7337e5dfa.
- Three original local test media generated on a modern host, hash-verified after transfer; source and reproduction commands in sp8/browser. Chromium 150 displayed WebM VP8 and MP4 H.264 PASS (122/119 time changes), muted WAV remained WAIT at 0 s. JS heartbeat 130 ticks at 154 s; no endurance pass yet. Visible synthetic video, no audible output claim.
- Supermium first media navigation did not complete (browser window absent); an explicit relaunch with clean local profile displayed media page. At 32 s, JS heartbeat 7 ticks, all media WAIT. Do not claim playback or stability yet.
- 0/10/20/30-minute capture sequence launched on Acer at 09:51 Central, with 0-minute screenshots and process status verified. Review actual final screenshot and checkpoint gaps; timer criteria not relaxed. Both guests remain network-disconnected. No automated verdict or release.
- Ephemeral TLS CA and leaf, untrusted leaf, three loopback-only endpoints configured; modern-host trusted TLS1.2/TLS1.3 responses passed and untrusted cert rejected. Separate QEMU overlay boot started with restrict=on and only explicit guestfwd ports to loopback. Guest NIC connectivity, trust import, browser TLS results and expired/name mismatch cases pending. Credentials/keys remain host-private, no guest or public release.
- Package manager guest shut down to free resources; prior browser guest overlays remain isolated. No publication or tag.

## Multi-file prototype and 20-minute browser checkpoint

- New BRBUNDLE.EXE source prototype on this research branch, commit b62df1cc4763582dd159e1e35e7f32d4397faba0; BUNDLE.md documents its intentionally narrow scope. Strict x86 host build passed (PE subsystem 4.0, KERNEL32 and msvcrt only); SHA-256 97e128b46a320ab371e37f66b7c1dfdeee41ea6ed50c90e03cf9be0cdd102f8d.
- Native isolated NT5.0 guest, 512 MiB / one vCPU, no NIC: console and COM1 both recorded SP8_BUNDLE_NATIVE_PASS. Tested valid two-file installation/verification, missing or corrupt second payload rejection without partial install, extra source refusal, duplicate rejection, complete stage recovery, tampered file/unknown user-file preservation, receipt-owned partial removal recovery, reinstall/removal and refusal of an incomplete unknown stage. Both manifests and hashes pinned; only synthetic three-byte and zero-byte files. Not generic multi-file support, not GUI integration, not actual disk-full/power-cut fault injection. Exact SP7 baseline remains pending.
- 10-minute captures: Chromium VP8 PASS 685 changes, H.264 PASS 673, WAV WAIT 0.0s, JS heartbeat 706 ticks/730s; 20-minute capture 10:11 Central: VP8 PASS 1253 changes, H.264 PASS 1242, WAV WAIT 0.0s, JS heartbeat 1285 ticks/1309s. 30-minute soak still RUNNING; audio not qualified, no audible output claim. Supermium browser window absent at both 10 and 20 minutes; hardware wizard visible, QEMU process alive at 10-minute checkpoint. No multimedia/endurance pass; cause of disappearance unverified. Keep final scheduled capture active and troubleshoot separately.
- TLS guest AMD PCNET driver obtained 10.0.2.15 via DHCP in isolated restricted network. 255 Chromium portable files copied. Temporary lab CA import via Windows certificate wizard refused by missing MSVCR90.dll; no CA imported and no certificate-validation bypass. Chromium launched with isolated profile and no sandbox-disabling flag; explicit local untrusted endpoint 10.0.2.100:445 timed out, no guest TLS server HTTP success. Some QEMU-forwarder TCP connections seen on host, insufficient to demonstrate browser handshake. Trusted TLS 1.2/1.3 and untrusted rejection are BLOCKED/UNQUALIFIED; Supermium TLS not yet run. Check forwarding per-connection semantics and reviewed VC runtime prerequisite or native trust-store API in disposable lab before retest. Do not mistake modern host TLS controls for guest results.
- Next: complete 30-minute captures; investigate WAV manual playback and Supermium disappearance; fix isolated TLS fixture/prerequisite and test both browsers with trusted/untrusted/expired/name mismatch cases; integrate bounded multi-file format and classic GUI. No release, tag, main merge, browser distribution or base-VM modification. SP8 remains CLOSED.
