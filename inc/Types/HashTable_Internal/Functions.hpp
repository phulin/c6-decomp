#pragma once

#include "Libraries.hpp"

#include "uint32.hpp"

namespace Types::HashTable_Internal {

// XP2 declaration 0x28e8ea0
uint32 CalculateNecessaryCapacity(uint32 nElements, float fLoadFactor);
// XP2 declaration 0x28e92d0
uint32 FindFirstSlot(uint32 nCapacity, const uint32 * pHashes, uint32 nHash, uint32 nMaxProbes);
// XP2 declaration 0x28e91c0
uint32 MapToRange32(uint32 x, uint32 N);
// XP2 declaration 0x28e91f0
uint32 ProbeLength(uint32 index, uint32 slot, uint32 nCapacity);

} // namespace Types::HashTable_Internal
