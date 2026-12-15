#include <stdio.h>
#include <windows.h>
HANDLE port;
void check(int ok) {
    if (!ok) {
        fprintf(stderr, "COM1 failure %lu\n", GetLastError());
        ExitProcess(2);
    }
}
void sendbuf(HANDLE h, void *v, DWORD n) {
    DWORD k;
    char *b = v;
    while (n) {
        check(WriteFile(h, b, n, &k, NULL) && k);
        b += k;
        n -= k;
    }
}
void receive(void *v, DWORD n) {
    DWORD k;
    char *b = v;
    while (n) {
        check(ReadFile(port, b, n, &k, NULL) && k);
        b += k;
        n -= k;
    }
}
void response() {
    DWORD len;
    char b[256];
    receive(&len, 4);
    check(len && len < 500000);
    while (len) {
        DWORD n = len > sizeof b ? sizeof b : len;
        receive(b, n);
        sendbuf(GetStdHandle(STD_OUTPUT_HANDLE), b, n);
        len -= n;
    }
}
int main() {
    DCB d = {0};
    COMMTIMEOUTS t = {0, 0, 20000, 0, 5000};
    port = CreateFileA("COM1", GENERIC_READ | GENERIC_WRITE, 0, NULL,
                       OPEN_EXISTING, 0, NULL);
    check(port != INVALID_HANDLE_VALUE);
    d.DCBlength = sizeof d;
    d.fBinary = 1;
    d.BaudRate = 38400;
    d.ByteSize = 8;
    check(SetCommState(port, &d));
    check(SetCommTimeouts(port, &t));
    PurgeComm(port, PURGE_RXCLEAR);
    sendbuf(port, "TWG1", 4);
    response();
    char b[8192];
    DWORD n = 0, k;
    do {
        check(n < sizeof b &&
              ReadFile(GetStdHandle(STD_INPUT_HANDLE), b + n, 1, &k, NULL) &&
              k);
        n++;
    } while (n < 9 || memcmp(b + n - 9, "0009done\n", 9));
    sendbuf(port, &n, 4);
    sendbuf(port, b, n);
    response();
    CloseHandle(port);
    return 0;
}
