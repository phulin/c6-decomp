#pragma once

#include "Civ6/Src/GameCore/Shared/Utilities.h"

namespace GameCore {

// Linux XP2 RVA 0x289be60
template<class T>
CachedValue<T>::CachedValue() : m_Value(), m_bIsCached(false) {}

// Linux XP2 RVA 0x289bdf0
template<class T>
void CachedValue<T>::Reset() {
    m_bIsCached = false;
}

// Linux XP2 RVA 0x289c3e0
template<class T>
bool CachedValue<T>::IsCached() const {
    return m_bIsCached;
}

// Linux XP2 RVA 0x289c3f0
template<class T>
const T& CachedValue<T>::Get() const {
    return m_Value;
}

// Linux XP2 RVA 0x289c400
template<class T>
const T& CachedValue<T>::Set(const T& kValue) const {
    m_Value = kValue;
    m_bIsCached = true;
    return m_Value;
}

} // namespace GameCore
