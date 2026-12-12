#!/usr/bin/env python3
"""Fetch known input URLs over HTTPS, accepting only the pinned SHA-256."""
import hashlib
from pathlib import Path
import urllib.request
ROOT = Path(__file__).resolve().parents[1]
DIR = ROOT / "inputs"
URLS = {
    "python-3.7.9-embed-win32.zip": "https://www.python.org/ftp/python/3.7.9/python-3.7.9-embed-win32.zip",
    "IE6SP12K.ZIP": "https://sdfox7.com/ie/win32/IE6SP12K.ZIP",
    "vc_redist.x86.exe": "https://download.microsoft.com/download/6/A/A/6AA4EDFF-645B-48C5-81CC-ED5963AEAD48/vc_redist.x86.exe",
}
def main():
    missing = []
    for line in (DIR/"SHA256SUMS").read_text().splitlines():
        digest, name = line.split(None,1)
        path = DIR/name
        if path.exists():
            if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
                print("HASH MISMATCH:", name)
                missing.append(name)
            continue
        if name not in URLS:
            missing.append(name)
            continue
        try:
            with urllib.request.urlopen(URLS[name],timeout=30) as response:
                if not response.geturl().startswith("https://"):
                    raise ValueError("Non-HTTPS redirect")
                data = response.read(100*1024*1024+1)
            if hashlib.sha256(data).hexdigest() != digest:
                raise ValueError("SHA-256 mismatch")
            with path.open("xb") as f:
                f.write(data)
            print("Verified:", name)
        except Exception as e:
            print(name, str(e))
            missing.append(name)
    if missing:
        print("Obtain manually (see inputs/README.md):", ", ".join(missing))
        return 1
    return 0
if __name__ == "__main__":
    raise SystemExit(main())
