#pragma once

#include "Types/DynamicArray.hpp"

namespace Types {

// Linux XP2 RVA 0x2d072a0
// Linux XP2 RVA 0x2d1cd10
template<class T, class MemHook, bool Pod>
DynamicArray<T, MemHook, Pod>::DynamicArray(MemHook hook)
    : MemHook(hook), m_pData(nullptr), m_nSize(0) {}

// Linux XP2 RVA 0x2d07430
// Linux XP2 RVA 0x2d1ce60
template<class T, class MemHook, bool Pod>
DynamicArray<T, MemHook, Pod>::~DynamicArray() {
    deallocate();
}

} // namespace Types
