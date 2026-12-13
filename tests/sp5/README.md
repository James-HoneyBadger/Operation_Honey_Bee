# Native SP5 smoke test

This probe uses documented Win32 APIs and runs on NT 5.0. Build on a
modern host with an i686 MinGW-w64 toolchain and static libgcc:

```sh
i686-w64-mingw32-gcc -Os -Wall -Wextra -Werror -static-libgcc \
  -Wl,--major-os-version,5,--minor-os-version,0,--major-subsystem-version,5,--minor-subsystem-version,0 \
  tests/sp5/baseline.c -o SP5TEST.EXE -lversion -ladvapi32
```

Mount the executable on a separate read-only test disc after completing
the vendor installers and restarting the offline guest. Run SP5TEST.EXE
from a command prompt. Expect nine passes and exit zero; any failed probe
returns exit one. No network connections or patch installation. Temporary
test data is created in the guest temp directory and removed. The MSI
and IE checks are minimum version-family checks; BITS and DNS report
readable file versions, not proof of an exact patch. BITS SCM status is
queried without changing service state. This is a smoke test, not an
authenticity audit, crash-recovery test, or full service pack qualification.
