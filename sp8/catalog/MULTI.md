# SP8 variable-count offline package research

BRMULTI and the combined BRPKGUI share the same native transaction backend. Existing single-file and two-file entries remain intact. These are synthetic catalog fixtures only, not a general distribution channel.

## Manifest v2

Exact ASCII LF lines, final LF mandatory, no extra lines or embedded NULs:

```
BRASSYN-BUNDLE-2
id=multi-notes
version=1.0
count=1
file=README.TXT|2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824
```

One to sixteen entries; flat uppercase 8.3 filenames, no device names, duplicate names, subdirectories, reparse points or reserved BUNDLE.MFT name. Each payload is limited to 16 MiB (aggregate maximum 256 MiB); every listed file and the exact manifest are checked against SHA-256. The source directory must contain exactly the listed files and BUNDLE.MFT. IDs and versions use bounded ASCII tokens.

The manifest must match an independently reviewed catalog pin compiled into brmulti.c. Do not accept a pin solely because a downloaded manifest claims it. A version is an immutable reviewed identity; upgrades and catalog signatures are separate work. The current pins are for original one-file and three-file test packages only.

## Build and use

```sh
i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -Werror -Wno-unused-function -Os -DBRASSYN_DIGEST_LIBRARY -DBRASSYN_MANIFEST_LIBRARY brmulti.c manifest.c digest.c -Wl,--major-subsystem-version,5,--minor-subsystem-version,0 -o brmulti.exe
i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -Werror -Wno-unused-function -Os -DBRASSYN_DIGEST_LIBRARY -DBRASSYN_MANIFEST_LIBRARY brpkgui.c manifest.c digest.c -mwindows -Wl,--major-subsystem-version,5,--minor-subsystem-version,0 -lcomdlg32 -lgdi32 -o brpkgui.exe
```

```
brmulti --selftest
brmulti list
brmulti install multi-demo SOURCE_DIR --confirm
brmulti verify multi-demo
brmulti remove multi-demo --confirm
brmulti recover multi-demo --confirm
```

Use a private fixed-drive working directory and local fixed/CD source. Select a v2 catalog row in the GUI and its BUNDLE.MFT; mismatched catalog identity and files are refused. No execution, scripts, system file replacement, remote acquisition or registry changes. The existing workspace lock serializes cooperating package operations. Private workspace assumptions remain; hostile concurrent writes or an administrator modifying the catalog are not covered by this prototype.

All files stage before directory rename; source and staged content are hash-verified. Removal first renames the verified owned directory to a tombstone. Complete staging and receipt-owned partial removal can be recovered. Ambiguous or incomplete state is quarantined, and unknown files are preserved. These are simulated interruption tests, not power-loss durability guarantees.

Still required: real disk-full/denied-write/power-cut tests, version and dependency policy, updates/rollback, larger catalog review and exact clean SP7 upgrade qualification. Keep SP8 unreleased.
