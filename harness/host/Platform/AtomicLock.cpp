#include "Platform/AtomicLock.hpp"
#include "Windows/Interlocked.hpp"

#include <emmintrin.h>

namespace Platform::AtomicLock {

// Linux Civ6 VA 0x2f4c0c0
template<unsigned Spins>
ScopedLock_Infinite<Spins>::ScopedLock_Infinite(volatile int& lock) : m_Lock(lock) {
    while (_InterlockedCompareExchange(&lock, 1, 0)) _mm_pause();
}

template class ScopedLock_Infinite<400>;

} // namespace Platform::AtomicLock
