#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform {

class Allocator {
public:
    virtual void * Allocate(size_t, size_t) = 0;
    virtual void Free(void *) = 0;
    // XP2 declaration 0x2d07660
    void * LocalAlloc(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2d07650
    void LocalFree(void * pBytes);
};

template<int POOL, int TAG>
class HeapAllocator : public ::Platform::Allocator {
public:
    // XP2 declaration 0x2a46cf0
    // XP2 declaration 0x2c025a0
    // XP2 declaration 0x2d07510
    // XP2 declaration 0x2d32850
    virtual void * Allocate(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2a46d20
    // XP2 declaration 0x2c025d0
    // XP2 declaration 0x2d07530
    // XP2 declaration 0x2d32880
    virtual void Free(void * pBytes);
};

template<int POOL, int TAG>
class TempHeapFallbackAllocator : public ::Platform::Allocator {
public:
    // XP2 declaration 0x2d73730
    virtual void * Allocate(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2d73780
    virtual void Free(void * pBytes);
};

template<int POOL, int TAG>
class StaticHeapAllocator {
public:
    // XP2 declaration 0x1fcd990
    // XP2 declaration 0x2053640
    // XP2 declaration 0x243c1d0
    static void * StaticAlloc(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x1fcd9f0
    // XP2 declaration 0x2053660
    // XP2 declaration 0x20974e0
    // XP2 declaration 0x243c1f0
    static void StaticFree(void * pBytes);
    // XP2 declaration 0x2707420
    // XP2 declaration 0x2724d60
    // XP2 declaration 0x2a4f3a0
    void * LocalAlloc(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x27070f0
    // XP2 declaration 0x2724ca0
    // XP2 declaration 0x2a4f4d0
    void LocalFree(void * pBytes);
};

template<int POOL, int TAG>
class StaticTempAllocator {
public:
    // XP2 declaration 0x2d47d90
    static void * StaticAlloc(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2d47c10
    static void StaticFree(void * pBytes);
    void * LocalAlloc(size_t, size_t);
    void LocalFree(void *);
};

inline void* Allocator::LocalAlloc(std::size_t bytes, std::size_t alignment) {
    return Allocate(bytes, alignment);
}
}
namespace Platform {
inline void Allocator::LocalFree(void* data) { Free(data); }
}

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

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
        C6_SOURCE_FILE(R"(CivTech\Libs\Platform\Common\Platform_Allocators.h)", "CivTech/Libs/Platform/Common/Platform_Allocators.h"), 67, Pool, Tag);
}

// Linux XP2 RVA 0x2d07530
// Linux XP2 RVA 0x2d32880
template<int Pool, int Tag>
void HeapAllocator<Pool, Tag>::Free(void* data) {
    FreeAligned(data);
}

// Linux XP2 RVA 0x1fcd990
// Linux XP2 RVA 0x2053640
// Linux XP2 RVA 0x243c1d0
template<int Pool, int Tag>
void* StaticHeapAllocator<Pool, Tag>::StaticAlloc(size_t bytes, size_t alignment) {
    return MallocAligned(bytes, alignment,
        C6_SOURCE_FILE(R"(CivTech\Libs\Platform\Common\Platform_Allocators.h)", "CivTech/Libs/Platform/Common/Platform_Allocators.h"), 159, Pool, Tag);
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
        C6_SOURCE_FILE(R"(CivTech\Libs\Platform\Common\Platform_Allocators.h)", "CivTech/Libs/Platform/Common/Platform_Allocators.h"), 171, Pool, Tag);
}

// Linux XP2 RVA 0x2724ca0
template<int Pool, int Tag>
void StaticHeapAllocator<Pool, Tag>::LocalFree(void* data) {
    FreeAligned(data);
}

} // namespace Platform
