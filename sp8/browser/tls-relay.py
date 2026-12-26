# SPDX-License-Identifier: MIT
# Isolated QA only: QEMU guestfwd cmd relay, limited to the three loopback fixture ports.
import os, socket, sys, selectors
port=int(sys.argv[1])
if port not in (28443,28444,28445): sys.exit(2)
with socket.create_connection(("127.0.0.1",port),timeout=10) as s:
    s.settimeout(None)
    sel=selectors.DefaultSelector()
    sel.register(0,selectors.EVENT_READ)
    sel.register(s,selectors.EVENT_READ)
    while True:
        for k,_ in sel.select(30):
            if k.fileobj==0:
                data=os.read(0,65536)
                if not data:
                    sel.unregister(0);s.shutdown(socket.SHUT_WR)
                else: s.sendall(data)
            else:
                data=s.recv(65536)
                if not data: sys.exit(0)
                while data: data=data[os.write(1,data):]
