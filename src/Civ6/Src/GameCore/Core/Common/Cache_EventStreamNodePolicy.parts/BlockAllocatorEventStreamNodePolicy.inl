#pragma once

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include <utility>

namespace GameCore::Cache {

// Linux XP2 template CacheNode.default
template<class T>
BlockAllocatorEventStreamNodePolicy<T>::BlockAllocatorEventStreamNodePolicy() {}

// Linux XP2 template CacheNode.copyData
template<class T>
BlockAllocatorEventStreamNodePolicy<T>::BlockAllocatorEventStreamNodePolicy(const T& x)
    : data(x) {}

// Linux XP2 template CacheNode.moveData
template<class T>
BlockAllocatorEventStreamNodePolicy<T>::BlockAllocatorEventStreamNodePolicy(T&& x)
    : data(std::move(x)) {}

// Linux XP2 template CacheNode.move
// Implicit member of the generated class.

// Linux XP2 template CacheNode.destructor
// Implicit member of the generated class.

// Linux XP2 template CacheNode.ALLOC_GetDeleted
template<class T>
bool BlockAllocatorEventStreamNodePolicy<T>::ALLOC_GetDeleted() const {
    return bDeleted;
}

// Linux XP2 template CacheNode.ALLOC_SetDeleted
template<class T>
void BlockAllocatorEventStreamNodePolicy<T>::ALLOC_SetDeleted(bool deleted) {
    bDeleted = deleted;
}

// Linux XP2 template CacheNode.ALLOC_GetNext
template<class T>
BlockAllocatorEventStreamNodePolicy<T>* BlockAllocatorEventStreamNodePolicy<T>::ALLOC_GetNext() const {
    return pNext;
}

// Linux XP2 template CacheNode.ALLOC_SetNext
template<class T>
void BlockAllocatorEventStreamNodePolicy<T>::ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy* next) {
    pNext = next;
}

// Linux XP2 template CacheNode.ALLOC_InitializeBlockElement
template<class T>
void BlockAllocatorEventStreamNodePolicy<T>::ALLOC_InitializeBlockElement() {
    bDeleted = true;
}

} // namespace GameCore::Cache
