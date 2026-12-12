import sys
print(sys.version, flush=True)
def test(name, fn):
    try:
        fn()
        print("PASS " + name, flush=True)
        return True
    except Exception as e:
        print("FAIL " + name + ": " + repr(e), flush=True)
        return False
def sql():
    import sqlite3
    with sqlite3.connect("qualify.db") as db:
        db.execute("create table if not exists t (v integer)")
        db.execute("delete from t")
        db.execute("insert into t values (42)")
        assert db.execute("select v from t").fetchone() == (42,)
def hashes():
    import hashlib
    assert hashlib.sha256(b"abc").hexdigest() == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
def compress():
    import zlib
    assert zlib.decompress(zlib.compress(b"phoenix")) == b"phoenix"
def threads():
    import threading
    result = []
    t = threading.Thread(target=lambda: result.append(42))
    t.start()
    t.join(10)
    assert result == [42] and not t.is_alive()
def files():
    import os
    p = "test-\u00e9.txt"
    with open(p, "w", encoding="utf-8") as f: f.write("hello")
    with open(p, encoding="utf-8") as f: assert f.read() == "hello"
    os.remove(p)
def child():
    import subprocess
    assert subprocess.check_output([sys.executable, "-c", "print(42)"]).strip() == b"42"
results = [test(n, f) for n, f in [("sqlite",sql),("hashlib",hashes),("zlib",compress),("threading",threads),("unicode files",files),("subprocess",child)]]
print("RESULT %d/%d" % (sum(results),len(results)), flush=True)
sys.exit(0 if all(results) else 1)
