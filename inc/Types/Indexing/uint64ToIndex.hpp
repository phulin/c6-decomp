#pragma once

#include "Libraries.hpp"

#include "uint32.hpp"
#include "uint64.hpp"

namespace Types::Indexing {

struct uint64ToIndex {
    // XP2 declaration 0x2bfefb0
    static uint32 Hash(uint64 nUint);
};

} // namespace Types::Indexing
