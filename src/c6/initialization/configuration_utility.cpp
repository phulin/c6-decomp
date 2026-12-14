#include "c6/initialization/configuration_utility.hpp"

namespace c6::initialization {

// Linux XP2 RVA 0x28ec460
Data::TypedVariant* ConfigurationUtility::SetDefaultValue(Data::TypedVariantMap* values,
                                                         Data::VariantKey key, int value, bool force) {
    auto* slot = values->FindVariant(key);
    if (!slot) return values->SetVariant(key, value);
    if (force) slot->Set(value);
    return slot;
}

// Linux XP2 RVA 0x28ec4c0
Data::TypedVariant* ConfigurationUtility::SetDefaultValue(Data::TypedVariantMap* values,
                                                         Data::VariantKey key, unsigned value, bool force) {
    auto* slot = values->FindVariant(key);
    if (!slot) return values->SetVariant(key, value);
    if (force) slot->Set(value);
    return slot;
}

// Linux XP2 RVA 0x28ec520
Data::TypedVariant* ConfigurationUtility::SetDefaultValue(Data::TypedVariantMap* values,
                                                         Data::VariantKey key, float value, bool force) {
    auto* slot = values->FindVariant(key);
    if (!slot) return values->SetVariant(key, value);
    if (force) slot->Set(value);
    return slot;
}

} // namespace c6::initialization
