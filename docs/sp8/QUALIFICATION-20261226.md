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
