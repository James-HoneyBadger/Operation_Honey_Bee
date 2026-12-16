"""Build an HBPkg 0.1 archive from a small set of trusted local files."""
import argparse
import json
from pathlib import Path
import sys
import zipfile
sys.path.insert(0, str(Path(__file__).resolve().parent))
import hbpkg


def build(output, name, version, paths):
    hbpkg.safe_name(name)
    hbpkg.safe_name(version)
    hbpkg.require(0 < len(paths) <= hbpkg.MAX_FILES, 'invalid file count')
    content = {}
    seen = {hbpkg.MANIFEST.lower()}
    total = 0
    for path in map(Path, paths):
        key = hbpkg.safe_name(path.name)
        hbpkg.require(key.lower() not in seen, 'duplicate or reserved file')
        hbpkg.plain(path)
        seen.add(key.lower())
        total += path.stat().st_size
        hbpkg.require(total <= hbpkg.MAX_BYTES, 'payload too large')
        content[key] = path.read_bytes()
    m = dict(name=name, version=version,
             files={key: hbpkg.digest(data) for key, data in content.items()})
    manifest = json.dumps(m, sort_keys=True, indent=2).encode('utf-8')
    hbpkg.require(sum(map(len, content.values())) + len(manifest)
                  <= hbpkg.MAX_BYTES, 'archive payload too large')
    # Exclusive create ensures a previous archive cannot be overwritten.
    with open(str(output), 'xb') as f:
        with zipfile.ZipFile(f, 'w', compression=zipfile.ZIP_DEFLATED) as z:
            z.writestr(hbpkg.MANIFEST, manifest)
            for key, data in content.items():
                z.writestr(key, data)
    return m


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('output')
    cli.add_argument('name')
    cli.add_argument('version')
    cli.add_argument('files', nargs='+')
    args = cli.parse_args()
    try:
        m = build(args.output, args.name, args.version, args.files)
        print('Packed {name} {version}'.format(**m))
    except (hbpkg.PackageError, OSError, ValueError, RuntimeError) as e:
        print('mkpkg: ' + str(e), file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
