#pragma once

#include "Libraries.hpp"

#include "Platform/Allocator.hpp"

namespace Platform {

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

} // namespace Platform
