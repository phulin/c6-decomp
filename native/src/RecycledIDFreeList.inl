#pragma once

#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x2a5d3c0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::FreeSize() const { return Capacity() - Size(); }

// Linux XP2 RVA 0x2a5d3e0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::BeginFreeEntryIndex() const { return m_uiHeadFreeEntry; }

// Linux XP2 RVA 0x2a5d3f0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::NextFreeEntryIndex(uint i) const {
    return i == InvalidID ? i : m_kBlocks[i / N]->m_aEntries[i % N].m_uiPrev;
}
