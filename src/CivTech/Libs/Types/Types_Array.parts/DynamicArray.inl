#pragma once

#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Array.parts/DynamicArrayUtility.inl"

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

// Linux XP2 RVA 0x2d07670
// Linux XP2 RVA 0x2d1cfe0
template<class T, class MemHook, bool Pod>
void DynamicArray<T, MemHook, Pod>::deallocate() {
    Details::DynamicArrayUtility<Pod>::destruct(m_pData, m_nSize);
    this->LocalFree(m_pData);
    m_pData = nullptr;
    m_nSize = 0;
}

// Linux XP2 RVA 0x2d073d0
// Linux XP2 RVA 0x2d1ce00
template<class T, class MemHook, bool Pod>
void DynamicArray<T, MemHook, Pod>::resize(size_t count) {
    if (m_nSize == static_cast<uint>(count)) return;
    deallocate();
    if (count == 0) return;
    m_nSize = static_cast<uint>(count);
    m_pData = static_cast<T*>(this->LocalAlloc(count * sizeof(T), alignof(T)));
    Details::DynamicArrayUtility<Pod>::construct(m_pData, m_nSize);
}

// Linux XP2 RVA 0x2d08600
// Linux XP2 RVA 0x2d1ded0
template<class T, class MemHook, bool Pod>
T& DynamicArray<T, MemHook, Pod>::at(size_t index) {
    return m_pData[index];
}

// Linux XP2 RVA 0x2d07ef0
// Linux XP2 RVA 0x2d1dd80
template<class T, class MemHook, bool Pod>
T& DynamicArray<T, MemHook, Pod>::operator[](size_t index) {
    return at(index);
}

} // namespace Types
