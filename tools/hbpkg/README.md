# HBPkg 0.1 (lab prototype)

A little offline package manager for Honey Bee. It uses the existing
app-local Python 3.7.9 runtime rather than touching the Windows installer,
registry or system PATH. One ZIP archive contains a JSON manifest and
a small set of files, each with its own SHA-256.

## Build and use

On a host with Python 3.7 or newer, put your trusted payload files in a
working directory. For example, create hello.py and pack it:

    python mkpkg.py hello.zip hello 0.1 hello.py

Copy the ZIP and hbpkg.py onto an offline Windows 2000 guest.
Use a dedicated, writable directory for the package store; don't point the
manager at Windows, Program Files or shared user data. The parent directory
must already exist. From CMD:

    C:\PY379\python.exe hbpkg.py --root C:\HBPKG install hello.zip
    C:\PY379\python.exe hbpkg.py --root C:\HBPKG list
    C:\PY379\python.exe hbpkg.py --root C:\HBPKG verify hello
    C:\PY379\python.exe C:\HBPKG\hello\hello.py
    C:\PY379\python.exe hbpkg.py --root C:\HBPKG remove hello

Each package has its own directory. Existing packages are not overwritten.
Installation checks each digest before publishing the staging directory.
Removal first checks the package contents and refuses missing, modified or
unexpected files. Temporary staging lives on the same volume as the store.
After a failure or power loss, do not blindly delete .install-* or
.remove-* directories; inspect and recover them manually.

## Test record, December 15, 2026

Python 3.13.5 on Debian: 13/13 synthetic checks passed.
Python 3.7.9 x86 on Windows 2000 SP4 with BlackWingCat Extended Kernel v3.0e:
13/13 passed, including the complete command-line build/install/list/verify/
remove cycle and executing a script from the installed package.

The Windows test ran on a disposable 768 MiB KVM guest with no NIC,
using a new writable qcow2 overlay backed by the shut-down SP5 CleanQA-B
disk. Source files were delivered on read-only CD media, with results
captured through COM1. A first run failed to locate hbpkg when launched
from CD because the app-local Python isolated its import path. The test
and build helper now explicitly add their own trusted script directory.
The second run passed. No Python installation changes were needed.

[Guest serial output](windows2000-test.txt) |
[Windows 2000 screenshot](../../docs/screenshots/HoneyBee-HBPkg-Windows2000.png)

To repeat, keep the three Python files together and run python pkgtest.py.
The test uses a temporary directory and synthetic payloads; it does not
modify the installed Windows system. Use --serial only on a Windows lab
guest with an available COM1 and a collector.

## Scope and limits

Only flat, single-version packages with portable ASCII filenames are
supported (64 files and 16 MiB expanded payload including manifest).
There is no package index, automatic download, dependency resolution,
upgrade or uninstall scripting. Checksums detect corruption relative to
the supplied manifest; they do not authenticate the author or protect
against a replaced manifest. Do not run untrusted code or packages.
Use a private, trusted, non-reparse-point store and one package-manager
process at a time. No power-loss durability, concurrent installation,
third-party package redistribution or SP5 integration is established.
