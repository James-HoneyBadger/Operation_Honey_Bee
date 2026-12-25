# Licensing and provenance inventory

HB Brassyn is a free, noncommercial historical computing experiment, not a commercial product. The maintainer will never sell, monetize, or commercialize it. This is a statement of intent, not a restriction on rights previously granted under any open-source or Creative Commons license. Windows and external components retain their own terms. An unsupported operating system is not thereby in the public domain.

## Scope

- **MIT:** original project lab scripts, tests and tools in the paths described in [NOTICE](../NOTICE.md), including the independently written SP7 source paths listed below. Exclusions in NOTICE apply.
- **GPL-3.0-only:** the separately released 67-file SP6 R6 source subset, six byte-identical public copies, and four identified original historical variants listed below. Independent components do not become GPL merely by sharing an archive; combined derivative works require their own analysis.
- **CC BY 4.0:** original project explanatory documentation as identified in NOTICE, not screenshots, marks or third-party material.
- **Excluded:** third-party content and artwork and any other inherited materials without an explicit grant. No third-party license claimed.
- License texts: [MIT](../LICENSE-MIT), [GPL-3.0](../LICENSE-GPL-3.0), [CC BY 4.0](../LICENSE-CC-BY-4.0).

## Inherited SP6 materials

The SP6 R6 archive's NOTICE grants GPL-3.0-only to the precise 67 source files in its SOURCE.sha256. This inventory compares the public SP7 release commit 423cdaeff70edcee0cae4531d51f6737c101b448 to the separately published SP6 R6 archive. The six matches retain the existing grant. The four original historical variants are expressly offered under GPL-3.0-only as described below. Their earlier SP6 counterparts retain their existing license.

| Public path | SP6 R6 archive path | Result |
| --- | --- | --- |
| `tools/hbtrace.c` | `sp6/diagnostics/hbtrace.c` | GPL-3.0-only; identical |
| `extensions/README.md` | `sp6/runtime/legacy/README.md` | GPL-3.0-only; historical variant |
| `extensions/build.sh` | `sp6/runtime/legacy/build.sh` | GPL-3.0-only; historical variant |
| `extensions/src/api_inventory.c` | `sp6/runtime/legacy/src/api_inventory.c` | GPL-3.0-only; identical |
| `extensions/src/phoenix_clock.c` | `sp6/runtime/legacy/src/phoenix_clock.c` | GPL-3.0-only; identical |
| `extensions/src/phoenix_clock.h` | `sp6/runtime/legacy/src/phoenix_clock.h` | GPL-3.0-only; identical |
| `extensions/src/phoenix_sync.c` | `sp6/runtime/legacy/src/phoenix_sync.c` | GPL-3.0-only; identical |
| `extensions/src/phoenix_sync.h` | `sp6/runtime/legacy/src/phoenix_sync.h` | GPL-3.0-only; identical |
| `extensions/tests/clock_test.c` | `sp6/runtime/legacy/tests/clock_test.c` | GPL-3.0-only; historical variant |
| `extensions/tests/sync_test.c` | `sp6/runtime/legacy/tests/sync_test.c` | GPL-3.0-only; historical variant |

The four differences are documentation/title/link paths (README), relative output paths (build script), and startup banner strings (two tests). Public Git history traces the original synchronization research to c4fe17c (Dec 12), the original clock and API inventory to 58b47dd (Dec 12), and the project-name/banner edits to 55ef754 (Dec 14). The private lineage record identifies the owner's HB_Project_Phoenix research branch at d208a69; it credits the wider Windows 2000 community but does not identify copied third-party binary material in these files. Comparing the actual changes shows only local paths, wording and banners, not upstream software imports. Maintainer James Temple explicitly approved the additional historical-variant GPL-3.0-only grant on December 24, 2026. Existing SP6 grants are unaffected. The hash inventory below identifies the pre-correction public blobs; the documentation-only removal of image references in extensions/README.md is covered by the same approved grant. Revised extensions/README.md SHA-256: `5b0bac7b8589b32fa2bdc1bd4b819f98a68d835ce9eca4dd4d4ddd1a8af22181`.

### Exact SHA-256 comparison

- `tools/hbtrace.c`
  - Public: `75dc52abd15420397aa5e2e94bf3209494b64c602c9d16cb3d207c013944e732`
  - SP6: `75dc52abd15420397aa5e2e94bf3209494b64c602c9d16cb3d207c013944e732`
- `extensions/README.md`
  - Public: `eb392dbf633247a541b89a034c4e1edfa51f9bcb3906b9028e7d90ac404df809`
  - SP6: `464076b1f185c002c8f4c5b0324fc71bdc6cf07bb7295f78d0088b57011088b0`
- `extensions/build.sh`
  - Public: `c5cae07a4130014759aff8c1c9221fefbed7aee45fa009c48bbdd1f9720af267`
  - SP6: `df145488870085e3ead33dab56e13e1c7966ea71edaca8f805fbdc53c6ce524c`
- `extensions/src/api_inventory.c`
  - Public: `fd88abc2e7b9ee921beb6ce78da0cbd6eb5d8c3d482e5600bc415abeb8561dea`
  - SP6: `fd88abc2e7b9ee921beb6ce78da0cbd6eb5d8c3d482e5600bc415abeb8561dea`
- `extensions/src/phoenix_clock.c`
  - Public: `a921e6cb543b9a4236c3d1eeac6e1c7a0243c9beee1197131d81f884d0578234`
  - SP6: `a921e6cb543b9a4236c3d1eeac6e1c7a0243c9beee1197131d81f884d0578234`
- `extensions/src/phoenix_clock.h`
  - Public: `2665926269c97dd0ab91139e664a44130fb5efa8256a5fe6501aa917df15e40b`
  - SP6: `2665926269c97dd0ab91139e664a44130fb5efa8256a5fe6501aa917df15e40b`
- `extensions/src/phoenix_sync.c`
  - Public: `8624ce44ffd32cbfee577509b2b9387bf9dfa7c8f392f2656fe5cfa8aa477476`
  - SP6: `8624ce44ffd32cbfee577509b2b9387bf9dfa7c8f392f2656fe5cfa8aa477476`
- `extensions/src/phoenix_sync.h`
  - Public: `7138303fc410608b0c6cd0329d69a9b81df3f9191dcae3bc8393618ea4685808`
  - SP6: `7138303fc410608b0c6cd0329d69a9b81df3f9191dcae3bc8393618ea4685808`
- `extensions/tests/clock_test.c`
  - Public: `9c5444c5fdea98d6b02efb1274cba233e0b9331e8906e3d6d3e9e90b1e4b8a59`
  - SP6: `c8e863d09265c37fc24237e2d9d08990ec975d78fd9d1d4b7195db0e19d9c156`
- `extensions/tests/sync_test.c`
  - Public: `bb9daaa3e84020817f1f12566fbfeb5e78742854a15fd1d54ccbbc22c5bd939c`
  - SP6: `8758d73d671ef1aa72751734b463db740d31044782d86a2925767af7bd6dd171`


## SP7 original source inventory

MIT applies to independently authored code below, subject to NOTICE exclusions. This file-level inventory avoids modifying executable scripts for a documentation-only correction. No upstream Duktape or Lua source is vendored by the SP7 recipe.

- `sp7/build-local.sh` — MIT for original project code
- `sp7/guest/GNUTEST.PY` — MIT for original project code
- `sp7/guest/HTML5.HTM` — MIT for original project code
- `sp7/guest/LUAEXT.LUA` — MIT for original project code
- `sp7/guest/LUATEST.LUA` — MIT for original project code
- `sp7/guest/PERLQA.BAT` — MIT for original project code
- `sp7/guest/PERLTEST.PL` — MIT for original project code
- `sp7/guest/PYQA.BAT` — MIT for original project code
- `sp7/guest/PYTEST.PY` — MIT for original project code
- `sp7/guest/SP7RUN.BAT` — MIT for original project code
- `sp7/sources/runtime/web/phxjs.c` — MIT for original project code
- `sp7/sources/runtime/web/phxjs_eval.c` — MIT for original project code
- `sp7/sources/runtime/web/phxjs_eval.h` — MIT for original project code
- `sp7/sources/runtime/web/phxjs_limits_config.h` — MIT for original project code
- `sp7/sources/sdk/phxjs.h` — MIT for original project code
- `sp7/sources/tests/sp7/hardware_probe.c` — MIT for original project code
- `sp7/sources/tests/web/host_js_test.c` — MIT for original project code
- `sp7/sources/tests/web/html5.html` — MIT for original project code
- `sp7/sources/tests/web/js_test.c` — MIT for original project code
- `sp7/sources/tools/build-phxweb.sh` — MIT for original project code
- `sp7/sources/tools/configure-phxjs.py` — MIT for original project code


## External dependencies

The user obtains these separately; they are not bundled in the source archive. Their hashes pin the laboratory inputs, not a redistribution grant. This inventory describes known upstream terms, not exhaustive clearance of any installer or historical bundle.

| Component | Upstream licensing and handling |
| --- | --- |
| Windows 2000, Microsoft updates, IE6 and VC++ runtime | Proprietary; obtain licensed media and authorized inputs; no redistribution rights claimed. Follow the version-specific terms. |
| BlackWingCat extended kernel / community patches | Separate author and underlying Microsoft rights; binary redistribution permission not verified. No payload shipped. |
| [Duktape 2.7.0](https://duktape.org/) | MIT; retain upstream copyright and full permission notice for substantial copies, including local builds. Build recipe copies upstream LICENSE.txt. |
| [Lua 5.5.1](https://www.lua.org/license.html) | MIT; retain upstream copyright and permission notice. Local recipe copies upstream license documentation. |
| Python 2.7.3 and historical SP5 Python 3.7.9 | PSF and bundled component licenses; preserve the applicable version's notices and terms, including any derivative-work requirements. Obtain from Python.org. |
| [Strawberry Perl 5.12.3.0](https://dev.perl.org/licenses/) | Perl core Artistic License or GPL; the installer contains separately licensed components. Preserve installer-specific notices and verify bundled terms before any redistribution. |
| UnxUtils | Historical mixed utility distribution; verify each tool's actual version, license, copyright notice and corresponding-source obligations before redistributing binaries. The local recipe copies archive HTML notices; that alone is not clearance. |
| MinGW-w64 / GCC | Toolchain, headers and runtime have component-specific grants and exceptions. Verify actual version, linked libraries and applicable runtime exceptions before binary redistribution. |
| Python 3, xorriso, 7-Zip | External host build tools. Their own license terms apply; no copies included. |
| SP6 PHXKRNL.SYS / KRNLTEST.EXE | Built locally from the separately published GPL-3.0-only SP6 source; not shipped in SP7. Preserve GPL terms if conveying covered binaries. |

No generated SP7 ISO or guest image is approved for redistribution. A standalone user-built local research environment is distinct from a public binary distribution. Never treat the age of Windows or the hobby nature of the project as permission to copy protected third-party material.

## Screenshots and artwork

The five retained SP7 screenshots are full 640x480 laboratory captures of Microsoft Windows 2000 Professional showing project tests and status; their released bytes are unchanged. They are documentation evidence only, not product UI, and are excluded from the MIT and CC BY grants. Microsoft's [copyrighted content guidance](https://www.microsoft.com/en-us/legal/intellectualproperty/copyright/permissions) permits certain documentation screenshots subject to conditions, including no modification or partial images, no third-party content, no identifiable persons and no boot, opening or splash screens. Windows and Microsoft marks remain Microsoft property; no affiliation or endorsement is implied. The maintainer confirmed on December 24, 2026 that the five retained captures are unaltered and from his legitimately licensed installation. They are presented as historical laboratory documentation; no individual Microsoft permission is claimed. See [image disposition inventory](MEDIA-PROVENANCE.md).

The two artwork images are omitted, including the Reddit exchange with third-party comments and avatars; the plain-text complaint slogan remains. All 41 historical screenshots and the SP7 hardware-wizard opening screen are omitted from the proposed current tree and new curated distribution. The original files are preserved locally with SHA-256 hashes. Screenshots already contained in earlier tags or releases are historical facts, not newly licensed or cleared by this revision; no history rewriting is proposed.

## Future dedicated archives

Keep the existing releases and tags intact. A subsequent source-only SP7 archive should contain the reviewed SP7 code, applicable license texts, installation/qualification documentation and only screenshots cleared for inclusion. Provide links to the separate SP5 and SP6 releases and prerequisites rather than bundling their historical trees. Validate archive contents, internal documentation links and checksums before publication; GitHub-generated repository snapshots remain distinct from curated assets.
