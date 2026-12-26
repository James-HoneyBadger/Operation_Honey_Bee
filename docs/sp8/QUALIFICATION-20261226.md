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
