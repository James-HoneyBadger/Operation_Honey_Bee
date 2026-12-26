import ssl, threading
from http.server import HTTPServer, BaseHTTPRequestHandler
class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        body=("<!doctype html><title>Brassyn TLS fixture</title><h1>SP8_TLS_ENDPOINT_PASS</h1><p>"+self.connection.version()+" "+str(self.connection.cipher()[0])+"</p>").encode()
        self.send_response(200); self.send_header("Content-Type","text/html");self.send_header("Content-Length",str(len(body)));self.end_headers();self.wfile.write(body)
    def log_message(self, fmt, *args):
        print(self.server.server_address[1], self.connection.version(), fmt % args, flush=True)
def server(port,cert,key,minversion,maxversion):
    s=HTTPServer(("127.0.0.1",port),Handler)
    c=ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER);c.minimum_version=minversion;c.maximum_version=maxversion;c.load_cert_chain(cert,key)
    s.socket=c.wrap_socket(s.socket,server_side=True);print("LISTEN",port,flush=True);s.serve_forever()
for args in [(28443,"leaf.pem","leaf.key",ssl.TLSVersion.TLSv1_2,ssl.TLSVersion.TLSv1_2),(28444,"leaf.pem","leaf.key",ssl.TLSVersion.TLSv1_3,ssl.TLSVersion.TLSv1_3),(28445,"bad.pem","bad.key",ssl.TLSVersion.TLSv1_2,ssl.TLSVersion.TLSv1_3)]:
    threading.Thread(target=server,args=args,daemon=True).start()
threading.Event().wait()
