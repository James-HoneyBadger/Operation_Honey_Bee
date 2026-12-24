# HB Brassyn SP7: getting started

SP7 is a free, independent, noncommercial historical computing experiment for 32-bit Windows 2000. The maintainer will never sell, monetize or commercialize HB Brassyn. The source licenses remain unchanged; see the [licensing inventory](../LICENSING.md). It is not a Microsoft service pack or a modern, secure operating system. Use an **offline virtual machine** and a spare copy of your disk image, not your daily computer.

## 1. Get your VM ready

Start with your own licensed Windows 2000 Professional SP4 media. Follow [the SP5 reconstruction guide](https://github.com/James-HoneyBadger/Project_Brassyn/blob/v0.1.0/docs/INSTALL.md) to reach the HB Brassyn SP5 baseline; keep a clean snapshot. The combined smoke test’s temporary driver probe uses the original SP6 R6 source from the separate [SP6 developer preview](https://github.com/James-HoneyBadger/Project_Brassyn/releases/tag/sp6-r6-dev-preview-20261223). Build its two files `PHXKRNL.SYS` and `KRNLTEST.EXE` with the included SP6 build instructions.

## 2. Make the local SP7 CD

Download the following historical packages yourself and put them into a folder named `inputs`. Keep the listed filenames. The builder checks these archives against the SHA-256 values from the lab. They are not in this release.

- [Duktape 2.7.0](https://duktape.org/duktape-2.7.0.tar.xz) → `duktape-2.7.0.tar.xz`
- [Lua 5.5.1](https://www.lua.org/ftp/lua-5.5.1.tar.gz) → `lua-5.5.1.tar.gz`
- [Python 2.7.3 x86 MSI](https://www.python.org/ftp/python/2.7.3/python-2.7.3.msi) → `python.msi`
- [Strawberry Perl 5.12.3.0 x86](https://strawberryperl.com/download/5.12.3.0/strawberry-perl-5.12.3.0.msi) → `perl.msi`
- [UnxUtils historical archive](https://downloads.sourceforge.net/project/unxutils/unxutils/current/UnxUtils.zip) → `UnxUtils.zip`

On a Linux build machine install MinGW-w64 (32-bit compiler), Python 3, xorriso and 7-Zip, then from the repository root run:

```sh
./sp7/build-local.sh /path/to/inputs /path/to/sp6/build /path/to/brassyn-sp7.iso
```

This produces a private local disc image and checksum. Rebuilt binaries may differ with compiler version; `sp7/INPUTS.sha256` records the exact lab media inputs, not a promise of bit-identical output from arbitrary compilers. Do not redistribute the ISO or operating system files.

## 3. Use the toolkit inside Windows 2000

1. Boot your offline VM from its hard disk and attach the newly built ISO as its CD-ROM (drive D: in the lab). Log in as an administrator.
2. Open Start → Run, enter `D:\SP7RUN.BAT` and click OK. This assumes a clean guest with no existing `C:\PHXTOOLS` directory. The script installs/extracts Python and Perl, runs GNU, JavaScript, Lua, hardware inventory and the temporary driver lifecycle test. The results appear in the console and are mirrored to COM1 if configured. Do not rerun over an existing installation; restore your snapshot first.
3. Keep the console open until it prints `SP7_COMBINED_EXIT=0`. A nonzero result means a component failed; inspect the preceding output and keep the log in `%TEMP%\SP7-SMOKE.TXT`.
4. Python is installed under `C:\PHXTOOLS\PYINST`. Perl is extracted under `C:\PHXTOOLS\PERL`. To keep the portable tools on your hard drive, copy `D:\GNU` to `C:\PHXTOOLS\GNU`, `D:\LUA.EXE` to `C:\PHXTOOLS\`, and `D:\PHXJS.DLL` and `D:\JSTEST.EXE` together into a new `C:\PHXTOOLS\JS` folder, preserving their license notices. Run tools by explicit paths; do not overwrite system utilities or alter the global PATH.

## Limitations

- Duktape provides a bounded standalone trusted-JavaScript API. There is no new modern HTML engine or secure browser; the HTML5 reference page is a separate historical experiment.
- The hardware inventory is read-only except for disposable memory pages. The original SP6 telemetry driver is used as a temporary lifecycle probe, not a replacement hardware driver set.
- Python, Perl, GNU tools, Windows 2000 and associated browsers are obsolete. Use offline; internet and contemporary application compatibility are not claimed.
- SP7 contains separately qualified components, not a comprehensive Microsoft-style service pack or bare-metal compatibility guarantee.

See [qualification](QUALIFICATION.md) for actual results and screenshots.
