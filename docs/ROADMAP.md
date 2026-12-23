# Project Brassyn — milestone roadmap

*Formerly Operation Honey Bee; milestone continuity is unchanged.*

Project Brassyn extends 32-bit Windows 2000 while preserving compatibility with existing applications. This roadmap tracks the work and the tests required at each milestone. SP5–SP10 are project milestone names, not official Microsoft service packs or the community's Unofficial SP5.1.

| Milestone | Scope | Current disposition |
| --- | --- | --- |
| SP5 | Reproducible compatibility baseline using separately obtained updates | Complete staged guest rehearsal and checkpoint recovery passed; [v0.1.0 source release](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/v0.1.0) published December 19 |
| SP6 | Original native runtime, diagnostics, servicing, and SDK infrastructure | [SP6 R6 source-only developer preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223) published December 23; focused guest installation/reboot, 500 resource rounds, 22/22 expanded native I/O checks, reboot and representative application checks recorded; reviewed QA candidates passed hosted CI, including isolated 67-path source-only build and lab-fixture compilation; all 82 engineering paths match recorded native-tested source; 67-path source-only candidate digest-checked and released; native Acer regression, endurance, reboot/resource and sandbox/exit tests passed; commercial clearance is separate |
| SP7 | Hardware and driver research, language tools, and web/runtime experiments | Separate research: 17/17 host-tested PE inventory; 13/13 hosted bounded JavaScript fixtures and NT 5.0 cross-build; separate hardware/driver inventory probe cross-build. Acer hardware inventory 14/14, JavaScript named/limit checks and Lua extended 8/8 passed; Python runtime retest (corrected CRT harness prepared), GNU/Perl, actual HTML engine, driver feasibility, integration and licensing remain |
| SP8 | Communications, storage and cryptographic infrastructure | Prototype review identified filesystem finalization/rollback and framing test gaps; establish interfaces and failure tests before integration |
| SP9 | Deeper kernel, scheduling, memory and isolation research | Feasibility-gated; eliminate fixed-name probe side effects and require exact NT 5.0 identity; no commitment to modifying proprietary internals |
| SP10 | Integration of the qualified native platform and application environment | Long-term objective; experimental evidence-integrity checker passed 16 synthetic tests; native integration, earlier qualifications, exact-candidate packaging and full artifact-level redistribution audit still required |

See [current campaign status](STATUS.md) for the latest recorded evidence. Preserve the published SP5 stable baseline and SP6 source-only preview unchanged. Continue SP7–SP10 on Acer Debian/KVM.

## Order of work

1. Preserve the tested SP5 offline baseline, selected versions, reboot and rollback evidence. The maintainer approved and published the source-only release on December 19. See the [SP5 qualification record](sp5/QUALIFICATION.md).
2. Preserve the qualified SP6 R6 source-only preview, source checksums and licensing scope. [Dedicated SP6 source ZIP](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp6-r6-dev-preview-20261223/Project-Brassyn-SP6-R6-source.zip) and [SHA-256 checksum](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp6-r6-dev-preview-20261223/SHA256SUMS). The dedicated SP6 archive contains 67 authorized GPL-3.0-only project source files and five supporting license, manifest and documentation files. GitHub-generated source archives refer to the public repository baseline, not this payload. No generated binaries, proprietary input packages, Windows media, guest images or private engineering history are distributed. Keep original installation media and previous guest checkpoints intact.
3. Advance SP7 in separate research environments. Complete the corrected Python CRT test, GNU/Perl qualification, actual HTML engine and integration, driver feasibility and dependency audit. Qualify individual tools before combining them; do not treat obsolete browser experiments as suitable for public web use.
4. Define SP8 interface, resource, failure and compatibility requirements before implementation. Evaluate dependencies and licenses.
5. Assess SP9 feasibility using documented interfaces and original research. Do not use leaked source or assume proprietary internals can be replaced safely.
6. Integrate only independently qualified components into SP10. Verify native installer/recovery, exact-candidate packaging, full artifact-level licensing and dependency/source/notice closure; obtain separate maintainer commercial release approval.

## Common release gates

- Identified source revision, reproducible build and checksum manifest.
- Documented input provenance, redistribution rights and dependency licenses.
- One representative installation and normal boot; a reboot and a focused rollback check for system-level changes.
- Targeted compatibility and smoke tests; run endurance only when useful, capped at two hours.
- A focused interrupted-write or durability check when a storage change warrants it.
- Explicit compatibility limits, open defects, and maintainer release approval.

For this hobby project, use proportionate, targeted testing. A successful build, one normal boot (and one reboot for system changes), representative existing Windows 2000 applications, and a focused smoke test are normally sufficient. Check rollback once when an installer or kernel change warrants it. Run a soak test only for changes where it is useful, for no more than two hours; reuse prior passing evidence and do not repeat unaffected suites. Longer campaigns, repeated installations, large boot series and exhaustive stress matrices are not routine release requirements. Record known limitations and move on. All work is experimental, offline laboratory use only. Windows 2000 remains unsupported and insecure. Bring your own licensed Windows installation; no Microsoft media, keys, guest images or third-party patch binaries are distributed here.
