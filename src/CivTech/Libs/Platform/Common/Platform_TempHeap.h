#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include <cstddef>

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

namespace Platform {

class TempHeap {
protected:
    ::Platform::ReadWriteLock m_Lock;
    byte * m_pMemHead;
    volatile int32 m_uiCurrentOffset;
    size_t m_uiCapacity;
    dword m_dwFlags;
public:
    TempHeap();
    ~TempHeap();
    void Shutdown();
    size_t Startup(size_t, byte *);
    void * Allocate(size_t);
    void DeAllocate(const void *);
    bool OwnsAllocation(const void *) const;
    size_t GetCapacity();
    size_t GetAvailable() const;
    void AssertIfNotCompletelyReleased() const;
};

TempHeap* GetTempHeap();

} // namespace Platform
