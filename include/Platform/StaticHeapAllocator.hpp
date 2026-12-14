#pragma once

#include "Platform/Allocator.hpp"

namespace Platform {

template<int ePool, int nTag> struct StaticHeapAllocator;

// XP2 DWARF 0x070b54c3. The external string library uses pool 5 with tag 0.
template<>
struct StaticHeapAllocator<5, 0> {
    static void* StaticAlloc(std::size_t bytes, std::size_t alignment) {
        return MallocAligned(bytes, alignment,
            "../../../CivTech/Libs/Platform/Common/Platform_Allocators.h", 159, 5, 0);
    }
    static void StaticFree(void* data) { FreeAligned(data); }
    // Linux XP2 RVA 0x2724d60
    void* LocalAlloc(std::size_t bytes, std::size_t alignment) {
        return MallocAligned(bytes, alignment,
            "../../../CivTech/Libs/Platform/Common/Platform_Allocators.h", 171, 5, 0);
    }
    // Linux XP2 RVA 0x2724ca0
    void LocalFree(void* data) { FreeAligned(data); }
};

} // namespace Platform
