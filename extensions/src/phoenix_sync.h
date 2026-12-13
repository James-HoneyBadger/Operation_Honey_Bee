#ifndef PHOENIX_SYNC_H
#define PHOENIX_SYNC_H
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
/* Custom API, not a drop-in implementation of Windows WaitOnAddress.
 * Address: naturally aligned, writable LONG, valid until all waiters return.
 * Writers use InterlockedExchange then PhoenixWakeAddress*.
 * TRUE may be spurious; callers must recheck the predicate.
 * FALSE sets ERROR_TIMEOUT or a Win32 error. No cross-process support.
 */
#ifdef PHOENIX_BUILD
#define PHX __declspec(dllexport)
#else
#define PHX __declspec(dllimport)
#endif
PHX BOOL WINAPI PhoenixWaitAddress32(volatile LONG *, LONG, DWORD);
PHX void WINAPI PhoenixWakeAddressOne(volatile LONG *);
PHX void WINAPI PhoenixWakeAddressAll(volatile LONG *);
/* Diagnostic count of registered, not-yet-signaled waiters. */
PHX DWORD WINAPI PhoenixPendingAddress32(volatile LONG *);
#endif
