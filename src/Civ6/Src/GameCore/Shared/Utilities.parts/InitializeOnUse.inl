#pragma once

#include "Civ6/Src/GameCore/Shared/Utilities.h"

namespace GameCore {

// Linux XP2 RVA 0x2c0d730
template<class T>
InitializeOnUse<T>::InitializeOnUse(IntitializerFunction func)
    : m_Func(func), m_bInitialized(false) {}

// Linux XP2 RVA 0x2c0d740
template<class T>
const T& InitializeOnUse<T>::Get() const {
    if (!m_bInitialized && m_Func) {
        m_bInitialized = true;
        m_Value = m_Func();
    }
    return m_Value;
}

} // namespace GameCore
