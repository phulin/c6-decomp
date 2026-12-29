#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.h"

namespace Data {

// Linux XP2 RVA 0x24233a0
// Linux XP2 RVA 0x24233d0
// Linux XP2 RVA 0x28698c0
// Linux XP2 RVA 0x28698f0
// Linux XP2 RVA 0x28e3c40
// Linux XP2 RVA 0x28e3c90
template<class T>
TypedVariant* TypedVariantMap::SetVariant(unsigned key, const T& value,
                                         VariantValueType type, unsigned flags) {
    return SetVariant(key, type, &value, sizeof(T), 1, flags);
}

// Linux XP2 RVA 0x2869920
// Linux XP2 RVA 0x2d818b0
template<class T>
TypedVariant* TypedVariantMap::SetVariant(unsigned key, const T* values, unsigned count,
                                         VariantValueType type, unsigned flags) {
    return SetVariant(key, type, values, sizeof(T), count, flags);
}

} // namespace Data
