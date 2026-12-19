#!/usr/bin/env python3
"""Build local offline media from exact independently obtained input files."""
import argparse
import hashlib
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
import zipfile

ROOT = Path(__file__).resolve().parents[1]
PAYLOAD_HASH = "e3dee3bd300d30b6f9be7464f2d7bc817c4482f0926e87c433fdabbfcef7cece"

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

def manifest(p):
    return [(h, n) for h,n in (line.split(None,1) for line in p.read_text().splitlines() if line.strip())]

def verify(base, entries):
    for digest, name in entries:
        p = base / name
        if not p.is_file() or sha(p) != digest:
            raise SystemExit("Missing or wrong SHA-256: " + str(p))
        print("Verified", name, flush=True)

def unpack_zip(src, dest):
    with zipfile.ZipFile(src) as z:
        for item in z.infolist():
            if not (dest / item.filename).resolve().is_relative_to(dest.resolve()):
                raise SystemExit("Unsafe ZIP member")
        z.extractall(dest)

def run(*args):
    subprocess.run([str(a) for a in args], check=True)

def extract_7z(src,dest):
    dest.mkdir(parents=True,exist_ok=True)
    run("7z","x","-y", "-o"+str(dest),src)

def get_payload(redist, target):
    data = redist.read_bytes()
    start = 0
    while True:
        start = data.find(b"MSCF", start)
        if start < 0:
            raise SystemExit("Exact VC2015 payload cabinet not found")
        if start+12 <= len(data):
            size = struct.unpack_from("<I", data, start+8)[0]
            if 36 <= size <= len(data)-start:
                candidate = data[start:start+size]
                if hashlib.sha256(candidate).hexdigest() == PAYLOAD_HASH:
                    target.write_bytes(candidate)
                    return
        start += 4

def main(argv=None):
    p = argparse.ArgumentParser()
    p.add_argument("--inputs",type=Path,default=ROOT/"inputs")
    p.add_argument("--output",type=Path,default=ROOT/"build"/"phoenix.iso")
    p.add_argument("--check-only", action="store_true", help="Inspect offline inputs without building media")
    a = p.parse_args(argv)
    if a.check_only:
        from sp5_preflight import main as preflight_main
        return preflight_main(["--inputs", str(a.inputs)])
    src = a.inputs.resolve()
    out = a.output.resolve()
    if out.exists():
        raise SystemExit("Output exists; choose a new path")
    for cmd in ("7z","xorriso"):
        if not shutil.which(cmd):
            raise SystemExit("Install host utility: "+cmd)
    verify(src,manifest(ROOT/"inputs"/"SHA256SUMS"))
    out.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="phoenix-") as tmp:
        w=Path(tmp)
        disc=w/"disc"
        disc.mkdir()
        for n in ("ROLLUP1.EXE","MSI31.EXE","BITS20.EXE","DNSFIX.EXE"):
            shutil.copy2(src/n,disc/n)
        unpack_zip(src/"IE6SP12K.ZIP",disc/"IE6")
        extract_7z(src/"BWC.WLU",disc/"KERNEL")
        unpack_zip(src/"python-3.7.9-embed-win32.zip",disc/"PY379")
        shutil.copy2(ROOT/"guest"/"QUALIFY.PY",disc/"PY379"/"QUALIFY.PY")
        get_payload(src/"vc_redist.x86.exe",w/"payload.cab")
        extract_7z(w/"payload.cab",w/"payload")
        extract_7z(w/"payload"/"a10",w/"runtime")
        runtime=disc/"UCRT"
        runtime.mkdir()
        for digest,name in manifest(ROOT/"docs"/"ucrt.sha256"):
            original=w/"runtime"/name.replace("-","_")
            shutil.copy2(original,runtime/name)
        verify(runtime,manifest(ROOT/"docs"/"ucrt.sha256"))
        shutil.copy2(ROOT/"guest"/"INSTALL.BAT",disc/"INSTALL.BAT")
        run("xorriso","-as","mkisofs","-J","-R","-V","PHOENIX_010","-o",out,disc)
    print("Local media:",out,"SHA256:",sha(out))
if __name__=="__main__":
    raise SystemExit(main())
