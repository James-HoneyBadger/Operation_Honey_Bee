# Project Brassyn — campaign status

Updated 2026-12-23. This is the canonical public milestone index for Project Brassyn (formerly Operation Honey Bee), an independent Windows 2000 hobby project. SP5 through SP10 are project research milestones, not official Microsoft service packs.

SP5 was published as [v0.1.0](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/v0.1.0) on December 19, 2026. SP5 remains the stable release; the [SP6 R6 source-only developer preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223) was published December 23 as a prerelease. Active engineering advances through SP7–SP10 on Acer Debian/KVM; commercial release remains gated. Qualified SP5 media and evidence remain immutable.

## Repository boundaries

- This repository: public compatibility research, staged installation
  recipe, SP5 test source and evidence, original historical native
  prototypes, roadmap and milestone status.
- The private Operation Honey Bee development tree holds the SP6 runtime,
  SDK, kernel experiments, security work, CI and SP7 prototypes
  pending licensing and release review. This public index is a
  milestone summary. Only the separately approved 67-file SP6 source subset and supporting documents have been published; private source outside this scope and media remain excluded.
- The existing v0.1.0-alpha.1 tag is a historical Python compatibility
  preview. v0.1.0 is the SP5 source-only release; sp6-r6-dev-preview-20261223 is the separate SP6 prerelease.
- Original public lab software and research documentation have scoped licenses; see [NOTICE.md](../NOTICE.md) and THIRD-PARTY.md. Inherited material remains under review.

## Milestone register

| Milestone | Recorded progress | Remaining qualification / development |
| --- | --- | --- |
| SP5 | Seven-stage offline reconstruction; native 9/9 on four runs; Python 6/6 twice; recovery and nine final checksum records verified | Released as v0.1.0; broader application compatibility and hardware prompts remain documented limitations |
| SP6 | R6 independent runtime deployment; repeated UP/SMP regression; 500 resource rounds, 12/12 then 22/22 I/O checks on a test-only successor; focused offline install/reboot/recovery and representative native applications | Hosted package, lab-fixture compile and isolated 67-path source-only build passed December 22; all 82 engineering paths match the native-tested snapshot, including 67 source-release paths; [SP6 R6 source-only developer preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223) published December 23; commercial clearance is separate |
| SP7 | Trusted JavaScript prototype, reference HTML5 tests, Lua smoke tests, seven GNU utilities and 17/17 host tests for a separate PE inventory research prototype (including two reproduced and corrected malformed-IAT cases) | New bounded-JavaScript host fixtures 13/13 and NT 5.0 cross-build, plus separate hardware inventory cross-build; Acer native hardware 14/14, JavaScript named/limit checks and Lua extended 8/8 passed; Python runtime retest, GNU/Perl, actual HTML engine embedding, driver functionality, integration and licensing remain |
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

R6 is a published source-only developer preview, not an official or installable service pack.
The engineering QA changes were merged and main build checks passed
on 2026-12-13. Private source outside the authorized subset and raw engineering evidence remain private.

### December 19 focused R6 qualification (evidence reviewed December 22)

The later focused qualification recorded a strict-warning NT 5.0 PE32 cross-build, 500 measured same-process resource lifecycle rounds (plus 20 warmups), stable observed handle counts, and 12/12 I/O contract checks including exact readback. A separate complete R6 media build passed its 23-entry manifest and 28-binary checks, including rejection of a deliberately corrupted fixture. An offline Windows 2000 SP5 uniprocessor guest passed installation, installed-runtime regression, deactivation/restoration, reboot integrity and three service and kernel lifecycle cycles. The guest shut down cleanly; the overlay structural check and original sealed baseline checksum matched. These are targeted results, not full system-update rollback, physical hardware or broad application qualification.

### December 20–21 supplemental native R6 qualification (evidence reconciled December 22)

A later, separately identified local QA snapshot retained the earlier R6 engineering files except for an expanded I/O test fixture. Offline NT 5.0 guest evidence records:

- **22/22** I/O contract checks and **500** measured resource lifecycle rounds after a harness-only correction to the initial setup invocation.
- Installed payload verification after reboot; three service and three kernel lifecycle cycles; native Notepad opened the exact synthetic text and Calculator opened and exited cleanly. An earlier Notepad test failed; the corrected diagnostic harness passed without product changes.
- Separate exit-status, four-group simulated recovery and selected API-presence inventory passed on retest. An earlier wrapper failed; the failure is retained.
- Six synthetic restricted-launcher assertions and native zero-exit marker were independently verified. The original wrapper exited nonzero due to marker whitespace; that wrapper failure is not relabeled as a passing run. This is limited synthetic sandbox behavior, not a security-boundary certification.

On December 22, the sealed SP5 checkpoint and all seven ancestors were located; all nine recorded baseline/media digests and 115 test-media manifest entries across five preserved runs matched. The checkpoint's QCOW2 structural check was clean. The distinct older CleanQA A/B chain remains unavailable after a further targeted engineering-archive search and is not substituted for the current baseline. An independent local backup and restoration exercise for the current chain completed on December 22. All nine recorded digests revalidated after restoration, each backing image and the independent flattened restoration passed structural checks, and virtual disk comparison reported identical contents. The restored standalone copy has no backing file. A functional guest boot from a fresh overlay of the restored copy remains pending; no boot or application result is inferred from disk checks. No additional guest was booted during this audit. On December 22 the exact expanded fixture was consolidated into a separate private QA branch, retaining the earlier reviewed candidate and adding a qualification register. Hosted cross-build/package checks passed on both branches; neither hosted run executes the lab-only fixture or the native guest.

### Next qualification steps

- **December 22:** Hosted build/package CI passed for the earlier reviewed candidate and the consolidated test-only successor, including the R6 cross-build, package and PE-header validation, and separate sandbox packaging. The CI workflow does not execute the guest or lab-only tests; native evidence remains separately attributed.
- Maintainer-confirmed GPL-3.0-only grants now cover 67 exact project-authored paths, including the ten inherited legacy dependencies. Eight historic files matched their original blobs; two were adapted. A subsequent private hosted job passed packaging, PE validation, sandbox compilation, lab-fixture compilation and an isolated allowlist-only build. An initial source-scope CI check failed due to container checkout ownership; a narrowly scoped correction passed the complete job. The full private repository, third-party inputs, licensed guest media and generated binaries are not covered by the source grant. The exact final QA candidate was compared against the native-tested engineering snapshot: all 82 engineering paths matched by blob and mode, including all 67 paths in the authorized source scope. The subsequent changes were CI, license and qualification documentation only. Existing native results therefore apply to the unchanged engineering source. The 67 source digests were checked and publication was authorized and completed December 23.
- Keep SP5 unchanged. Perform additional focused offline guest and representative application checks only where candidate changes warrant them, rather than repeating passing evidence.
- Update this public status and the roadmap when evidence changes. Additional source or commercial publication requires separate maintainer approval.

### December 23 publication and Acer checkpoint

- [SP6 R6 source-only developer preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223) was published with maintainer approval. [Dedicated SP6 source ZIP](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp6-r6-dev-preview-20261223/Project-Brassyn-SP6-R6-source.zip) and [SHA-256 checksum](https://github.com/James-HoneyBadger/Project_Brassyn/releases/download/sp6-r6-dev-preview-20261223/SHA256SUMS). The dedicated SP6 archive contains 67 authorized GPL-3.0-only project source files and five supporting license, manifest and documentation files. GitHub-generated source archives refer to the public repository baseline, not this payload. No generated binaries, proprietary input packages, Windows media, guest images or private engineering history are distributed.
- All source digests and ZIP integrity passed; GitHub's uploaded archive SHA-256 matched `55c0609fecd4fbb5f69775f40c977053e26fdced71e85caad69b1270ffce466a`.
- Acer native SP6: installation and regression, 39 repeated suite passes plus three integrity checks, four simulated recovery groups, 22/22 I/O checks, 500 measured resource rounds with stable handles, reboot, sandbox and exit-status checks passed. These focused tests are not broad compatibility or security certification. The restored standalone SP5 backup guest boot remains pending; no new result is inferred.

### Next engineering gates

Acer native NT 5.0 hardware inventory passed 14/14, JavaScript assertions and limits passed, and Lua 5.5.1 extended assertions passed 8/8. Python 2.7.3 MSI extraction completed, but runtime start was blocked by missing MSVCR90.dll; a corrected full-MSI/CRT test harness is prepared, not yet run. GNU/Perl, actual HTML engine, driver feasibility, integration and dependency licensing remain open. After SP7, qualify SP8 communications/storage/cryptography, SP9 feasibility and isolation, and SP10 native integration, exact-candidate packaging and complete artifact-level redistribution audit. SP5 remains stable and commercial release requires separate approval.

## SP7–SP10 — limitations

SP7 HTML5 results used a separate obsolete browser, not an integrated
new HTML engine. JavaScript is for controlled offline research only. A new separate prototype introduces an allocation quota and bounded interpreter execution, with 13/13 independent Linux host fixtures passing and a successful NT 5.0 PE32 cross-build. The bounds are not a wall-clock guarantee or a security certification. Native JavaScript assertions and limits have since passed on Acer. A separate non-destructive NT 5.0 hardware inventory probe passed a strict cross-build, PE-header validation and 14 native checks; it does not yet establish driver compatibility or physical hardware support. The full SP7 scope remains required for release.
Lua extended native assertions passed 8/8; selected GNU utilities retain historical smoke-test evidence. Python administrative extraction succeeded but its native runtime test failed; Perl remains unqualified.
A separate SP7 PE inventory prototype passed 17 host tests following independent reproduction of two malformed import-address-table cases and a narrow file-backed bounds fix. This is not guest integration or a released browser. SP8/SP9 historical prototypes were reviewed: earlier filesystem changes would regress journal finalization/rollback, the feasibility probe used a potentially destructive fixed temporary name, and integration fixtures require isolated test directories and stronger precise-version and outcome checks. Unreviewed patches are preserved rather than merged. SP8 and SP9 capabilities remain research, not completed generations; SP10 is integration planning. A separate experimental host evidence-integrity checker passed 16/16 synthetic tests for exact-candidate, evidence-kind, missing/failed/skipped gate, path and SHA-256 validation. It checks the integrity of recorded claims; it does not execute guest tests or establish release readiness.

## Qualification policy

See [roadmap](ROADMAP.md). For this hobby project, use proportionate, targeted testing. A successful build, one normal boot (and one reboot for system changes), representative existing Windows 2000 applications, and a focused smoke test are normally sufficient. Check rollback once when an installer or kernel change warrants it. Run a soak test only for changes where it is useful, for no more than two hours; reuse prior passing evidence and do not repeat unaffected suites. Longer campaigns, repeated installations, large boot series and exhaustive stress matrices are not routine release requirements. Record known limitations and move on.

Preserve original installers and reference
disks, record source revision and hashes, test in isolated guests,
separate smoke tests from release gates, and retain evidence of
failures. No public web exposure, production use or sensitive data.
No distribution of proprietary inputs or guest disks.
