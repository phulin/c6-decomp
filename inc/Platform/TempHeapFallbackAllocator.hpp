#pragma once

#include "Libraries.hpp"

#include "Platform/Allocator.hpp"

namespace Platform {

template<int POOL, int TAG>
class TempHeapFallbackAllocator : public ::Platform::Allocator {
public:
    // XP2 declaration 0x2d73730
    virtual void * Allocate(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2d73780
    virtual void Free(void * pBytes);
};

} // namespace Platform
