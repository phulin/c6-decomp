#pragma once

#include <cstring>
#include <utility>

namespace GameCore::Cache {

template<class T>
struct BlockAllocatorEventStreamNodePolicy {
    // Linux XP2 template CacheNode.default
    BlockAllocatorEventStreamNodePolicy() {}

    // Linux XP2 template CacheNode.copyData
    BlockAllocatorEventStreamNodePolicy(const T& x) : data(x) {}

    // Linux XP2 template CacheNode.moveData
    BlockAllocatorEventStreamNodePolicy(T&& x) : data(std::move(x)) {}

    // Linux XP2 template CacheNode.move
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy&& x)
        : data(std::move(x.data)) {
        // A temporary node need not have initialized allocator metadata.
        std::memcpy(&pNext, &x.pNext, sizeof pNext);
        std::memcpy(&bDeleted, &x.bDeleted, sizeof bDeleted);
    }

    // Linux XP2 template CacheNode.destructor
    ~BlockAllocatorEventStreamNodePolicy() = default;

    // Linux XP2 template CacheNode.ALLOC_GetDeleted
    bool ALLOC_GetDeleted() const { return bDeleted; }

    // Linux XP2 template CacheNode.ALLOC_SetDeleted
    void ALLOC_SetDeleted(bool deleted) { bDeleted = deleted; }

    // Linux XP2 template CacheNode.ALLOC_InitializeBlockElement
    void ALLOC_InitializeBlockElement() { bDeleted = true; }

    // Linux XP2 template CacheNode.ALLOC_GetNext
    BlockAllocatorEventStreamNodePolicy* ALLOC_GetNext() const { return pNext; }

    // Linux XP2 template CacheNode.ALLOC_SetNext
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy* next) { pNext = next; }

    T data;
    BlockAllocatorEventStreamNodePolicy* pNext;
    bool bDeleted;
};

} // namespace GameCore::Cache
