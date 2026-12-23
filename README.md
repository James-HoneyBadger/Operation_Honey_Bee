# Project Brassyn — SP10 development preview

22 December 2026. Source-only preview, not a release of completed SP10. Brassyn is an independent research and update-toolkit project for licensed 32-bit Windows 2000 Professional. Windows 2000 is unsupported and unsafe for ordinary internet-connected use. Use an isolated, disposable lab guest.

This curated snapshot includes original SP5 baseline probe source and preflight, tests, SP10 distribution gate and provisional audit documentation, and hash manifests. It intentionally excludes historical/provenance-pending prototypes and screenshots, all compiled binaries, Windows and BlackWingCat payloads, third-party archives, generated media, installers and private research. It is not an installable system update. No external download is required to run the synthetic distribution gate tests on a modern Python host.

    python3 -m unittest discover -s tests/sp10 -v

The SP5 native smoke test on Acer KVM returned 9/9 and exit zero. The [SP6 native setup and regression checkpoint](docs/SP6-NATIVE-CHECKPOINT.md) records 13/13 suites passed plus installed integrity, with clean shutdown. Remaining SP6 endurance and recovery gates and SP7–SP10 qualification are pending. The SP10 distribution gate passed 11 synthetic tests, but its binary allowlist remains empty. The version-specific licensing audit is pending. Do not use this snapshot as qualification, permission to redistribute third-party components, or a claim of security.

See [NOTICE.md](NOTICE.md), [SP10 distribution boundary](docs/SP10-DISTRIBUTION.md) and [audit checkpoint](docs/SP10-LICENSE-AUDIT.md). Existing licensing terms and exclusions apply. No affiliation with Microsoft or BlackWingCat is claimed.
