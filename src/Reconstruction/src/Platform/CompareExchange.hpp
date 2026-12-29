#pragma once

#ifndef _WIN32
// XP2 imports the 32-bit operation from the Linux host.
extern "C" int _InterlockedCompareExchange(volatile int*, int, int);
#endif

namespace Platform {
__forceinline int CompareExchange(volatile int* destination, int exchange, int comparand) {
#ifdef _WIN32
    return ::_InterlockedCompareExchange(reinterpret_cast<volatile long*>(destination), exchange, comparand);
#else
    return ::_InterlockedCompareExchange(destination, exchange, comparand);
#endif
}
}
