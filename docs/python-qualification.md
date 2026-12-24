# CPython 3.7.9 x86 - Operation Honey Bee qualification
2026-12-12. Dell OptiPlex 755, KVM guest Lazarus-Stage1 (historical VM name), Windows 2000 SP4 with BWC extended kernel v3.0e. No network interface.
Original python-3.7.9-embed-win32.zip matches locally recorded SHA256 010cef379e1096cebf667e8f2c92a72dc455c927c7f7b8ca8e029975d81946bf. Not independent signature verification.
Baseline: original package copied to C:\PY379; loader reports missing api-ms-win-crt-runtime-l1-1-0.dll; version and script exit 128.
Second attempt: 41 UCRT/API-set DLLs from previously staged LibreOffice app-local runtime copied beside Python. Original Python binaries and system DLLs unchanged. Version and test exit 0.
Actual output: Python 3.7.9 (tags/v3.7.9:13c94747c, Aug 17 2020, 18:01:55) [MSC v.1900 32 bit (Intel)].
PASS sqlite, hashlib, zlib, threading, unicode files, subprocess. RESULT 6/6.
Evidence: screenshots/python-attempt1.png and screenshots/python-ucrt-result.png. Test source: ../guest/QUALIFY.PY. Runtime hashes: ucrt.sha256. Original lab retains full logs and media hashes.
Scope: initial smoke qualification, not exhaustive. Reboot repeat, extended SQLite rollback/durability, Tkinter, pip, TLS and XP comparison remain pending. Python 3.7 is end of life; use offline only. Existing BWC boot checkpoint retained.

Release media builder passed all eight input hash checks and all 41 UCRT hash checks. ISO built successfully; consolidated INSTALL.BAT test repeated 6/6 on existing guest (screenshots/release-test-result.png). Full staged installation from a clean SP4 VM remains pending. The IE6 screenshot has its product ID redacted.

Historical screenshot filenames above refer to locally preserved evidence, not images distributed with this revision.
