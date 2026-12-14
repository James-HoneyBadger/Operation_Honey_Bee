r"""Honey Bee GNU pilot for offline Windows 2000 with Python 3.7.
Run as administrator: C:\py379\python.exe D:\hbgnu.py install
Use check or remove in place of install. Reboot after PATH changes.
Place this script beside GNU/ on trusted media. No downloads.
"""
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import winreg as reg

BIN = Path(r"C:\GNU\bin")
STATE = BIN / "hbgnu.json"
ENV = r"SYSTEM\CurrentControlSet\Control\Session Manager\Environment"
TOOLS = "cat cut diff find grep gzip head ls mkdir mv rm sed sort tail tar tee tr uniq wc xargs".split()
FILES = {name + ".exe": name + ".exe" for name in TOOLS}
FILES.update({"g" + name + ".exe": name + ".exe" for name in ("find", "sort", "mkdir")})
for doc in ("StdDisclaimer.html", "UnxUtilsDist.html"):
    FILES[doc] = doc


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def probe():
    for tool in TOOLS:
        subprocess.check_call([str(BIN / (tool + ".exe")), "--version"],
                              stdout=subprocess.DEVNULL, timeout=10)
    env = dict(os.environ, PATH=os.path.expandvars(reg.QueryValueEx(reg.OpenKey(reg.HKEY_LOCAL_MACHINE, ENV), "Path")[0]) + ";" + str(BIN))
    for cmd, expected in [('find "beta"', b"beta"), ("sort", b"alpha"),
                          ("gsort", b"alpha"), ("grep beta", b"beta"),
                          ("gfind C:/GNU/bin -name hbgnu.json", b"hbgnu.json")]:
        out = subprocess.check_output('"' + os.environ["COMSPEC"] + '" /d /c ' + cmd,
                                      cwd=os.environ["SystemRoot"], env=env,
                                      input=b"beta\r\nalpha\r\n", timeout=10)
        require(expected in out, cmd)
        if cmd in ("sort", "gsort"):
            require(out.splitlines() == [b"alpha", b"beta"], cmd)
    print("20 version checks and CMD probes passed")


def main(action):
    with reg.OpenKey(reg.HKEY_LOCAL_MACHINE, ENV, 0,
                     reg.KEY_READ | reg.KEY_SET_VALUE) as key:
        old, kind = reg.QueryValueEx(key, "Path")
        require(kind in (reg.REG_SZ, reg.REG_EXPAND_SZ), "Unexpected PATH type")
        if action == "install" and not STATE.exists():
            source = Path(__file__).resolve().parent / "GNU"
            hashes = {name: digest(source / src) for name, src in FILES.items()}
            require(not BIN.exists(), "Existing bin directory left untouched")
            require(str(BIN).lower() not in old.lower(), "Review existing PATH")
            new = old.rstrip(";") + ";" + str(BIN)
            require(len(os.path.expandvars(new)) < 1024, "PATH too long")
            BIN.mkdir(parents=True)
            try:
                for name, src in FILES.items():
                    shutil.copyfile(str(source / src), str(BIN / name))
                STATE.write_text(json.dumps(dict(files=hashes, before=old, after=new, kind=kind)))
                probe()
                require(reg.QueryValueEx(key, "Path") == (old, kind), "PATH changed")
                reg.SetValueEx(key, "Path", 0, kind, new)
            except Exception:
                for name in list(FILES) + [STATE.name]:
                    if (BIN / name).is_file():
                        (BIN / name).unlink()
                BIN.rmdir()
                raise
            print("Installed. Reboot to refresh PATH.")
            return
        state = json.loads(STATE.read_text())
        require((old, kind) == (state["after"], state["kind"]), "PATH changed, review manually")
        for name in FILES:
            require(digest(BIN / name) == state["files"][name], "Changed file: " + name)
        if action == "remove":
            require(set(BIN.iterdir()) == {BIN / n for n in FILES} | {STATE}, "Extra files present")
            reg.SetValueEx(key, "Path", 0, kind, state["before"])
            for name in FILES:
                (BIN / name).unlink()
            STATE.unlink()
            BIN.rmdir()
            print("Removed. Reboot to refresh PATH.")
        else:
            probe()


if __name__ == "__main__":
    if len(sys.argv) != 2 or sys.argv[1] not in ("install", "check", "remove"):
        sys.exit("Usage: hbgnu.py install|check|remove")
    main(sys.argv[1])

