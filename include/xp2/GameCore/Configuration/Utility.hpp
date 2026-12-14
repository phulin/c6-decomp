#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Configuration {

class Utility {
public:
    // XP2 declaration 0x28ec4c0
    // DWARF: static Data::TypedVariant * SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, uint uiValue, bool bForce);
    static xp2::Type<"Data::TypedVariant"> * SetDefaultValue(xp2::Type<"Data::TypedVariantMap"> * pkMap, xp2::Type<"Data::VariantKey"> key, unsigned int uiValue, bool bForce);
    // XP2 declaration 0x28ec520
    // DWARF: static Data::TypedVariant * SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, float fValue, bool bForce);
    static xp2::Type<"Data::TypedVariant"> * SetDefaultValue(xp2::Type<"Data::TypedVariantMap"> * pkMap, xp2::Type<"Data::VariantKey"> key, float fValue, bool bForce);
};

} // namespace xp2::GameCore::Configuration
