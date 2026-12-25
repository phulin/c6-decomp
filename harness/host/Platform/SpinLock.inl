#pragma once

#include "Windows/Interlocked.hpp"

#include <emmintrin.h>

namespace Platform {

class SpinLock {
public:
    SpinLock() : taken(0) {}

    // Linux Civ6 VA 0x2f63ae0
    inline void Take() {
        while (_InterlockedCompareExchange(&taken, 1, 0)) _mm_pause();
    }

    // Linux Civ6 VA 0x2f63b10
    void Release() { taken = 0; }

private:
    volatile int taken;
};

class ScopedSpinLock {
public:
    // Linux Civ6 VA 0x2f63040
    explicit ScopedSpinLock(SpinLock& lock) : lock(lock) { lock.Take(); }
    ~ScopedSpinLock() { lock.Release(); }

private:
    SpinLock& lock;
};

} // namespace Platform
