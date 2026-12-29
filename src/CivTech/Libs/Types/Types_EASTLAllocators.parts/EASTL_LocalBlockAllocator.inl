#pragma once

#include "CivTech/Libs/Types/Types_EASTLAllocators.h"

namespace Types {

// Linux XP2 RVA 0x290da90
template<size_t Size, size_t Count, class Hook>
EASTL_LocalBlockAllocator<Size, Count, Hook>::block::block() : mpNext(nullptr) {}

// Linux XP2 RVA 0x290daa0
template<size_t Size, size_t Count, class Hook>
auto EASTL_LocalBlockAllocator<Size, Count, Hook>::block::InitFreeList() -> alloc* {
    for (size_t i = 1; i < Count; ++i)
        maAllocs[i - 1].mpNext = &maAllocs[i];
    maAllocs[Count - 1].mpNext = nullptr;
    return maAllocs;
}

// Linux XP2 RVA 0x290d9e0
template<size_t Size, size_t Count, class Hook>
EASTL_LocalBlockAllocator<Size, Count, Hook>::EASTL_LocalBlockAllocator(const char*)
    : mpFree(mHeadBlock.InitFreeList()) {}

// Linux XP2 RVA 0x290db30
template<size_t Size, size_t Count, class Hook>
EASTL_LocalBlockAllocator<Size, Count, Hook>::EASTL_LocalBlockAllocator(
    const EASTL_LocalBlockAllocator& rhs)
    : mpFree(mHeadBlock.InitFreeList()), mAllocator(rhs.mAllocator) {}

// Linux XP2 RVA 0x290da10
template<size_t Size, size_t Count, class Hook>
EASTL_LocalBlockAllocator<Size, Count, Hook>::~EASTL_LocalBlockAllocator() {
    release();
}

// Linux XP2 RVA 0x290db70
template<size_t Size, size_t Count, class Hook>
void EASTL_LocalBlockAllocator<Size, Count, Hook>::release() {
    auto* current = mHeadBlock.mpNext;
    while (current) {
        auto* next = current->mpNext;
        mAllocator.LocalFree(current);
        current = next;
    }
}

// Linux XP2 RVA 0x290dc40
template<size_t Size, size_t Count, class Hook>
void EASTL_LocalBlockAllocator<Size, Count, Hook>::deallocate(void* p, size_t) {
    if (p) {
        auto* slot = static_cast<alloc*>(p);
        slot->mpNext = mpFree;
        mpFree = slot;
    }
}

} // namespace Types
