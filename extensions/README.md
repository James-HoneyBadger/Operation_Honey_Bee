# Operation Honey Bee native synchronization prototype

Original, app-local PE32 DLL targeting NT 5.0. It has no CRT dependency and imports only KERNEL32. It is not a replacement for KERNEL32 and does not pretend to implement the complete Windows 8 WaitOnAddress contract.

Build on a modern Linux host with i686 MinGW-w64:
```
sh extensions/build.sh
```
Copy build/PHXSYNC.DLL and build/PHXTEST.EXE to the same trusted directory in an isolated Windows 2000 guest. Run PHXTEST.EXE from a command prompt. Applications can link against build/libphxsync.a using extensions/src/phoenix_sync.h. DLL exports use WINAPI/stdcall with decorated and undecorated aliases.

PhoenixWaitAddress32: compare a naturally aligned writable LONG with an expected value; return immediately if different, otherwise register and wait on a per-waiter event. Writers publish via InterlockedExchange and then call PhoenixWakeAddressOne or PhoenixWakeAddressAll. Callers must recheck their predicate. Wakeups can be spurious. TRUE does not prove the value changed. FALSE sets ERROR_TIMEOUT or an error. The address must stay alive until all waiters return. No cross-process waits, arbitrary sizes, read-only addresses, FIFO guarantee, forced thread termination or DLL unloading while callers are active. PhoenixPendingAddress32 reports registered unsignaled waiters for diagnostics, not synchronization.

## Initial lab results
2026-12-12: both the existing BWC 3.0e guest and the independent Windows 2000 SP4 + Update Rollup 1 QA guest passed all seven tests. Tests include deterministic registered waiters on two addresses, single wakeup, broadcast and cleanup, and 100 four-thread iterations. Both guests are isolated KVM VMs with one virtual CPU. No system files were changed. This is preliminary evidence, not production qualification; SMP, long-running contention, memory and handle exhaustion, fairness, teardown races and error injection remain outstanding.

![Stock SP4 plus Rollup 1](../docs/screenshots/phoenix-sync-rollup.png)

![Extended kernel](../docs/screenshots/phoenix-sync-extended.png)

The first test erroneously treated only WAIT_OBJECT_0 as a successful WaitForMultipleObjects(wait-all) result. The observed value 3 is valid for four objects according to Microsoft's documentation; this was a harness bug, not evidence of an NT 5.0 defect. The revised test checks individual joins and thread exit codes.
https://learn.microsoft.com/en-us/windows/win32/api/synchapi/nf-synchapi-waitformultipleobjects

No application has yet been ported to this custom ABI. Future adapters require semantic tests and explicit application integration.

## Monotonic clock and API inventory
PHXCLOCK.DLL exposes PhoenixClockRead(ticks, frequency), returning process-local elapsed performance-counter ticks and ticks per second. Samples are serialized and clamped against backward movement. It is not a wall clock, GetTickCount64 or GetSystemTimePreciseAsFileTime replacement. Counter jumps forward and accuracy on old hardware, suspend/resume and SMP still need qualification. No fallback is claimed if QPC is unavailable. CLKTEST.EXE verifies six properties, including four concurrent threads with 10,000 reads each. Both SP4 + Rollup 1 and BWC 3.0e passed; both guests have one vCPU.

![Clock test on Rollup 1](../docs/screenshots/phoenix-clock-rollup.png)
![Clock test on extended kernel](../docs/screenshots/phoenix-clock-extended.png)

PHXAPI.EXE samples 20 selected system exports using system-directory DLL paths. The results are runtime availability checks only: a minus may indicate missing DLL, loader failure or missing export; a plus does not establish behavior or semantic correctness. Stock SP4 + Rollup 1 resolved 1/20, BWC 3.0e resolved 17/20. The three unresolved symbols on BWC are WaitOnAddress, WakeByAddressSingle and GetSystemTimePreciseAsFileTime. This small intentionally selected set does not measure general Win32 compatibility.

![Rollup inventory](../docs/screenshots/phoenix-api-rollup.png)
![Extended kernel inventory](../docs/screenshots/phoenix-api-extended.png)

Next: an independently reviewed Windows-compatible address wait adapter (arbitrary supported widths and explicit application integration), measured clock behavior, SMP tests, and application import analysis. Do not claim the custom PHX APIs are automatic replacements for missing Windows exports.
