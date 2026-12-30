#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#ifdef _WIN32
#include <intrin.h>

namespace Platform {

inline void ReadWriteLock::TakeReadLock(int32 count) {
    for (;;) {
        volatile int32 readers = m_iLock;
        if (readers >= 0 && readers <= INT32_MAX - count &&
            _InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&m_iLock),
                                        readers + count, readers) == readers)
            return;
        _mm_pause();
    }
}

inline int32 ReadWriteLock::ReleaseReadLock() {
    return _InterlockedDecrement(reinterpret_cast<volatile LONG*>(&m_iLock));
}

inline bool ReadWriteLock::TryWriteLock() {
    return _InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&m_iLock), INT32_MIN, 0) == 0;
}

inline void ReadWriteLock::ReleaseWriteLock() {
    _mm_sfence();
    m_iLock = 0;
}

} // namespace Platform

#endif
