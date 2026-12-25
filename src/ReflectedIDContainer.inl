#pragma once

#include "ReflectedIDContainer.hpp"

// Linux XP2 RVA 0x27c9690
// Linux XP2 RVA 0x27d1600
// Linux XP2 RVA 0x27f3b10
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::ReflectedIDContainer()
    : m_uiCount(0), m_uiLastIndex(0), m_pHeadAllocatedEntry(nullptr), m_pTailAllocatedEntry(nullptr) {}

// Linux XP2 RVA 0x27c96b0
// Linux XP2 RVA 0x27d1620
// Linux XP2 RVA 0x27f3b30
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::~ReflectedIDContainer() {
    Destroy();
}

// Linux XP2 RVA 0x27c97b0
// Linux XP2 RVA 0x27d1720
// Linux XP2 RVA 0x27f3c30
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
void ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Clear() {
    if (m_kBlocks.size()) {
        for (auto block = m_kBlocks.begin(); block != m_kBlocks.end(); ++block) {
            for (unsigned i = 0; i < InstancesPerBlock; ++i) {
                BlockEntry& entry = (*block)->m_aEntries[i];
                if (entry.m_pObject) {
                    entry.m_pObject->~T();
                    entry.m_pObject = nullptr;
                }
            }
        }
    }
    m_uiCount = 0;
    m_uiLastIndex = 0;
    m_pHeadAllocatedEntry = nullptr;
    m_pTailAllocatedEntry = nullptr;
}

// Linux XP2 RVA 0x27c9a90
// Linux XP2 RVA 0x27d1920
// Linux XP2 RVA 0x27f4050
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
void ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Destroy() {
    Clear();
    for (auto block = m_kBlocks.begin(); block != m_kBlocks.end(); ++block) Platform::Free(*block);
    m_kBlocks.clear();
}

// Linux XP2 RVA 0x27c9920
// Linux XP2 RVA 0x27d17c0
// Linux XP2 RVA 0x27f3fb0
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
T * ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Find(GameCore::IDType id) const {
    if (id != static_cast<uint>(-1)) {
        const uint uiIndex = id & ((1u << IndexBitsTotal) - 1);
        const uint uiBlock = uiIndex / InstancesPerBlock;
        if (uiBlock < m_kBlocks.size()) return m_kBlocks[uiBlock]->m_aEntries[uiIndex - uiBlock * InstancesPerBlock].m_pObject;
    }
    return nullptr;
}
