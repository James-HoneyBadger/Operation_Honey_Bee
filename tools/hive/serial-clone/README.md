# Cloning Time Warp 2000 over COM1

The Windows 2000 VM on my Dell has no network card. It does have a
serial port. On December 15, 2026, I used it to clone
[Time Warp 2000](https://github.com/HoneyBadgerUniverseLLC/Time_Warp_2000)
from GitHub with Cygwin Git 1.7.9.

![Windows 2000 receiving 36 objects over COM1](../../../docs/screenshots/Time_Warp_2000-live.png)

## How it worked

1. [go.sh](go.sh) sets GIT_SSH to [bridge.exe](bridge.c) and runs
   `git clone -b main github.com:HoneyBadgerUniverseLLC/Time_Warp_2000.git`.
   The SSH-style address gets Git to start the helper. No SSH login takes place.
2. The helper opens COM1 at 38,400 baud, 8N1, and sends TWG1.
   [relay.py](relay.py) on Debian reads the other end of the virtual
   serial port. It asks GitHub for the repository's refs over HTTPS,
   strips the HTTP service announcement and sends the Git data to the guest.
3. Git picks the objects it wants. The helper collects the request through
   the Git protocol's done packet. The relay posts those bytes to GitHub's
   git-upload-pack endpoint and returns the reply. Each serial message
   after TWG1 starts with a four-byte little-endian length.
4. Windows 2000 Git unpacks the objects, resolves deltas and checks out main.
   The Dell handled HTTPS. The live test CD contained only the helper
   and two scripts. An earlier bundle test was separate.

Git received 36 objects and resolved three deltas. The checkout had 18
tracked files, a clean status and a successful `git fsck --full`.
HEAD matched [d482114](https://github.com/HoneyBadgerUniverseLLC/Time_Warp_2000/commit/d48211449da5fad36f29e34ceb41e7206950a07e).

## Repeat the experiment

Use an isolated lab guest with the [Cygwin launchers](../) and
[Git tools](../plus/). Give COM1 a libvirt PTY and leave it free of
other console clients. On Debian, edit the VM name in relay.py to match
`virsh ttyconsole YOUR_VM`. Use the same libvirt connection as the VM.

From this directory on the host, build a small CD with MinGW and xorriso.

```sh
mkdir media
i686-w64-mingw32-gcc -Os -Wall -s bridge.c -o media/bridge.exe
cp go.cmd go.sh media/
xorriso -as mkisofs -J -R -o clone.iso media
```

Mount clone.iso as D: and make sure /home/Time_Warp_2000 is unused.
Run `python3 relay.py` on Debian with curl installed. Leave Python assertions
enabled. When it prints ready, run `D:\go.cmd` in the guest within 90 seconds.
The script checks the recorded commit. If main has moved, independently
check the current GitHub SHA before updating the expected value in go.sh.

This one-shot relay is hardwired to one public repository. It assumes
a small, fresh clone with one request, an 8 KiB request limit and replies
under 500,000 bytes. There is no push, authentication or general fetch
support. The stored origin depends on a helper for future network access.
