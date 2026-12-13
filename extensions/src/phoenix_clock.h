#ifndef PHOENIX_CLOCK_H
#define PHOENIX_CLOCK_H
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#ifdef PHOENIX_CLOCK_BUILD
#define PHXC __declspec(dllexport)
#else
#define PHXC __declspec(dllimport)
#endif
/* Process-local QPC ticks since first successful sample. Not wall time.
 * Nondecreasing in serialized sample order; resolution and drift depend
 * on the host counter. Returns FALSE if QPC is unavailable. */
PHXC BOOL WINAPI PhoenixClockRead(LONGLONG *ticks, LONGLONG *frequency);
#endif
