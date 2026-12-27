#pragma once

#include "uint32.hpp"
#include "Libraries.hpp"

#include "Platform/ReadWriteLock.hpp"
#include "byte.hpp"
#include "dword.hpp"
#include "int32.hpp"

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

} // namespace Platform
