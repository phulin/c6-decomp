#pragma once

#include "c6/plot_yield.hpp"

namespace c6::initialization {

struct ConfigurationUtility {
    static plot_yield::Property* SetDefaultValue(plot_yield::PropertyMap&, std::uint32_t key,
                                                 std::int32_t value, bool force);
};

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Configuration::Utility
namespace GameCore::Configuration {
class Utility {
public:
    // XP2 declaration 0x28ec4c0
    static Data::TypedVariant * SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, uint uiValue, bool bForce);
    // XP2 declaration 0x28ec520
    static Data::TypedVariant * SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, float fValue, bool bForce);
};
}
#endif // XP2 scaffold
