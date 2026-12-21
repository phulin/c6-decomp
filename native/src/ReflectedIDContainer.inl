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
