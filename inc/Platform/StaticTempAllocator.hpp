#pragma once

#include "Libraries.hpp"

namespace Platform {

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

} // namespace Platform
