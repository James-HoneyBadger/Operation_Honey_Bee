#ifndef PHXJS_H
#define PHXJS_H
#include <windows.h>
#ifdef PHXJS_BUILD
#define PHXJS_API __declspec(dllexport)
#else
#define PHXJS_API __declspec(dllimport)
#endif
/* Research API: trusted, terminating UTF-8 scripts only; no host bindings.
 * Fresh interpreter per call. Output is JSON, including null for undefined.
 * FALSE: invalid argument, script exception, or insufficient output buffer.
 * Heap quota and interpreter interrupt budget are research limits, not a
 * hard real-time deadline or a security sandbox; never run untrusted scripts. */
PHXJS_API BOOL WINAPI PhoenixJsEval(const char *source,DWORD length,char *out,DWORD capacity);
#endif
