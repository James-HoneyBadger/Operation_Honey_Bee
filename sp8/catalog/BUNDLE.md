# Experimental SP8 two-file package transaction

This is a bounded native CLI prototype also integrated into BRPKGUI as the third catalog entry. It is not a general multi-file installer. No general package catalog, remote acquisition, scripts, registry changes, system file replacement, or third-party binaries are supported. The working directory must be private and on a fixed local drive. Use only a disposable guest for qualification.

## Build

From sp8/catalog, with the same MinGW cross-toolchain used for BRPKG:

```sh
i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -Werror -Wno-unused-function -Os -DBRASSYN_DIGEST_LIBRARY -DBRASSYN_MANIFEST_LIBRARY brbundle.c manifest.c digest.c -o brbundle.exe
```

The unused-function exception is necessary because this prototype includes the existing single-file backend to reuse its private helpers. The resulting PE imports KERNEL32.dll and msvcrt.dll. Native Windows 2000 self-test is mandatory; compile alone is not qualification.

## Interface

```
brbundle --selftest
brbundle list
brbundle install SOURCE_DIR --confirm
brbundle verify
brbundle remove --confirm
brbundle recover --confirm
```

The only accepted source directory contains exactly two original payloads, FIRST.TXT (three ASCII bytes abc) and SECOND.TXT (zero bytes), and the two corresponding pinned BRASSYN-PACKAGE-1 manifests PARTA.MFT (bundle-a, version 1.0) and PARTB.MFT (bundle-b, version 1.0). Exact expected hashes are embedded in brbundle.c. The two-file package is installed as a single owned directory via a same-volume rename, not two independently visible installs. Invalid or missing second payloads are refused. Receipts record the pinned identities and integrity, unexpected files prevent removal, and complete stages or receipt-owned interrupted removals can be recovered only when the directory contents match the expected set. An incomplete stage or a partially deleted receipt set is quarantined for manual inspection.

## Classic GUI

Build the combined interface:

```sh
i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -Werror -Wno-unused-function -Os -DBRASSYN_DIGEST_LIBRARY -DBRASSYN_MANIFEST_LIBRARY brpkgui.c manifest.c digest.c -mwindows -Wl,--major-subsystem-version,5,--minor-subsystem-version,0 -lcomdlg32 -lgdi32 -o brpkgui.exe
```

Launch from a private working directory. Select bundle 1.0, Install, and choose PARTA.MFT in the exact four-file source directory. Verify, Remove and Recover use the same native backend and exclusive store lock; mutating operations require explicit confirmation (default No). Native self-test and actual GUI install, verify, remove and simulated complete stage recovery passed on the isolated NT5.0 QA guest. This verifies the fixed bundle, not arbitrary packages.

## Remaining gates

- Integrate a bounded general multi-file manifest and catalog into the existing native CLI and classic GUI.
- Test actual disk-full, denied-write, abrupt shutdown, group update/rollback, path adversarial cases and negative GUI interaction cases.
- Test dependencies between bundles and single-file packages, version upgrades and genuine application packages after license review.
- Verify exact SP7 baseline and clean install/upgrade, not just the restored SP5-based lab image.
- Preserve original, offline-first, noncommercial historical computing mission; no release until applicable gates pass.
