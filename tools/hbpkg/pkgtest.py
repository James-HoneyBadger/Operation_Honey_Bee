"""Exercise HBPkg with exclusively synthetic files; --serial for the KVM lab."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import traceback
import zipfile
sys.path.insert(0, str(Path(__file__).resolve().parent))
import hbpkg

serial = None
if '--serial' in sys.argv:
    import ctypes as c
    from ctypes import wintypes as w
    kernel = c.windll.kernel32
    serial = kernel.CreateFileW('COM1', 0x40000000, 0, None, 3, 0, None)
    if serial == -1:
        raise RuntimeError('COM1 unavailable')


def report(line):
    print(line, flush=True)
    if serial is not None:
        b = (line + '\n').encode('ascii', 'replace')
        n = w.DWORD()
        if not kernel.WriteFile(serial, b, len(b), c.byref(n), None) or n.value != len(b):
            raise RuntimeError('serial write failed')


def must(check):
    if not check:
        raise AssertionError('check failed')


def rejects(fn):
    try:
        fn()
    except (hbpkg.PackageError, OSError, ValueError, zipfile.BadZipFile):
        return
    raise AssertionError('unexpected success')


def run():
    root = Path(tempfile.mkdtemp(prefix='HBPKG-QA-'))
    archive, dest = root / 'demo.zip', root / 'packages'
    data = b'print("Hello from Windows 2000 HBPkg!")\n'
    name = 'hello.py'
    manifest = {'name': 'hello', 'version': '0.1',
                'files': {name: hashlib.sha256(data).hexdigest()}}

    def make(payload=data, extra=None, meta=manifest):
        with zipfile.ZipFile(str(archive), 'w') as z:
            z.writestr('manifest.json', json.dumps(meta))
            z.writestr(name, payload)
            if extra:
                z.writestr(extra, 'unwanted')

    def install():
        return hbpkg.install(dest, archive)

    def empty():
        must(not list(dest.iterdir()))

    try:
        make()
        must(install() == manifest)
        must(hbpkg.installed(dest) == [manifest])
        must(hbpkg.verify(dest, 'hello') == manifest)
        report('PASS 1 install, list, verify')
        out = subprocess.check_output([sys.executable, str(dest / 'hello' / name)])
        must(b'Hello from Windows 2000 HBPkg!' in out)
        report('PASS 2 installed program runs: ' + out.decode('ascii').strip())
        rejects(install)
        rejects(lambda: hbpkg.install(dest, archive))
        must(hbpkg.verify(dest, 'HELLO') == manifest)
        report('PASS 3 duplicate install refused')
        (dest / 'hello' / name).write_bytes(b'local modification')
        rejects(lambda: hbpkg.verify(dest, 'hello'))
        rejects(lambda: hbpkg.remove(dest, 'hello'))
        must((dest / 'hello' / name).read_bytes() == b'local modification')
        (dest / 'hello' / name).write_bytes(data)
        report('PASS 4 modified file preserved')
        extra = dest / 'hello' / 'extra.txt'
        extra.write_bytes(b'keep')
        rejects(lambda: hbpkg.remove(dest, 'hello'))
        must(extra.read_bytes() == b'keep')
        extra.unlink()
        report('PASS 5 unexpected file preserved')
        must(hbpkg.remove(dest, 'hello') == manifest)
        empty()
        report('PASS 6 clean removal')
        make(payload=b'not the expected hash')
        rejects(install)
        empty()
        report('PASS 7 bad checksum, no staged debris')
        make(extra='../escape.txt')
        rejects(install)
        empty()
        must(not (root / 'escape.txt').exists())
        report('PASS 8 traversal rejected')
        make(extra='HELLO.PY')
        rejects(install)
        empty()
        report('PASS 9 case-insensitive collision rejected')
        m = dict(manifest, name='NUL')
        make(meta=m)
        rejects(install)
        empty()
        report('PASS 10 DOS device name rejected')
        make(extra='surprise.txt')
        rejects(install)
        empty()
        report('PASS 11 unlisted archive file rejected')
        make()
        install()
        must(hbpkg.verify(dest, 'hello') == manifest)
        hbpkg.remove(dest, 'hello')
        empty()
        report('PASS 12 clean reinstall')
        demo = root / 'demo.txt'
        demo.write_bytes(b'Honey Bee offline package')
        packed = root / 'packed.zip'
        tools = Path(__file__).resolve().parent
        base = [sys.executable, str(tools / 'hbpkg.py'), '--root', str(dest)]
        def cli(args, expected):
            out = subprocess.check_output(args, stderr=subprocess.STDOUT)
            must(expected in out)
        cli([sys.executable, str(tools / 'mkpkg.py'), str(packed),
             'demo', '1.0', str(demo)], b'Packed demo 1.0')
        cli(base + ['install', str(packed)], b'Installed demo 1.0')
        cli(base + ['list'], b'demo 1.0')
        cli(base + ['verify', 'demo'], b'Verified demo 1.0')
        cli(base + ['remove', 'demo'], b'Removed demo 1.0')
        empty()
        report('PASS 13 command-line pack/install/list/verify/remove')
    finally:
        shutil.rmtree(str(root))


if __name__ == '__main__':
    try:
        report('HBPkg 0.1 offline package test')
        report('Python ' + sys.version.split()[0] + ' ' + sys.platform)
        run()
        report('RESULT 13/13 PASS')
    except BaseException:
        report('FAILED: ' + traceback.format_exc())
        raise
    finally:
        if serial is not None:
            kernel.CloseHandle(serial)
