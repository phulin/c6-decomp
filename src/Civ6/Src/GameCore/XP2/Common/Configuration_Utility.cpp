#include "Civ6/Src/GameCore/XP2/Common/Configuration_Utility.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace GameCore::Configuration {

// Linux XP2 RVA 0x28ec460
Data::TypedVariant* Utility::SetDefaultValue(
    Data::TypedVariantMap* values, Data::VariantKey key, int value, bool force) {
    auto* slot = values->FindVariant(key);
    if (slot) {
        if (force) slot->Set(value);
        return slot;
    }
    return values->SetVariant(key, value);
}

// Linux XP2 RVA 0x28ec4c0
Data::TypedVariant* Utility::SetDefaultValue(
    Data::TypedVariantMap* values, Data::VariantKey key, unsigned value, bool force) {
    auto* slot = values->FindVariant(key);
    if (slot) {
        if (force) slot->Set(value);
        return slot;
    }
    return values->SetVariant(key, value);
}

// Linux XP2 RVA 0x28ec520
Data::TypedVariant* Utility::SetDefaultValue(
    Data::TypedVariantMap* values, Data::VariantKey key, float value, bool force) {
    auto* slot = values->FindVariant(key);
    if (slot) {
        if (force) slot->Set(value);
        return slot;
    }
    return values->SetVariant(key, value);
}

} // namespace GameCore::Configuration
