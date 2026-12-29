#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/AllocationSites.hpp"

namespace Platform {

// The generated class uses implicit default and copy constructors.
// Linux XP2 RVA 0x2d07280 (default)
// Linux XP2 RVA 0x2d32830 (default)
// Linux XP2 RVA 0x2d07580 (copy)

// Linux XP2 RVA 0x2d07510
// Linux XP2 RVA 0x2d32850
template<int Pool, int Tag>
void* HeapAllocator<Pool, Tag>::Allocate(size_t bytes, size_t alignment) {
    return MallocAligned(bytes, alignment,
        Platform::AllocationSites::PlatformAllocators, 67, Pool, Tag);
}

// Linux XP2 RVA 0x2d07530
// Linux XP2 RVA 0x2d32880
template<int Pool, int Tag>
void HeapAllocator<Pool, Tag>::Free(void* data) {
    FreeAligned(data);
}

} // namespace Platform
