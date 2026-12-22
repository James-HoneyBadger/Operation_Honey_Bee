# Project Brassyn — campaign status

Updated 2026-12-22. This is the canonical public milestone index for Project Brassyn (formerly Operation Honey Bee), an independent Windows 2000 hobby project. SP5 through SP10 are project research milestones, not official Microsoft service packs.

SP5 was published as [v0.1.0](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/v0.1.0) on December 19, 2026. SP6 is now the active engineering milestone; R6 remains a developer preview. Later workstreams are retained, not abandoned. Qualified SP5 media and evidence remain immutable.

## Repository boundaries

- This repository: public compatibility research, staged installation
  recipe, SP5 test source and evidence, original historical native
  prototypes, roadmap and milestone status.
- The private Operation Honey Bee development tree holds the SP6 runtime,
  SDK, kernel experiments, security work, CI and SP7 prototypes
  pending licensing and release review. This public index is a
  milestone summary, not a publication of that private source or media.
- The existing v0.1.0-alpha.1 tag is a historical Python compatibility
  preview. v0.1.0 is the SP5 source-only release; no SP6 release is implied.
- Original public lab software and research documentation have scoped licenses; see [NOTICE.md](../NOTICE.md) and THIRD-PARTY.md. Inherited material remains under review.

## Milestone register

| Milestone | Recorded progress | Remaining qualification / development |
| --- | --- | --- |
| SP5 | Seven-stage offline reconstruction; native 9/9 on four runs; Python 6/6 twice; recovery and nine final checksum records verified | Released as v0.1.0; broader application compatibility and hardware prompts remain documented limitations |
| SP6 | R6 independent runtime deployment; repeated UP/SMP regression; 500 resource rounds and 12/12 I/O contract checks; focused offline install/reboot/recovery | December 22 hosted exact-candidate CI passed; inherited dependency provenance and source distribution review; representative application checks as warranted |
| SP7 | Trusted JavaScript prototype, reference HTML5 tests, Lua smoke tests and seven GNU utilities | Bounded execution, actual HTML engine embedding, Python/Perl and other tools, drivers and integration |
| SP8 | Inherited early asynchronous I/O, file replacement, IPC and hash/HMAC foundations | Networking, TLS, durable transactions, storage and security interfaces |
| SP9 | Inherited process-local dispatch, arena memory, kernel telemetry and restricted process experiments | Kernel-level feasibility, memory and scheduling changes, isolation and measured scaling |
| SP10 | Integration roadmap | Qualified SDK, servicing, applications, desktop and recovery integration |

## SP5 — public records

[Qualification and evidence](sp5/QUALIFICATION.md) and
[native smoke test](../tests/sp5/README.md). Historical reference
image SHA-256 mismatch is unresolved; a structurally valid qcow2 does
not prove the original guest is unchanged. The earlier six Python tests have now been independently reproduced
in the new qualification guest. Post-reboot repetition passed all six tests; the second boot had no ngen.exe dialog.
The first boot after extended kernel installation showed a missing
.NET ngen.exe dialog, documented rather than concealed.

## SP5 — independent reconstruction, December 19

The offline Debian/KVM lab completed the full staged installation from a separate archived pristine SP4 disk whose recorded SHA-256 matched. All eight inputs matched the original manifest; host tests passed 20/20 on macOS and Linux. Native probes passed 36/36 across four runs (pre-kernel, post-kernel, final and recovery); Python passed 12/12 across installation and reboot. Both guests shut down cleanly; all nine final checksum records matched. See [the reconstruction record](sp5/QUALIFICATION.md#clean-install-reconstruction-2026-12-19). This is not an all-applications or bare-metal qualification. The maintainer approved and published the source-only release as v0.1.0 on December 19. The older disputed reference remains distinct and unchanged.

## Native development tools — December 14

MSYS Bash 3.1.23 and GCC 4.6.3 (prerelease) compiled and ran a native
32-bit Win32 program on the Dell KVM guest running Windows 2000 SP4.
GNU Make was tested separately; GNU nano 2.5.3 was demonstrated in an
extended-kernel guest. These are separate tool installations, not a
qualified bundled SP5 or SP7 toolset.

Evidence: [Bash and GCC](screenshots/HoneyBee-Bash-GCC-Windows2000-SP4.png),
[nano](screenshots/HoneyBee-Nano-Windows2000-SP4.png).

The [desktop tools and test record](../tools/hive/) cover the separate
Cygwin 1.7.17 installation, CMD/MSYS/Cygwin checks, verified file copies
and HB/3090. The initial cmd.exe error is unresolved. A passing rerun
does not qualify the toolset for inclusion in SP5.

## SP5 — supplemental MacBook Pro test, December 17

The recovered offline QA-010 guest completed 186 consecutive passing samples (native 9/9 and Python 6/6 each), with approximately 15 hours 25 minutes of guest elapsed time. It was shut down at the maintainer's request; no 24-hour completion is claimed or required. The original CleanQA A/B images were not recovered; this is supplemental evidence from a distinct recovered guest. Future endurance testing is optional and capped at two hours.

## SP6 — engineering qualification summary

Recorded cumulative regression suite executions: 193/193, with 42
service and 42 kernel lifecycle cycles. Resource exercise: 800 measured
rounds across two guests, 3,200 component lifecycle exercises.
The independent deployment and repeated regression evidence are in
the private engineering repository. Four simulated recovery groups
passed, including partial staging preservation and rejection of a
damaged saved payload. These are not real power-loss or automatic
recovery tests. The hosted CI validates cross-builds, 23 manifest
entries, 28 NT 5.0 PE32 binaries and separate sandbox packaging;
it does not execute guest tests.

Original R6 remains a developer preview, not a released service pack.
The engineering QA changes were merged and main build checks passed
on 2026-12-13. Source and raw engineering evidence remain private.

### December 19 focused R6 qualification (evidence reviewed December 22)

The later focused qualification recorded a strict-warning NT 5.0 PE32 cross-build, 500 measured same-process resource lifecycle rounds (plus 20 warmups), stable observed handle counts, and 12/12 I/O contract checks including exact readback. A separate complete R6 media build passed its 23-entry manifest and 28-binary checks, including rejection of a deliberately corrupted fixture. An offline Windows 2000 SP5 uniprocessor guest passed installation, installed-runtime regression, deactivation/restoration, reboot integrity and three service and kernel lifecycle cycles. The guest shut down cleanly; the overlay structural check and original sealed baseline checksum matched. These are targeted results, not full system-update rollback, physical hardware or broad application qualification.

### Next qualification steps

- **December 22:** Hosted build/package CI passed for the exact reviewed candidate, including the R6 cross-build, package and PE-header validation, and separate sandbox packaging. This CI workflow does not execute the guest or the lab-only tests; the December 19 guest evidence above remains separate.
- Original authored source scope has received a path-specific license review; inherited dependencies remain excluded and the approved subset alone does not reproduce a complete R6 build. Resolve remaining provenance/dependency issues before considering any source distribution.
- Keep SP5 unchanged. Perform additional focused offline guest and representative application checks only where candidate changes warrant them, rather than repeating passing evidence.
- Update this public status and the roadmap when evidence changes. Actual source publication still requires separate maintainer approval.

No new guest tests were run for this December 22 status refresh, and SP6 remains unreleased.

## SP7–SP10 — limitations

SP7 HTML5 results used a separate obsolete browser, not an integrated
new HTML engine. JavaScript is for trusted terminating scripts only.
Lua and the selected utilities have only smoke-test evidence. Python
and Perl extraction were not independently qualified in SP7.
SP8 and SP9 capabilities are inherited prototypes and proposed
architecture, not completed generations. SP10 is integration planning.

## Qualification policy

See [roadmap](ROADMAP.md). For this hobby project, use proportionate, targeted testing. A successful build, one normal boot (and one reboot for system changes), representative existing Windows 2000 applications, and a focused smoke test are normally sufficient. Check rollback once when an installer or kernel change warrants it. Run a soak test only for changes where it is useful, for no more than two hours; reuse prior passing evidence and do not repeat unaffected suites. Longer campaigns, repeated installations, large boot series and exhaustive stress matrices are not routine release requirements. Record known limitations and move on.

Preserve original installers and reference
disks, record source revision and hashes, test in isolated guests,
separate smoke tests from release gates, and retain evidence of
failures. No public web exposure, production use or sensitive data.
No distribution of proprietary inputs or guest disks.
