"""HBPkg 0.1: deliberately small, offline, per-package directory installer."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import stat
import sys
import tempfile
import zipfile

MANIFEST = 'manifest.json'
MAX_BYTES = 16 * 1024 * 1024
MAX_FILES = 64
MAX_MANIFEST = 65536
RESERVED = {'CON', 'PRN', 'AUX', 'NUL'} | {
    prefix + str(i) for prefix in ('COM', 'LPT') for i in range(10)
}


class PackageError(Exception):
    pass


def require(condition, message):
    if not condition:
        raise PackageError(message)


def safe_name(name):
    require(isinstance(name, str) and
            re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9._-]{0,63}', name)
            and not name.endswith('.') and
            name.split('.')[0].upper() not in RESERVED, 'unsafe name')
    return name


def plain(path, directory=False):
    info = path.lstat()
    # Windows reparse points, including directory junctions.
    require(not getattr(info, 'st_file_attributes', 0) & 0x400
            and (stat.S_ISDIR(info.st_mode) if directory else
                 stat.S_ISREG(info.st_mode)), 'not a plain path: ' + str(path))


def root_dir(root):
    root = Path(root).absolute()
    root.mkdir(exist_ok=True)
    plain(root, True)
    return root


def digest(data):
    return hashlib.sha256(data).hexdigest()


def read_manifest(data):
    require(len(data) <= MAX_MANIFEST, 'manifest too large')
    m = json.loads(data.decode('utf-8'))
    require(isinstance(m, dict) and set(m) == {'name', 'version', 'files'},
            'invalid manifest fields')
    safe_name(m['name'])
    safe_name(m['version'])
    files = m['files']
    require(isinstance(files, dict) and 0 < len(files) <= MAX_FILES,
            'invalid file count')
    seen = {MANIFEST.lower()}
    for name, sha in files.items():
        safe_name(name)
        require(name.lower() not in seen, 'duplicate or reserved filename')
        seen.add(name.lower())
        require(isinstance(sha, str) and re.fullmatch('[0-9a-f]{64}', sha),
                'invalid SHA-256')
    return m


def target(root, name):
    safe_name(name)
    # Refuse case aliases even on case-sensitive hosts.
    matches = [p for p in root.iterdir() if p.name.lower() == name.lower()]
    require(len(matches) <= 1, 'ambiguous package directory')
    return matches[0] if matches else root / name


def verify_at(directory):
    plain(directory, True)
    manifest = directory / MANIFEST
    plain(manifest)
    require(manifest.stat().st_size <= MAX_MANIFEST, 'manifest too large')
    m = read_manifest(manifest.read_bytes())
    require(directory.name.lower() == m['name'].lower(), 'package name mismatch')
    wanted = set(m['files']) | {MANIFEST}
    require({p.name for p in directory.iterdir()} == wanted,
            'missing or unexpected files')
    for name, sha in m['files'].items():
        f = directory / name
        plain(f)
        require(f.stat().st_size <= MAX_BYTES and digest(f.read_bytes()) == sha,
                'checksum mismatch: ' + name)
    return m


def install(root, archive):
    root = root_dir(root)
    with zipfile.ZipFile(str(archive)) as z:
        infos = z.infolist()
        require(1 < len(infos) <= MAX_FILES + 1, 'invalid archive file count')
        names = [i.filename for i in infos]
        require(len({s.lower() for s in names}) == len(names), 'duplicate archive names')
        for i in infos:
            safe_name(i.filename)
            mode = (i.external_attr >> 16) & 0xF000
            require(mode in (0, stat.S_IFREG) and not i.is_dir(), 'non-file archive member')
        require(MANIFEST in names and z.getinfo(MANIFEST).file_size <= MAX_MANIFEST,
                'missing or oversized manifest')
        raw = z.read(MANIFEST)
        m = read_manifest(raw)
        require(set(names) == set(m['files']) | {MANIFEST}, 'archive does not match manifest')
        require(sum(i.file_size for i in infos) <= MAX_BYTES, 'archive too large')
        dest = target(root, m['name'])
        require(not os.path.lexists(str(dest)), 'package already installed')
        stage = Path(tempfile.mkdtemp(prefix='.install-', dir=str(root)))
        try:
            for name, sha in m['files'].items():
                data = z.read(name)
                require(digest(data) == sha, 'checksum mismatch: ' + name)
                (stage / name).write_bytes(data)
            (stage / MANIFEST).write_bytes(raw)
            require(not os.path.lexists(str(dest)), 'package already installed')
            stage.rename(dest)
        except BaseException:
            if stage.exists():
                shutil.rmtree(str(stage))
            raise
    return m


def verify(root, name):
    return verify_at(target(root_dir(root), name))


def installed(root):
    root = root_dir(root)
    result = []
    for p in sorted(root.iterdir()):
        if p.name.startswith('.'):
            continue
        result.append(verify_at(p))
    return result


def remove(root, name):
    root = root_dir(root)
    directory = target(root, name)
    m = verify_at(directory)
    # Rename a verified directory out of the visible package inventory.
    # A deletion failure leaves a .remove-* directory for manual recovery.
    trash = Path(tempfile.mkdtemp(prefix='.remove-', dir=str(root)))
    hidden = trash / directory.name
    try:
        directory.rename(hidden)
    except BaseException:
        trash.rmdir()
        raise
    shutil.rmtree(str(trash))
    return m


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', required=True, help='dedicated package directory')
    sub = p.add_subparsers(dest='command')
    for cmd, arg in [('install', 'archive'), ('verify', 'name'), ('remove', 'name')]:
        sub.add_parser(cmd).add_argument(arg)
    sub.add_parser('list')
    a = p.parse_args()
    try:
        if a.command == 'install':
            print('Installed {name} {version}'.format(**install(a.root, a.archive)))
        elif a.command == 'verify':
            print('Verified {name} {version}'.format(**verify(a.root, a.name)))
        elif a.command == 'remove':
            print('Removed {name} {version}'.format(**remove(a.root, a.name)))
        elif a.command == 'list':
            for m in installed(a.root):
                print('{name} {version}'.format(**m))
        else:
            p.error('command required')
    except (PackageError, OSError, ValueError, zipfile.BadZipFile, RuntimeError) as e:
        print('HBPkg: ' + str(e), file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
