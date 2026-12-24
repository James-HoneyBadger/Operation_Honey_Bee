# Third-party materials

Operation Honey Bee contains original lab scripts, test source, documentation and selected screenshots. All third-party installation files are obtained independently by the user. This project grants no rights to Microsoft Windows, IE, Microsoft updates, VC++ runtime files or BlackWingCat's extended kernel. Refer to their respective license terms. The exact CPython archive includes its own PSF license and notices; retain them in your local copy. No third-party binaries are hosted here. A Windows license is required. Do not publish the generated ISO or VM image.

The builder extracts the exact VC++ 2015 package and supplies the matched UCRT/API-set files app-locally; no runtime installer execution on NT 5.0 and no system DLL replacement by the Python stage. The kernel stage is a separate third-party system modification.

Original public lab scripts, tests, and documentation use a scoped MIT / CC BY 4.0 grant; see [NOTICE.md](../NOTICE.md). Inherited extensions, copied prototypes and any third-party material remain excluded pending provenance review.

SP7 uses separately obtained Duktape 2.7.0, Lua 5.5.1, CPython 2.7.3, Strawberry Perl 5.12.3.0 and historical UnxUtils. Preserve each archive's license and notices in a local build. See [the SP7 installation guide](sp7/INSTALL.md) and the exact archived lab media checksums in `sp7/INPUTS.sha256`. No third-party payloads are distributed in the SP7 source release.
