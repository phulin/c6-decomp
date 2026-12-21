#pragma once

#include "GameCore/CachedValue.hpp"

namespace GameCore {

// Linux XP2 RVA 0x289be60
template<class T>
CachedValue<T>::CachedValue() : m_Value(), m_bIsCached(false) {}

} // namespace GameCore
