#pragma once

#include "Data/TypedVariantKeyedContainer.hpp"

namespace Data {

// Linux XP2 RVA 0x27bde40
inline TypedVariantManager* TypedVariantKeyedContainer::GetManager() {
    return static_cast<TypedVariantManager*>(manager);
}

} // namespace Data
