#pragma once

#if 0 // XP2 scaffold
// GameCore::Configuration::Utility
namespace GameCore::Configuration {
class Utility {
public:
    // XP2 declaration 0x28ec460  stock configuration
    static Data::TypedVariant * SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, int iValue, bool bForce);
    // XP2 declaration 0x28ec4c0
    static Data::TypedVariant * SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, uint uiValue, bool bForce);
    // XP2 declaration 0x28ec520
    static Data::TypedVariant * SetDefaultValue(Data::TypedVariantMap * pkMap, Data::VariantKey key, float fValue, bool bForce);
};
}
#endif // XP2 scaffold
