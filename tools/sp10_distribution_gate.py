#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Read-only staging gate. Does not authenticate licenses or inspect archives."""
import argparse
import json
import re
import stat
from pathlib import Path
from sp5_preflight import manifest, sha256

ROOT = Path(__file__).resolve().parents[1]
FIELDS = {"name", "sha256", "license", "provenance", "review", "source_and_notices"}

def verify(stage, records, forbidden):
    if not isinstance(records, list) or not records:
        raise ValueError("No reviewed distributable files")
    if not stat.S_ISDIR(stage.lstat().st_mode):
        raise ValueError("Staging must be a real directory")
    blocked_names = {name.casefold() for name in forbidden}
    blocked_hashes = set(forbidden.values())
    allowed = {}
    for row in records:
        if not isinstance(row, dict) or set(row) != FIELDS:
            raise ValueError("Incomplete review record")
        if any(not isinstance(v, str) or not v.strip() for v in row.values()):
            raise ValueError("Empty or invalid review field")
        name = row["name"]
        if not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._-]*", name) or name.endswith("."):
            raise ValueError("Unsafe filename")
        if name.casefold() in allowed or name.casefold() in blocked_names:
            raise ValueError("Duplicate or restricted input name")
        digest = row["sha256"]
        if not re.fullmatch(r"[0-9a-f]{64}", digest) or digest in blocked_hashes:
            raise ValueError("Invalid or restricted input digest")
        allowed[name.casefold()] = row
    seen = set()
    for path in stage.iterdir():
        key = path.name.casefold()
        if key not in allowed or key in seen or path.name != allowed[key]["name"]:
            raise ValueError("Unexpected or duplicate file: " + path.name)
        if not stat.S_ISREG(path.lstat().st_mode):
            raise ValueError("Not a regular file: " + path.name)
        if sha256(path) != allowed[key]["sha256"]:
            raise ValueError("Digest mismatch: " + path.name)
        seen.add(key)
    if seen != set(allowed):
        raise ValueError("Missing approved files")
    return len(seen)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("stage", type=Path)
    args = parser.parse_args()
    try:
        allowed = json.loads((ROOT / "inputs/SP10-RELEASE-ALLOWLIST.json").read_text())
        count = verify(args.stage, allowed, manifest(ROOT / "inputs/SHA256SUMS"))
    except (ValueError, OSError) as exc:
        print("BLOCKED:", exc)
        return 1
    print("STAGING_MATCH:", count, "files; separate rights and archive review required")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
