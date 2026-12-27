#pragma once

#include "Libraries.hpp"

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

} // namespace Platform
