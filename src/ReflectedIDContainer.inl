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
