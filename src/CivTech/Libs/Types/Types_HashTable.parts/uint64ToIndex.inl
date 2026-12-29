#pragma once

#include "CivTech/Libs/Types/Types_HashTable.h"

namespace Types::Indexing {

// Linux XP2 RVA 0x2bfefb0
inline uint32 uint64ToIndex::Hash(uint64 nUint) {
    return static_cast<uint32>(nUint) ^ static_cast<uint32>(nUint >> 32);
}

} // namespace Types::Indexing
