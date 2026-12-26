# SP8 browser qualification fixtures

Research only. Never place an unsupported Windows 2000 guest on the public internet. No third-party browser binaries, certificate keys, generated ISO or guest images are distributed. All browsers remain experimental.

## Offline multimedia and endurance

Generate short original non-musical media test signals on a modern host with FFmpeg (versions and exact hashes should be logged per build):

```sh
ffmpeg -f lavfi -i 'testsrc2=size=96x64:rate=8:duration=3' -c:v libvpx -b:v 35k -an TEST.WEBM
ffmpeg -f lavfi -i 'testsrc2=size=96x64:rate=8:duration=3' -c:v libx264 -pix_fmt yuv420p -preset ultrafast -b:v 45k -an -movflags +faststart TEST.MP4
ffmpeg -f lavfi -i 'sine=frequency=440:sample_rate=8000:duration=1' -c:a pcm_s16le TONE.WAV
```

Rename/copy media.html to MEDIA.HTM alongside the three files; mount immutable local ISO in guest. Open file URI, keep it foreground, no sign-in. The fixture reports observed playback progression, JS heartbeat, and a 30-minute soak requiring all media results, at least 1600 timer ticks and no gap >=30 s. Muted media progress is not proof of audible sound; audio-device testing is separate. If needed, test user-initiated playback; do not adjust acceptance criteria after observing failures. Capture screenshots at start and 10/20/30 minutes, process status and resource usage; classify each independently and report failures, incomplete runs and environmental contention. Local downloads and profile restart are separate gates.

## TLS (separate disposable overlay)

Generate an ephemeral RSA-2048 SHA-256 test CA with CA basic constraints/key usage and a short-lived server leaf with serverAuth and IP SAN 10.0.2.100. Generate a separate untrusted self-signed leaf for the same IP. Save PEM certs/key files locally with restricted permissions as leaf.pem/leaf.key and bad.pem/bad.key. Bind the fixture server only to 127.0.0.1; run tls-server.py in that directory. It listens on 28443 (TLS1.2 only), 28444 (TLS1.3 only), 28445 (untrusted cert), echoes negotiated protocol/cipher and logs successful requests. Verify on host first using the test CA, with untrusted leaf rejected. Never copy keys into guest or repo.

Example QEMU configuration, *not a bridged or unrestricted adapter*: `-netdev user,id=lab,restrict=on,guestfwd=tcp:10.0.2.100:443-tcp:127.0.0.1:28443,guestfwd=tcp:10.0.2.100:444-tcp:127.0.0.1:28444,guestfwd=tcp:10.0.2.100:445-tcp:127.0.0.1:28445 -device pcnet,netdev=lab`. Verify actual guest NIC, IP and isolation first; no public DNS or routes. If driver is unavailable, mark blocked; no unqualified driver. Only in the disposable overlay import the test CA certificate (DER .CER) using the appropriate local trust store, with explicit confirmation. Test both trusted endpoints and untrusted endpoint; never ignore certificate errors or use insecure switches. Match server logs and guest UI. Discard test trust and overlay after use; expired/wrong-name certificate cases follow before release. Host validation is not guest qualification.

Tests are bounded functional evidence, not a claim of modern browser or OS security.
