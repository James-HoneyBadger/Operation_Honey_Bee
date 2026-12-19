#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Read-only inventory of separately obtained SP5 input media."""
import argparse
import hashlib
from pathlib import Path
import re
import shutil
import stat

ROOT = Path(__file__).resolve().parents[1]


def manifest(path):
    entries = {}
    for line_no, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        row = line.split(None, 1)
        if (len(row) != 2 or not re.fullmatch(r"[0-9a-fA-F]{64}", row[0])
                or not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._-]*", row[1])):
            raise ValueError(f"Invalid manifest line {line_no}")
        digest, name = row
        if name.casefold() in {key.casefold() for key in entries}:
            raise ValueError(f"Duplicate manifest line {line_no}: {name}")
        entries[name] = digest.lower()
    if not entries:
        raise ValueError("Empty input manifest")
    return entries


def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def inspect(directory, entries):
    """Inspect fixed basename files only; reject symlinks and nonregular files."""
    for name, expected in sorted(entries.items()):
        path = directory / name
        try:
            mode = path.lstat().st_mode
            if not stat.S_ISREG(mode):
                yield name, "UNSAFE", "not a regular non-symlink file"
                continue
            actual = sha256(path)
        except FileNotFoundError:
            yield name, "MISSING", ""
            continue
        except OSError:
            yield name, "ERROR", "could not read file"
            continue
        if actual == expected:
            yield name, "MATCH", actual
        else:
            yield name, "MISMATCH", f"expected {expected}, actual {actual}"


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--inputs", required=True, type=Path,
                        help="Directory of independently obtained, offline inputs")
    args = parser.parse_args(argv)
    try:
        entries = manifest(ROOT / "inputs" / "SHA256SUMS")
        directory = args.inputs.resolve(strict=True)
        if not directory.is_dir():
            raise ValueError("Input path is not a directory")
    except (OSError, ValueError) as error:
        print(f"ERROR: {error}")
        return 2
    incomplete = False
    for name, status, detail in inspect(directory, entries):
        print(f"{status}: {name}" + (f" ({detail})" if detail else ""))
        incomplete |= status != "MATCH"
    for tool in ("7z", "xorriso"):
        available = shutil.which(tool) is not None
        print(f"{'AVAILABLE' if available else 'MISSING TOOL'}: {tool}")
        incomplete |= not available
    print("Byte-level check only; independent authenticity review still required.")
    return 1 if incomplete else 0


if __name__ == "__main__":
    raise SystemExit(main())
