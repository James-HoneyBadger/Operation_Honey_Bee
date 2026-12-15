import os, subprocess, tty, struct, signal, time
signal.alarm(90)
path = subprocess.check_output(['virsh', 'ttyconsole', 'Phoenix-SP5-CleanQA-A'], text=True).strip()
fd = os.open(path, os.O_RDWR | os.O_NOCTTY)
tty.setraw(fd)

def read(n):
    b = b''
    while len(b) < n:
        chunk = os.read(fd, n - len(b))
        if not chunk:
            raise EOFError
        b += chunk
    return b

def send(b):
    print('reply', len(b), flush=True)
    b = struct.pack('<I', len(b)) + b
    while b:
        b = b[os.write(fd, b[:64]):]
        time.sleep(0.018)
url = 'https://github.com/HoneyBadgerUniverseLLC/Time_Warp_2000.git'

def curl(path, *opts, data=None):
    return subprocess.run(['curl', '-fsS', '--max-time', '15', *opts, url + path], input=data, stdout=subprocess.PIPE, check=True).stdout
print('ready', flush=True)
assert read(4) == b'TWG1'
adv = curl('/info/refs?service=git-upload-pack')
assert adv.startswith(b'001e# service=git-upload-pack\n0000')
send(adv[34:])
n = struct.unpack('<I', read(4))[0]
assert 0 < n <= 8192
req = read(n)
print(req, flush=True)
assert req[4:9] == b'want ' and req[9:49] in adv
send(curl('/git-upload-pack', '-H', 'Content-Type: application/x-git-upload-pack-request', '--data-binary', '@-', data=req))
print('done', flush=True)
