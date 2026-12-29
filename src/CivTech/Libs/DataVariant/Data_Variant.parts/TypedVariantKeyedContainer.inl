#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"

namespace Data {

// Linux XP2 RVA 0x27bde40
inline TypedVariantManager* TypedVariantKeyedContainer::GetManager() {
    return static_cast<TypedVariantManager*>(manager);
}

} // namespace Data
