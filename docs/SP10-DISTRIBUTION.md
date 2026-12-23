# SP10 commercial distribution boundary — owner decision 2026-12-22

Brassyn is an independent update/toolkit for licensed 32-bit Windows 2000 Professional, not an OS distribution. No publication/pricing authorization. The guest stays offline and unsupported/insecure; no security certification or compatibility guarantee.

## User-supplied prerequisites
Require the customer's licensed SP4 installation and separately acquired exact Microsoft updates, VC runtime and BlackWingCat Extended Kernel v3.0e (BWC.WLU). Preserve `inputs/SHA256SUMS`; read-only `tools/sp5_preflight.py` checks the pinned lab input set. It does not authenticate origin, grant rights, or prove native installation. Version/installed-state checks and clean guest acceptance remain pending. Never ship the locally generated SP5 disc, extracted proprietary files, guest images or keys. Customers obtain prerequisites themselves; do not proxy downloads or bundle them. Python may move from external to bundled only after exact archive and dependency review.

## Distribution audit
Maintain an exact artifact bill of materials: version, origin, SHA256, copyright, exact license, redistributability, linked/runtimes, corresponding source/build scripts, notices, and approval/evidence. For GPL/LGPL binaries attach exact corresponding source and required notices under applicable version terms; preserve recipient rights. Audit every extracted DLL and archive member, including dependencies, separately from upstream names. No unknown or ambiguously licensed file may enter release staging. A hash verifies identity, not rights. The initial release allowlist is deliberately empty: no binary distribution clearance implied.

The host-side staging verifier is an additional fail-closed boundary, not a license scanner or archive inspection. It accepts a flattened staging directory of individually approved files and rejects the known SP5 input hashes, known prerequisite basenames, unexpected files, symlinks, duplicate names, hash mismatches and incomplete entries. The review must inspect nested archive contents before approving an archive. Recheck the exact packaged artifact before any owner-approved release.

## Initial inventory (not clearance)
- SP5 inputs: ROLLUP1.EXE, MSI31.EXE, BITS20.EXE, DNSFIX.EXE, IE6SP12K.ZIP, BWC.WLU, vc_redist.x86.exe: external-only; Microsoft/third-party rights not granted. BWC author permission alone would not authorize Microsoft-derived content.
- python-3.7.9-embed-win32.zip: external pending review of PSF and embedded third-party terms, DLLs and exact archive; EOL.
- GNU pilot: cat, cut, diff, find, grep, gzip, head, ls, mkdir, mv, rm, sed, sort, tail, tar, tee, tr, uniq, wc, xargs; GNU aliases gfind/gsort/gmkdir; UnxUtils notices StdDisclaimer.html and UnxUtilsDist.html. Exact version/build/source mapping and all notices required; not cleared.
- MSYS Bash 3.1.23, GCC 4.6.3 prerelease, GNU Make, nano 2.5.3, pico, Cygwin and Lua prototypes: version-specific license/port patches/runtime libraries/source matching still required. Do not assume today's Cygwin license applies to 2012 DLLs.
- Pinned Cygwin plus archives: see tools/hive/plus/packages.sha256 (11 archives). Unsigned HTTP snapshot is provenance weakness; match original source packages and independently validate, not merely digest. Older OpenSSL 0.9.8x is obsolete; review its historical license and linking obligations.
- Git 1.7.9 (GPLv2), GNU findutils, gawk, gzip, tar (GPL family), unzip, bzip2/libbz2, less, zlib and OpenSSL: exact archive notices and dependencies pending. Do not grant on project-level license alone.
- Host tools (Python, 7z, xorriso, MinGW compiler, curl, GNU tar/coreutils): record separately; do not automatically bundle. Capture runtime libraries in guest output.
- Original public MIT/CC BY scope: see NOTICE.md; excluded inherited prototypes, hbtrace.c, screenshots, marks, private material and third-party input files remain excluded. SP6 approved source-only scope does not clear generated binaries. No restricted R6 transfer.

References for preliminary research: https://www.gnu.org/licenses/gpl-faq.html ; https://cygwin.com/licensing.html ; https://git-scm.com/about ; https://www.lua.org/license.html ; https://www.python.org/downloads/release/python-379/ ; https://www.microsoft.com/en-us/legal/intellectualproperty/copyright/permissions . Obtain exact version-specific license text and source receipts before disposition.

## Next gates
1. Inventory all candidate artifact bytes and dependencies, acquire exact license/source evidence; classify each external, allowed, or withheld. No commercial release until complete.
2. Validate BWC and other externally provided inputs before generating local-only setup media; verify installed versions and user-visible failure messages; no network fetching.
3. Qualify SP5 restored guest then SP6–SP10 in sequence; preserve sealed baseline and previous evidence. Verify installation, reboot, recovery, native application compatibility and final distribution separation. No proprietary files in shipped archive.
