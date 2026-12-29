#pragma once

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

// Linux XP2 RVA 0x2a5d3c0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::FreeSize() const { return Capacity() - Size(); }

// Linux XP2 RVA 0x2a5d3e0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::BeginFreeEntryIndex() const { return m_uiHeadFreeEntry; }

// Linux XP2 RVA 0x2a5d3f0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::NextFreeEntryIndex(uint i) const {
    if (i != InvalidID) {
        const uint block = i / N;
        const uint offset = i - block * N;
        return m_kBlocks[block]->m_aEntries[offset].m_uiPrev;
    }
    return InvalidID;
}
