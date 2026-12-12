# Obtain these files separately
Rename the exact downloaded files to the names in SHA256SUMS. The hashes are from the lab, not vendor signatures. Verify authenticity independently; do not substitute other builds. No input binaries are included.
- ROLLUP1.EXE: Windows2000-KB891861-v2-x86-ENU.exe
- MSI31.EXE: WindowsInstaller-KB893803-v2-x86.exe
- BITS20.EXE: Windows 2000 BITS 2.0 (KB842773)
- DNSFIX.EXE: Windows2000-KB951748-v2-x86-ENU.exe
- Updates: https://twilczynski.com/windows/updates/ or Microsoft Update Catalog https://www.catalog.update.microsoft.com/
- IE6SP12K.ZIP: https://sdfox7.com/ie/win32/IE6SP12K.ZIP (third-party archive)
- BWC.WLU: BlackWingCat Windows2000-KB935839-v30eM-x86-ENU.wlu, author index https://win2k.org/blog/category/english-version/
- vc_redist.x86.exe: Microsoft VC++ 2015 Update 3 x86, version 14.0.24215.1; use official Microsoft archive or Visual Studio licensed distribution, not the latest redist. Exact hash required. https://www.microsoft.com/en-us/download/details.aspx?id=53840 ; historical x86 download: https://download.microsoft.com/download/6/A/A/6AA4EDFF-645B-48C5-81CC-ED5963AEAD48/vc_redist.x86.exe
- python-3.7.9-embed-win32.zip: https://www.python.org/ftp/python/3.7.9/python-3.7.9-embed-win32.zip

Download availability and independent signatures have not all been confirmed. The builder fails closed if any file differs. Do not distribute the locally generated disc.

Optional: run `python3 tools/fetch_inputs.py` on the modern host to try three known HTTPS downloads. It refuses mismatched files; remaining packages require manual acquisition. Download availability is not guaranteed.
