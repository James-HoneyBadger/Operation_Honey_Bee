# Install and qualify Operation Honey Bee 0.1.0

Brassyn is a free, noncommercial historical computing experiment, not a commercial product. See [licensing](LICENSING.md). Use a disposable VM, not a production machine. Tested in offline Debian/KVM guests with i440fx, IDE disk/CD, Cirrus VGA, one vCPU, 1 GiB RAM, 12 GiB virtual disk, no NIC (historical Dell lab and December 19 reconstruction). Use a licensed English Windows 2000 Professional SP4 installation and create a powered-off backup. Do not combine this recipe with UURollup, USP5 or an alternate extended kernel.

## Stages

Mount the locally built disc as D: (adjust letter as needed). Open an Administrator command prompt. Run each command separately; inspect the installer and save a clean shutdown checkpoint before the next stage. The consolidated wrapper was rehearsed through all seven installation stages on December 19; vendor prompts still require operator review. Before building, run the read-only preflight: `python3 tools/build_media.py --inputs /path/to/local-inputs --check-only`. Preserve the pinned manifest.

| Command | Check before proceeding |
|---|---|
| D:\INSTALL.BAT rollup | Install KB891861 v2, reboot, verify Add/Remove Programs. |
| D:\INSTALL.BAT msi | Windows Installer 3.1 v2; follow reboot prompts. |
| D:\INSTALL.BAT bits | BITS 2.0; follow reboot prompts. |
| D:\INSTALL.BAT dns | KB951748 v2; reboot if prompted. |
| D:\INSTALL.BAT ie6 | Full offline IE6 SP1; reboot; verify IE version 6.0.2800.1106. |
| D:\INSTALL.BAT kernel | Run original BWC setup from writable C:\KERNEL; allow its roots, DNS, IE6 QFE and MSI prerequisite checks. Reboot and repeat as requested. Verify v3.0e entry and two clean boots. |
| D:\INSTALL.BAT python | Copy original embeddable Python plus application-local UCRT; run tests. |
| D:\INSTALL.BAT test | Repeat tests after reboot. |

The BWC WLU is extracted before mounting. Its setup may complain UPDATE.CAB is missing because the files are already extracted. Do not skip prerequisite checks. If QFE installation does not complete, stop and inspect the extracted update directory and vendor instructions; do not force registration or change DLLs blindly. Both independent rehearsals reproduced the vendor extraction-path error: the original command extracted into `.IE6` rather than `IE6`. Complete the customized MSI prerequisite and reboot when requested. Verify that `C:\KERNEL\update\.IE6\update` contains the expected original vendor INF and update.exe, preserve updatebr.inf as updatebr.bak, copy update_w2k_RTMQFE.inf to update.inf, and run the vendor-prescribed `update.exe /passive /norestart` from that directory. Reboot cleanly and rerun the kernel stage; it should advance directly to Extended Kernel Options. Retain the qualified default options. See the [documented path correction and evidence](sp5/QUALIFICATION.md#extended-kernel-prerequisite-recovery-2026-12-13). Do not apply this workaround to different packages or paths without inspection. The older lab observed a missing .NET ngen.exe RunOnce dialog on the first boot only; dismiss it if seen, verify the second boot, and record the issue. Do not install .NET simply to silence it.

If C:\IE6 or C:\KERNEL already exists from a different attempt, do not reuse it blindly. Restore the prior checkpoint and repeat from clean media. The wrapper does not independently verify every vendor installer outcome. If any stage fails or behaves differently, stop, preserve logs, and restore the checkpoint.

## Expected result

```
Python 3.7.9
PASS sqlite
PASS hashlib
PASS zlib
PASS threading
PASS unicode files
PASS subprocess
RESULT 6/6
Test exit 0
```

The test writes C:\PY379\RESULT.TXT and a synthetic SQLite database. It does not use networking, real documents or credentials. The embedded Python package lacks Tkinter and pip. Reboot persistence and full staged reconstruction were demonstrated on December 19; broader application compatibility and bare-metal testing are not qualified. In the reconstructed VM, an unidentified virtual-device wizard appeared on repeat boots and was dismissed without installing drivers. Do not enable networking or assume this proves all hardware support.

## Evidence

Rollup entry (historical evidence retained locally)
IE6 (historical evidence retained locally)
Extended kernel (historical evidence retained locally)
Initial missing runtime (historical evidence retained locally)
Successful Python qualification (historical evidence retained locally)

Consolidated installer test (historical evidence retained locally)
