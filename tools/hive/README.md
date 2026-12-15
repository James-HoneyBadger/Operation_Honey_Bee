# Honey Bee desktop tools

These are standalone 32-bit programs for the Windows 2000 lab. The source
lives here so you can build the utilities without the private development tree.
The test machine ran Windows 2000 Professional SP4 with the extended kernel.

## Build and try them

On Linux, install GNU Make and the 32-bit MinGW-w64 C cross compiler.
Run `make -C tools/hive` from the repository root. To select a different
compatible compiler, pass `CC=/path/to/compiler` to Make.

On a disposable VM, take a checkpoint and copy the five EXEs to
`C:\HBHive`. No registration or system PATH changes are required.
Start with `HBFILES.EXE`. The file utility and the operator station run
without a Unix environment. The station's F5 button opens HIVE.EXE.

| Program | What to try |
| --- | --- |
| HBFILES.EXE | Choose a folder and click **Largest files**. Double-click a row to select the file in Explorer. **Find text** searches file contents using a case-insensitive ASCII byte sequence. |
| HIVE.EXE | Open CMD, MSYS or Cygwin, or run **Test all**. The system readout refreshes every three seconds. |
| HBENV.EXE | Use `cmd`, `msys`, `cygwin`, `ver` or `test` as the argument. Shell paths are set inside the launcher process. |
| HBVER.EXE | Report Windows, kernel32 and Cygwin file versions, available RAM and the launcher environment. The API check alone cannot identify an extended kernel release. |
| HB3090.EXE | F1 submits a simulated job, F2 changes the display color, F3 cycles messages and F4 clears the complaint field. The clock and memory readings are real. |

### File operations

Scans show up to 100 results by logical size. The byte total covers all
files encountered, including nonmatches. Skipped entries include unreadable
paths, reparse points and paths too long for the Win32 APIs used here.
A binary file can match. UTF-16 text search is outside this version.

**Compare two files** reads both files byte for byte. **Verified copy**
requires a new destination name and reads the copy back. Check the status
before relying on a copy. A failed verification can leave an unverified
file behind. The comparison covers the main data stream only.

### Reproduce the three-shell check

Supply your own compatible 32-bit runtimes. The following paths match
the test VM. Keep legacy software offline.

- MSYS Bash goes in `C:\HBDev\msys\bin`, with MinGW-w64 GCC in
  `C:\HBDev\gcc\bin`. Create `C:\HBDev\home` and `C:\HBDev\demo`.
  Copy [hello.c](hello.c) to the demo folder. In MSYS Bash, run
  `cd /c/HBDev/demo && gcc hello.c -o honey.exe`.
- The Cygwin root is `C:\HBCyg`. Provide `bin`, `home` and `tmp`.
  Put [cyg.cmd](cyg.cmd), [cygchild.cmd](cygchild.cmd) and [test.sh](test.sh) in that root.
  Invoke cyg.cmd only. The helper exits its own CMD process.
  The script uses Bash, uname, cygpath, mkdir, rm, rmdir, head,
  cat, ls, grep, sed, sort, diff wc, touch, cp, mv, sha256sum, cut, tr, uniq and tail. Keep LF endings in test.sh.
- Run `C:\HBHive\HBENV.EXE test`. CMD runs honey.exe. MSYS reports
  the GCC target and runs the same program. Cygwin runs test.sh.
  A zero exit status means all three child processes succeeded.

To remove the tools, close them and remove only the files and shortcuts
you added. The MSYS and Cygwin installations are separate.

## Dell KVM results, December 14, 2026

- [Three shells passed](../../docs/screenshots/HoneyBee-panel-test.png).
  The Cygwin test passed with a filename containing a space and checked
  the expected exit status of grep and diff on nonmatching input.
  The published script was also rerun from CD with a temporary working
  directory. The original installed lab script uses fixed filenames in
  /home. Use the published script for repeat testing.
- `HBFILES.EXE /test` returned zero. It checked a match across a 32 KiB
  buffer boundary, verified a copy, detected a one-byte change, refused
  an overwrite, and ranked a nonempty file ahead of an empty file.
  [Search](../../docs/screenshots/HoneyBee-desk-search.png) found one
  match among eight files. [Size ranking](../../docs/screenshots/HoneyBee-desk-largest.png)
  showed all eight. Notepad opened source and Calculator accepted input.
- [Job 3092](../../docs/screenshots/HoneyBee-job3092.png) completed
  with simulated condition code 0000.
- One cmd.exe memory error appeared during the initial installation
  batch. Its cause remains unknown. Subsequent shell checks passed.
  Clean installation, restart, removal and broader application testing
  remain open.

The Cygwin Time Machine snapshot was dated 2012-12-31 16:11:19
(setup timestamp 1356999079). The package sizes and MD5 values matched
the downloaded index. The index came over HTTP without a verified
signature, so this does not establish authenticity. No archived packages,
guest images or third-party binaries are included.

### Dell KVM follow-up, December 15, 2026

From a fresh CMD window, run the CD copy with
`C:\HBCyg\cyg.cmd /cygdrive/d/test.sh` and check `echo %errorlevel%`
on the next line. The script expects the lab installation under C:\HBCyg.

The expanded script passed twice. It creates a directory with a space
in its name, checks an empty file, copies and renames a file, and checks
the SHA-256 of abc before and after appending a byte. It also extracts,
uppercases, sorts and deduplicates names and checks the final line.
The second run [reported Bash exit 0](../../docs/screenshots/HoneyBee-coreutils.png).

The dialog in that screenshot appeared on the first attempt to run
D:\run.cmd in an existing console. CMD reported a write to address zero
at 0x77fcd79a. It remained visible during the successful retries.

### Repeated CMD calls

On the same guest, ten out of ten CMD processes hit an access violation
(0xc0000005) during repeated nested calls to the old launcher with
--version. A reduced batch file reproduced the exception with SETLOCAL,
environment changes and EXIT /B alone. Explicit ENDLOCAL did not fix
the nested test. The underlying Windows fault is still unidentified.

The new launcher sets up the environment in a separate CMD process.
The parent keeps its directory and environment. The child uses EXIT
to return Bash's status. All ten repeat trials completed with zero.

For a regression check, put check.cmd, fail.sh and test.sh at the root
of drive D. Run D:\check.cmd three times from the same console.
Expect both exit lines to show 37 and the check itself to return zero.
[Installed launcher results](../../docs/screenshots/HoneyBee-cmd-retest.png).
The original D:\run.cmd also passed in that console. This test did
not repeat the original installation.
