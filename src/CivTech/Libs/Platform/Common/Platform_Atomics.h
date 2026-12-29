#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace Platform {

class alignas(64) ReadWriteLock {
public:
    volatile int32 m_iLock;
    // XP2 declaration 0x290da30
    ReadWriteLock();
    void TakeReadLock(int32);
    int32 ReleaseReadLock();
    bool TryWriteLock();
    void TakeWriteLock();
    void ReleaseWriteLock();
    bool IsLocked() const;
    bool IsWriteLocked() const;
    volatile int32 & Acquire() const;
};

} // namespace Platform

// Linux XP2 RVA 0x290da30
inline Platform::ReadWriteLock::ReadWriteLock() : m_iLock(0) {}
