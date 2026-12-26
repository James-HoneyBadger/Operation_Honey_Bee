# Brassyn package manager prototype

Experimental research, not an SP8 release. Independent native Win32 C code. The classic GUI catalog is intentionally read-only. The separate fixture CLI is the first transaction prototype; it supports only one synthetic known text payload.

## Build on a modern host

```sh
i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -Werror -Os -mwindows -Wl,--major-subsystem-version,5,--minor-subsystem-version,0 -o CATALOG.EXE catalog.c -lcomctl32
i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -Werror -Os -Wl,--major-subsystem-version,5,--minor-subsystem-version,0 -o FIXTURE.EXE fixture.c
```

Run `CATALOG.EXE --selftest` and `FIXTURE.EXE --selftest` in a disposable Windows 2000 guest. Results go to COM1 when present. The latter creates a private temporary directory, refuses invalid fixture input, installs one file, checks exact bytes (not yet general SHA-256), refuses duplicate install, preserves an unexpected user file, removes and reinstalls. A failed self-test leaves its workspace for inspection.

Manual commands from a dedicated local private working directory: `fixture list`, `fixture info`, `fixture install GOOD.TXT --confirm`, `fixture verify`, `fixture remove --confirm`. The expected file contains the ASCII text "Brassyn SP8 offline package fixture" followed by CRLF. Do not run in shared directories or production installations.

Scope limitations: the fixture installer does not yet use the separately implemented manifest parser and general digest verifier, and has no dependency resolution, download, privilege escalation, system DLL modification, arbitrary archive extraction, or GUI install integration; do not interpret success as qualification of a general package manager. Crash recovery, concurrent processes, hostile/reparse path cases, tamper tests and interrupted writes need additional design/testing before enabling arbitrary packages. Code is an experimental implementation for the personal source-only project.

## Digest verifier

`digest.c` is an independent portable C99 SHA-256 verifier, intended for integration into the package manager after review. Build:

```sh
cc -std=c99 -O2 -Wall -Wextra -Werror -o digest-host digest.c
i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -Werror -Os -Wl,--major-subsystem-version,5,--minor-subsystem-version,0 -o DIGEST.EXE digest.c
```

Run `DIGEST.EXE --selftest` (four standard vectors; COM1 marker on Windows), `DIGEST.EXE hash FILE`, or `DIGEST.EXE verify LOWERCASE_SHA256 FILE`. Returns 0 for matching, 1 for mismatch, 2 for invalid expected digest or read error. Use only local, trusted ordinary files; this standalone tool does not validate path ownership, package provenance, signer identity or manifest authenticity. It is not yet wired into the installer. No dependencies on newer Windows crypto APIs.

## Manifest verifier

Build `manifest.c` with the digest library:

```sh
i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -Werror -Os -Wl,--major-subsystem-version,5,--minor-subsystem-version,0 -DBRASSYN_DIGEST_LIBRARY -o MANIFEST.EXE manifest.c digest.c
```

Format v1, fixed order, ASCII with newline after every line (LF or CRLF). Example for a file GOOD.TXT containing the three bytes abc:

```text
BRASSYN-PACKAGE-1
id=fixture
version=1.0
payload=GOOD.TXT
sha256=ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad
```

`MANIFEST.EXE --selftest`, `MANIFEST.EXE check TEST.MFT`, `MANIFEST.EXE verify TEST.MFT GOOD.TXT`. The verifier rejects malformed/extra/duplicate fields, traversal, device basenames and malformed SHA-256; compares the explicit payload basename and digest. This is a read-only single-file prototype, not an authenticity or path ownership guarantee. It does not install or execute anything. General transactions, dependencies, atomic staging and recovery remain to be implemented.
