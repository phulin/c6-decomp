#pragma once

#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include <algorithm>
#include <cmath>

namespace Types::HashTable_Internal {

// Linux XP2 RVA 0x28e91c0
inline uint32 MapToRange32(uint32 x, uint32 N) {
    const uint32 mixed = x * 0x7f4a7c15u;
    return static_cast<uint32>((static_cast<uint64>(mixed) * N) >> 32);
}

// How far a slot lies past the preferred one, going round the end of the table.
// Linux XP2 RVA 0x28e91f0
inline uint32 ProbeLength(uint32 index, uint32 slot, uint32 nCapacity) {
    return slot >= index ? slot - index : nCapacity - index + slot;
}

// The smallest capacity that keeps this many elements within the load factor.
// Linux XP2 RVA 0x28e8ea0
inline uint32 CalculateNecessaryCapacity(uint32 nElements, float fLoadFactor) {
    if (!nElements) return 0;
    const float fElements = static_cast<float>(nElements);
    uint32 nCapacity = static_cast<uint32>(floorf(1.0f / fLoadFactor * fElements)) - 2;
    do ++nCapacity;
    while (fElements / nCapacity > fLoadFactor);
    const uint32 nMinimum = nElements + 1;
    return std::max(nMinimum > nCapacity ? nMinimum : nCapacity, 4u);
}

// Linux XP2 RVA 0x28e92d0
inline uint32 FindFirstSlot(uint32 nCapacity, const uint32* pHashes, uint32 nHash, uint32 nMaxProbes) {
    if (!nCapacity || nHash == ~0u) return ~0u;

    const uint32 first = MapToRange32(nHash, nCapacity);
    uint32 probe_count = 0;
    uint32 aSlot[4];
    aSlot[3] = first + 3;
    aSlot[2] = first + 2;
    aSlot[1] = first + 1;
    aSlot[0] = first;
    uint32 ret_value;
    // XP2 probes four consecutive slots per pass, preferring the first match.
    do {
        aSlot[3] = std::min(aSlot[3] - nCapacity, aSlot[3]);
        aSlot[2] = std::min(aSlot[2] - nCapacity, aSlot[2]);
        aSlot[1] = std::min(aSlot[1] - nCapacity, aSlot[1]);
        aSlot[0] = std::min(aSlot[0] - nCapacity, aSlot[0]);

        ret_value = ~0u;
        if (pHashes[aSlot[3]] == nHash) ret_value = aSlot[3];
        if (pHashes[aSlot[2]] == nHash) ret_value = aSlot[2];
        if (pHashes[aSlot[1]] == nHash) ret_value = aSlot[1];
        if (pHashes[aSlot[0]] == nHash) ret_value = aSlot[0];

        aSlot[3] += 4;
        aSlot[2] += 4;
        aSlot[1] += 4;
        aSlot[0] += 4;
        probe_count += 4;
    } while (probe_count <= nMaxProbes && ret_value == ~0u);
    return ret_value;
}

} // namespace Types::HashTable_Internal
