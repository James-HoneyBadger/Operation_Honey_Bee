# SP8 community research and integration boundaries

2026-12-26. Historical computing, personal and noncommercial. Existing work is credited, not claimed as Brassyn's own.

| Project | Relevance and disposition |
| --- | --- |
| Gurgelmeyer USP5.1; Tomasz86 UR2 and UURollup; [Windows archives](https://twilczynski.com/windows/) | Historical consolidation of post-SP4 updates; document update order and prerequisites rather than bundling proprietary updates. |
| [BlackWingCat Extended Kernel](https://win2k.org/blog/2019/03/10/1980734/) and WildBill | Existing API-extension lineage. Retain the known baseline; identify exact API and version requirements, not blanket compatibility. |
| [Legacy Update](https://legacyupdate.net/) | Historical official updates, not continuing OS security support. Reference as an optional baseline preparation method; no network access in the test guest. |
| [pmfow](https://github.com/MasterJayanX/pmfow) | GPL-3.0 command-line package manager for legacy Windows. Current declared support starts at XP. Study workflow; Brassyn's independent NT5.0 code retains its own licensing, with no copied pmfow code. |
| [Roytam1 installer](https://i430vx.net/projects/rtbinst.htm), [RetroZilla](https://rn10950.github.io/RetroZillaWeb/) | Browser comparison candidates after primary Supermium/Chromium tests. |
| [AHCINT](https://github.com/Retro-Driver-Consortium/rdc-ahciwin) | GPL-3.0 AHCI driver reports W2K support, SSD TRIM and large disks. Park for SP9; first test on nonboot disposable disks. |

No third-party software is integrated into the SP8 source tree merely on the basis of this research. Confirm license and exact artifact provenance before including code or redistribution, and retain upstream notices. Use existing project behavior for the classic desktop, original NT5.0 controls and offline workflows. Do not distribute Windows system binaries, drivers, keys, guest images or browser packages. No public internet/security claim.
