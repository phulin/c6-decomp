#pragma once

#include "CivTech/Libs/Types/Types_Array.h"

namespace Types {

// Linux XP2 RVA 0x2d08000
// Linux XP2 RVA 0x2d097d0
// Linux XP2 RVA 0x2d19b70
template<class T>
ArrayWrapper<T>::ArrayWrapper(T* data, size_t count)
    : m_nCount(static_cast<uint>(count)), m_pElements(data) {}

// Linux XP2 RVA 0x2d06dd0
// Linux XP2 RVA 0x2d08610
// Linux XP2 RVA 0x2d09240
template<class T>
uint ArrayWrapper<T>::size() const {
    return m_nCount;
}

// Linux XP2 RVA 0x2d08620
// Linux XP2 RVA 0x2d08de0
// Linux XP2 RVA 0x2d09250
template<class T>
T& ArrayWrapper<T>::operator[](size_t index) const {
    return m_pElements[index];
}

} // namespace Types
