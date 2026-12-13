#include "c6/configuration_utility.hpp"

namespace c6::initialization {

// Linux XP2 RVA 0x28ec460
plot_yield::Property* ConfigurationUtility::SetDefaultValue(plot_yield::PropertyMap& values,
                                                          std::uint32_t key, std::int32_t value,
                                                          bool force) {
    auto [it, inserted] = values.try_emplace(key);
    if (inserted || force) it->second.Set(value);
    return &it->second;
}

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Configuration::Utility
// XP2 pending 0x28ec4c0
Data::TypedVariant * GameCore::Configuration::Utility::SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, uint uiValue, bool bForce) {
    throw "TODO: reconstruct 0x28ec4c0";
}
// XP2 pending 0x28ec520
Data::TypedVariant * GameCore::Configuration::Utility::SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, float fValue, bool bForce) {
    throw "TODO: reconstruct 0x28ec520";
}
#endif // XP2 scaffold
