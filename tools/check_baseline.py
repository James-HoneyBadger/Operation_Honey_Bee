#!/usr/bin/env python3
"""Check an offline reference image against a previously recorded SHA-256.

This does not establish the authenticity of the original image or check
guest files. Never hash a writable image while its VM is running.
"""
import argparse
import hashlib
import re
from pathlib import Path

def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path)
    parser.add_argument("expected", help="Previously recorded SHA-256")
    args = parser.parse_args()
    if not re.fullmatch(r"[0-9a-fA-F]{64}", args.expected):
        parser.error("expected a 64-digit SHA-256")
    try:
        actual = sha256(args.image)
    except OSError as error:
        print("ERROR:", error)
        return 2
    print("Expected:", args.expected.lower())
    print("Actual:  ", actual)
    if actual != args.expected.lower():
        print("MISMATCH: preserve the image and original manifest; do not rebaseline silently.")
        return 1
    print("MATCH: byte-for-byte hash check only.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
