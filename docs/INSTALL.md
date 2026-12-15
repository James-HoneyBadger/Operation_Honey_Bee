# Install and qualify Operation Honey Bee 0.1.0

Use a disposable VM, not a production machine. Tested host: Dell OptiPlex 755 with Debian/KVM, i440fx, IDE disk/CD, Cirrus VGA, one vCPU, 1 GiB RAM, 12 GiB virtual disk, no NIC. Use a licensed English Windows 2000 Professional SP4 installation and create a powered-off backup. Do not combine this recipe with UURollup, USP5 or an alternate extended kernel.

## Stages

Mount the locally built disc as D: (adjust letter as needed). Open an Administrator command prompt. Run each command separately; inspect the installer and save a clean shutdown checkpoint before the next stage. The consolidated wrapper is newly assembled and requires a full clean-install rehearsal; the underlying interactive steps were exercised in the lab.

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

The BWC WLU is extracted before mounting. Its setup may complain UPDATE.CAB is missing because the files are already extracted. Do not skip prerequisite checks. If QFE installation does not complete, stop and inspect the extracted update directory and vendor instructions; do not force registration or change DLLs blindly. In the independent rehearsal, the original vendor command extracted into .IE6 rather than IE6. See the [documented path correction and evidence](sp5/QUALIFICATION.md#extended-kernel-prerequisite-recovery-2026-12-13) before repeating this stage. The lab observed a missing .NET ngen.exe RunOnce dialog on the first boot only; dismiss it, verify the second boot, and record the issue. Do not install .NET simply to silence it.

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

The test writes C:\PY379\RESULT.TXT and a synthetic SQLite database. It does not use networking, real documents or credentials. The embedded Python package lacks Tkinter and pip. Reboot persistence, full clean-install reproduction, broader compatibility and bare-metal testing are pending.

## Evidence

![Rollup entry](screenshots/stage1-programs.png)
![IE6](screenshots/ie6-verified.png)
![Extended kernel](screenshots/kernel-installed-programs.png)
![Initial missing runtime](screenshots/python-attempt1.png)
![Successful Python qualification](screenshots/python-ucrt-result.png)

![Consolidated installer test](screenshots/release-test-result.png)
