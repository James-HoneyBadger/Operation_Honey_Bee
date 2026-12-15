# Git on Windows 2000

[December 15, 2026 test on the Dell](../../../docs/screenshots/HoneyBee-Git-Windows2000.png)

Git 1.7.9 created a repository and committed a file with a space in
its name. Both a local clone and a clone from a Git bundle matched the
original file. The restored HEAD matched and git fsck --full passed.
This is a subset for offline work with trusted files. Keep GitHub access
on a current machine. Network transports and a cross-machine bundle
transfer were not tested. Use SHA-1 repositories and classic bundles.

## Repeat the test

Start with the [Cygwin setup](../README.md) and both CMD launchers.
On Linux, supply the 11 archives in packages.sha256 from the December
31, 2012 snapshot. These hashes identify the tested downloads. The
archive index was unsigned and fetched over HTTP. Use an isolated lab.

Run `bash build.sh /absolute/package/directory /absolute/plus.iso`
with GNU tar, coreutils, Python 3 and xorriso. Mount as D: and run
`D:\install.cmd` in an offline test guest. This adds missing files to
C:\HBCyg\bin without replacing existing files. It checks all 14 hashes
before testing. A failure can leave a partial install. Use a snapshot.
Run `D:\go.cmd` to repeat the tests. Look for Exit 0.

The tests also round-trip tar, gzip and bzip2, check a ZIP with unzip,
and exercise find, xargs, awk and less. Less ran with redirected output.
The initial installer hit Win32 error 6 twice while running Cygwin diff
in a loop. One sha256sum pass worked. The cause remains open.
