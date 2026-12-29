#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariant; }
namespace Data { class TypedVariantMap; }

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Configuration {

class Utility {
public:
    // XP2 declaration 0x28ec460
    static ::Data::TypedVariant * SetDefaultValue(::Data::TypedVariantMap * pkMap, ::Data::VariantKey key, int iValue, bool bForce);
    // XP2 declaration 0x28ec4c0
    static ::Data::TypedVariant * SetDefaultValue(::Data::TypedVariantMap * pkMap, ::Data::VariantKey key, uint uiValue, bool bForce);
    // XP2 declaration 0x28ec520
    static ::Data::TypedVariant * SetDefaultValue(::Data::TypedVariantMap * pkMap, ::Data::VariantKey key, float fValue, bool bForce);
};

} // namespace GameCore::Configuration
