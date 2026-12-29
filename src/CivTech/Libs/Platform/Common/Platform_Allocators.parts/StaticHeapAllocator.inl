#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/AllocationSites.hpp"

namespace Platform {

// Linux XP2 RVA 0x1fcd990
// Linux XP2 RVA 0x2053640
// Linux XP2 RVA 0x243c1d0
template<int Pool, int Tag>
void* StaticHeapAllocator<Pool, Tag>::StaticAlloc(size_t bytes, size_t alignment) {
    return MallocAligned(bytes, alignment,
        Platform::AllocationSites::PlatformAllocators, 159, Pool, Tag);
}

// Linux XP2 RVA 0x1fcd9f0
// Linux XP2 RVA 0x2053660
// Linux XP2 RVA 0x243c1f0
template<int Pool, int Tag>
void StaticHeapAllocator<Pool, Tag>::StaticFree(void* data) {
    FreeAligned(data);
}

// Linux XP2 RVA 0x2724d60
template<int Pool, int Tag>
void* StaticHeapAllocator<Pool, Tag>::LocalAlloc(size_t bytes, size_t alignment) {
    return MallocAligned(bytes, alignment,
        Platform::AllocationSites::PlatformAllocators, 171, Pool, Tag);
}

// Linux XP2 RVA 0x2724ca0
template<int Pool, int Tag>
void StaticHeapAllocator<Pool, Tag>::LocalFree(void* data) {
    FreeAligned(data);
}

} // namespace Platform
