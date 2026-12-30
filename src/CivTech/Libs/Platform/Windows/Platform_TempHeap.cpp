#include "CivTech/Libs/Platform/Common/Platform_TempHeap.h"
#include "CivTech/Libs/Platform/Windows/Platform_Atomics.h"
#include "CivTech/Libs/Platform/Windows/Platform_System.h"

namespace Platform {

// The executable owns the heap and supplies its storage to GameCore.
static std::atomic<TempHeap*> tempHeap{nullptr};

TempHeap* GetTempHeap() {
    auto* heap = tempHeap.load(std::memory_order_relaxed);
    if (!heap) {
        heap = reinterpret_cast<decltype(&GetTempHeap)>(GetProcAddress("EXP_GetTempHeap"))();
        tempHeap.store(heap, std::memory_order_relaxed);
    }
    return heap;
}

// Each allocation holds one read lock until the caller returns the block.
// The heap uses 32-bit offsets even on Win64.
void* TempHeap::Allocate(size_t bytes) {
    const uint32 size = (static_cast<uint32>(bytes) + 15u) & ~15u;
    m_Lock.TakeReadLock(1);
    if (!size) return m_pMemHead;
    volatile int32 offset;
    do {
        offset = m_uiCurrentOffset;
        if (offset + size <= m_uiCapacity &&
            _InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&m_uiCurrentOffset),
                                        offset + size, offset) == offset)
            return m_pMemHead + offset;
    } while (offset + size <= m_uiCapacity);
    m_Lock.ReleaseReadLock();
    return nullptr;
}

void TempHeap::DeAllocate(const void* data) {
    if (data && m_Lock.ReleaseReadLock() == 0 && m_Lock.TryWriteLock()) {
        m_uiCurrentOffset = 0;
        m_Lock.ReleaseWriteLock();
    }
}

bool TempHeap::OwnsAllocation(const void* data) const {
    return m_pMemHead && data >= m_pMemHead && m_pMemHead + m_uiCapacity > data;
}

} // namespace Platform
