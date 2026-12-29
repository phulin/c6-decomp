#include "Civ6/Src/GameCore/XP2/Common/Configuration_Utility.h"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "au/GameCore/Configuration/Utility.cpp.h"

namespace GameCore::Configuration {

// Linux XP2 RVA 0x28ec460
Data::TypedVariant* Utility::SetDefaultValue(
    Data::TypedVariantMap* values, Data::VariantKey key, int value, bool force) {
    auto* slot = values->FindVariant(key);
    if (!slot) return values->SetVariant(key, value);
    if (force) slot->Set(value);
    return slot;
}

// Linux XP2 RVA 0x28ec4c0
Data::TypedVariant* Utility::SetDefaultValue(
    Data::TypedVariantMap* values, Data::VariantKey key, unsigned value, bool force) {
    auto* slot = values->FindVariant(key);
    if (!slot) return values->SetVariant(key, value);
    if (force) slot->Set(value);
    return slot;
}

// Linux XP2 RVA 0x28ec520
Data::TypedVariant* Utility::SetDefaultValue(
    Data::TypedVariantMap* values, Data::VariantKey key, float value, bool force) {
    auto* slot = values->FindVariant(key);
    if (!slot) return values->SetVariant(key, value);
    if (force) slot->Set(value);
    return slot;
}

} // namespace GameCore::Configuration
