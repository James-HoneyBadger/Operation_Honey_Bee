# SP5 compatibility qualification

Operation Honey Bee uses SP5 as a project milestone, not as the name of
Microsoft's official service pack or the community's Unofficial SP5.1.

## Selected path

Licensed English Windows 2000 Professional SP4 -> KB891861 v2 ->
Windows Installer 3.1 v2 -> BITS 2.0 -> KB951748 v2 -> IE6 SP1 ->
BlackWingCat v3.0e using the vendor prerequisite procedure ->
application-local CPython 3.7.9 and its pinned dependencies.

Do not combine this path with USP5.1 or UURollup without separate testing.
Do not distribute proprietary installation media, keys, or third-party binaries.

## Qualification record, 2026-12-12

- All eight archived inputs matched the existing SHA-256 manifest.
- The original installation ISO matched its recorded local hash.
- The reference disk passed qcow2 structural inspection, but failed its
  historic byte-for-byte SHA-256 check. Preserve the original manifest
  and disk. A valid qcow2 structure is not proof of an unchanged guest.
- The second laboratory guest (Phoenix-QA-010, offline) resumed its MSI
  stage and displayed successful completion of KB893803 v2. Reboot
  initiated; further installed-version checks are required.
- Lazarus-Stage1 is a separate historical application-compatibility
  environment. Its current configuration includes networking; it is
  not the offline qualification reference. No changes made to that guest.
- Python 3.7.9 previously passed six smoke tests on Lazarus; a complete
  independent installation and post-reboot test remain outstanding.

## Required gates (historical December 12 checklist)

1. Establish a fresh licensed SP4 installation with no NIC, record a
   clean shutdown hash and retain the base image unmodified.
2. Use separate writable copies or overlays. Hash the offline base and
   check its image structure before and after the experiment.
3. At each stage record the exact package, exit status, installed
   version, reboot result, and checkpoint. Vendor prompts may require
   interactive review; a zero installer exit does not prove installation.
4. Confirm two independent completed installations, exact component
   versions, rollback, and the six Python functional tests after reboot.
5. Record compatibility failures separately from successful application
   launches. Complete source/license and provenance review before release.

No SP5 release approved. SP6 and SP7 remain separate workstreams.

## MSI and BITS follow-up

Phoenix-QA-010 returned to its desktop after the MSI reboot. Running
msiexec /? displayed Windows Installer 3.01.4000.1823. The BITS 2.0
KB842773 wizard then reported successful completion; restart requested.
BITS service/version and post-reboot behavior remain to be verified.
The guest still has no network interface. No changes to other guests.

Evidence: MSI version (historical evidence retained locally),
BITS completion (historical evidence retained locally).

## BITS and DNS follow-up

Phoenix-QA-010 returned to its desktop after the BITS restart. The
command `net start bits` reported successful service startup. This
verifies local service startup, not a network transfer or exact file
version. The KB951748 v2 DNS hotfix then reported successful wizard
completion. Restart requested; installed-version verification pending.

Evidence: BITS service (historical evidence retained locally),
DNS completion (historical evidence retained locally).

## IE6 and native prerequisite smoke test

The independent offline guest booted after KB951748 v2, and Add/Remove
Programs listed the rollup, KB842773, KB951748-V2 and MSI 3.1.
The offline IE6 SP1 setup completed, restarted, finished its browsing,
Internet and system services initialization, and returned to the desktop.

A newly built native PE32 NT 5.0 probe ran from separate read-only media.
All nine tests passed:

| Probe | Observed result |
|---|---|
| OS version | NT 5.0 build 2195 SP4 |
| MSI library | 3.1.4000.2435 |
| BITS library | 6.6.2600.1596 |
| BITS service query | state 1 (stopped); startup tested separately earlier |
| DNS library | 5.0.2195.7280 |
| IE browser library | 6.0.2800.1106 |
| Temporary file I/O | PASS write, flush, read, delete |
| Thread lifecycle | PASS |
| Child process | PASS exit code 42 |

SP5 smoke RESULT 9/9. Build used i686 MinGW-w64 with static libgcc
and NT 5.0 PE version fields; imports ADVAPI32, KERNEL32, msvcrt and
VERSION. Test ISO SHA-256:
125f944aba948a3c82ac85dd5ce82f13a57c740dc86cb62569248db7079569ab

See tests/sp5 for source and build instructions. The installation disc
was restored after the test. No network connection, transfer, exact
authenticity verification, power-loss test or extended kernel test
performed. BITS was stopped at the time of the read-only service query,
which is not a failure. Full SP5 qualification remains open.

Evidence: registered updates (historical evidence retained locally),
IE6 setup completion (historical evidence retained locally),
native smoke test (historical evidence retained locally).

## Extended kernel prerequisite recovery, 2026-12-13

The vendor setup was resumed through the roots, IE6 QFE and customized
MSI prerequisite dialogs. The original QFE extraction argument
`/EXTRACT:.IE6` created a directory named `.IE6`, whereas the following
vendor commands expected `IE6`. The guest reported missing paths.
Customized MSI setup then requested reboot, and the guest returned
to its desktop.

In C:\KERNEL\update\.IE6\update, the expected original QFE INF
and update.exe were present. Preserved updatebr.inf as updatebr.bak,
copied update_w2k_RTMQFE.inf to update.inf, and ran the vendor-prescribed
update.exe /passive /norestart using the actual extraction directory.
The wizard progressed through backup, installation and cleanup.
After clean reboot, rerunning the original vendor setup advanced
directly to Extended Kernel Options, without repeating prerequisite
prompts. Retained displayed default options. Exact installed file
versions remain to be recorded; no third-party files were changed
on the host or committed to the repository.

Evidence: extracted file inspection (historical evidence retained locally),
corrected execution (historical evidence retained locally).

## Extended kernel installation and first reboot

The vendor wizard reported successful completion of v3.0e
(KB935839/Mixed). On the first restart the known missing .NET ngen.exe
RunOnce dialog appeared, as in the original Lazarus experiment.
Dismissed the dialog without installing .NET. The desktop loaded.
Add/Remove Programs then listed Extended Kernel Project v3.0e,
KB2817183, KB842773, KB951748-V2, MSI 3.1 and Rollup 1.

Evidence: completed wizard (historical evidence retained locally),
first boot issue (historical evidence retained locally),
registered updates (historical evidence retained locally).

A second clean boot, exact installed-version checks, independent Python
tests, rollback and pristine reference reconstruction remain required
for full SP5 qualification. See the current [campaign status](../STATUS.md).

## Independent Python 3.7.9 installation

The consolidated offline installer was run in the newly extended
kernel guest. Its application-local Python and UCRT files copied
successfully. CPython reported 3.7.9, MSC v.1900, 32-bit Intel.
All six tests passed: SQLite, hashlib, zlib, threading, Unicode files,
and subprocesses. RESULT 6/6; exit 0.

Evidence: independent Python result (historical evidence retained locally).
A second boot and repeat test remain required, along with the remaining
SP5 release gates. No network exposure or production use.

## Second boot and repeated Python qualification

A clean shutdown and restart returned the independent guest to its
desktop without the earlier ngen.exe dialog. D:\INSTALL.BAT test
again reported Python 3.7.9, RESULT 6/6 and exit 0. The guest remains
offline. Exact version inventory, full rollback rehearsal and pristine
reference reconstruction are still open.

Evidence: second clean boot (historical evidence retained locally),
repeat Python results (historical evidence retained locally).

## Post-kernel native regression and recovery checkpoint

The extended-kernel qualification guest passed the nine native probes
again. Observed version inventory:

| File | Before kernel | After kernel |
| --- | --- | --- |
| msi.dll | 3.1.4000.2435 | 3.1.4001.5843 |
| qmgr.dll | 6.6.2600.1596 | 6.6.2600.1596 |
| dnsapi.dll | 5.0.2195.7280 | 5.0.2195.7284 |
| browseui.dll | 6.0.2800.1106 | 6.0.2800.2033 |

NT version remains 5.0.2195 SP4; extended kernel registration is v3.0e.
BITS service state 1 (stopped) is consistent with the read-only query.
These are selected installed file versions, not full system inventory.

The preserved pre-kernel qcow2 matched its historical SHA-256
63871a65518bd034ee15ce2e7efe52d340757c45671fb37bc7366b4aa01df218
and passed qemu-img check. This checkpoint is distinct from the earlier
SP4 reference with an unresolved historical hash mismatch.

Evidence: post-kernel regression (historical evidence retained locally).

## Checkpoint recovery rehearsal

The pre-kernel checkpoint was booted in a separate offline
Phoenix-SP5-RecoveryQA guest using a fresh writable qcow2 overlay.
The desktop loaded and all nine native probes passed. The MSI, BITS,
DNS and IE library versions matched the earlier pre-kernel inventory.
The recovered guest shut down cleanly; qemu-img check found no errors
in the overlay. The original checkpoint SHA-256 matched again after
the rehearsal. The previous polling command reported exit 1 despite
the explicit checksum OK and structural check results; these individual
results were inspected, not inferred from the process exit code.

This demonstrates bootable checkpoint recovery without modifying the
working extended-kernel guest. It is not a vendor uninstaller test or
a complete rollback from every failure mode. The original SP4 reference
hash discrepancy and clean-media reconstruction remain open.

Evidence: recovered desktop (historical evidence retained locally),
recovered native probes (historical evidence retained locally).

## Supplemental MacBook Pro QA-010 test — 2026-12-17

The recovered QA-010 guest ran offline on the Intel MacBook Pro. All 186 recorded five-minute samples passed both the native smoke suite (9/9) and Python suite (6/6), for 2,790 individual passing checks. Guest elapsed time reached 15 hours 25 minutes. The guest was shut down cleanly at the maintainer's request; the original 24-hour campaign was discontinued, not failed. The original CleanQA A/B baselines and install ISO were not located on the Pro; this recovered QA-010 overlay is separate supplemental evidence, not a continuation of the original B guest.

Future optional endurance checks are capped at two hours; do not repeat this completed evidence solely to satisfy a duration target. See the [practical hobby-project QA policy](../ROADMAP.md).


## Clean-install reconstruction, 2026-12-19

A separate archived pristine SP4 disk matched its own recorded SHA-256 and passed read-only qcow2 structural inspection. The historical disputed reference image and missing original CleanQA A/B images were not recovered or silently requalified.

Tested source revision: `7e0a42ae9e5629245d68a76f51eaf1cc9c6903cc`. All eight archived packages matched the existing pinned hashes. Preflight and synthetic tests passed (20/20 on macOS, 20/20 on Debian). The local installation ISO was rebuilt and its 328 filesystem nodes were read by xorriso. The ISO SHA-256 was `fdfb34cdd8ab1816c7b8d4e95505c928968b091065b513c4065361e35f8062ed`. This records this specific build, not guaranteed byte-identical ISO generation.

Each stage used the guest wrapper in an offline KVM guest. Separate read-only checkpoint copies were saved after powered-off structural checks.

| Stage | Observed result |
| --- | --- |
| Rollup KB891861 v2 | Wizard success; reboot; registered in Add/Remove Programs |
| MSI KB893803 v2 | Wizard success; reboot; msiexec 3.01.4000.1823 |
| BITS KB842773 | Wizard success; reboot; local service start successful |
| DNS KB951748 v2 | Wizard success; reboot; registered |
| IE6 SP1 | Offline initialization complete; native 9/9 |
| Extended kernel v3.0e | Vendor .IE6 path defect reproduced; documented correction; registration; first and subsequent boots; native 9/9 |
| Python 3.7.9 | Embedded CPython plus app-local UCRT; six checks passed; shutdown/reboot; repeat 6/6 exit 0 and native 9/9 |

The focused recovery rehearsal booted a separate writable overlay from the sealed pre-kernel checkpoint. All nine native probes passed and returned the original selected component versions. Both guests shut down normally. The recovery overlay passed qcow2 check. The original pristine disk, installation ISO, and seven sealed stage checkpoints matched all nine checksum records after recovery.

| Selected DLL | Before kernel / recovery | After kernel / final |
| --- | --- | --- |
| msi.dll | 3.1.4000.2435 | 3.1.4001.5843 |
| qmgr.dll | 6.6.2600.1596 | 6.6.2600.1596 |
| dnsapi.dll | 5.0.2195.7280 | 5.0.2195.7284 |
| browseui.dll | 6.0.2800.1106 | 6.0.2800.2033 |

Totals: 36/36 native probe executions (four nine-test runs, including recovery), 12/12 Python checks (two six-test runs). No network transfer was tested. The unidentified virtual-device wizard recurred and was dismissed; removing the optional virtual balloon device did not eliminate the prompt. No ngen.exe error was observed this time. The legacy Internet Connection Wizard was closed without configuring a connection. Checkpoint recovery is not a vendor uninstall or power-failure test; broad application and bare-metal compatibility remain unqualified.

The current proportionate QA policy in [ROADMAP](../ROADMAP.md) applies. No additional endurance campaign is required solely for duration. The maintainer approved source-only SP5 release on December 19; independently verify input authenticity and retain third-party terms. Proprietary media and raw guest evidence remain local.
