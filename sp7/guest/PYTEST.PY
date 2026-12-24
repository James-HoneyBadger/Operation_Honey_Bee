import sys, re, json, hashlib
assert sum([10,12,20]) == 42
assert re.search(r'\d+', 'Phoenix42').group() == '42'
assert json.loads('{"n":42}')['n'] == 42
assert hashlib.sha256(b'abc').hexdigest() == 'ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad'
print(sys.version)
print("PYTHON PASS")
