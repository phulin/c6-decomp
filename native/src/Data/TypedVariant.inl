#pragma once

#include "Data/TypedVariant.hpp"

namespace Data {

// Linux XP2 RVA 0x2c729e0
template<class T>
TypedVariant::operator T*() {
    return GetAs<T>();
}

// Linux XP2 RVA 0x2c72af0
template<class T>
T* TypedVariant::GetAs() {
    return IsArray() ? static_cast<T*>(m_value.m_pBuffer) : nullptr;
}

// Linux XP2 RVA 0x2702d10
// Linux XP2 RVA 0x27ffcf0
// Linux XP2 RVA 0x281c730
// Linux XP2 RVA 0x28e3d30
// Linux XP2 RVA 0x28ec3c0
// Linux XP2 RVA 0x2b59630
// Linux XP2 RVA 0x2b59650
// Linux XP2 RVA 0x2c6a540
template<class T>
const T* TypedVariant::GetAs() const {
    return IsArray() ? static_cast<const T*>(m_value.m_pBuffer) : nullptr;
}

} // namespace Data
