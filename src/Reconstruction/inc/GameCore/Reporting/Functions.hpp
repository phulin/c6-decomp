#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace Localization { class String; }

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"

namespace GameCore::Reporting {

// XP2 declaration 0x2d4c8e0
void AddString(::Data::TypedVariantMap & kMap, const char * pszKey, const Localization::String & kString);
// XP2 declaration 0x2d4c7f0
void AddString(::Data::TypedVariantMap & kMap, ::Data::VariantKey eKey, const Localization::String & kString);
// XP2 declaration 0x2d4c7b0
void SetString(::Data::TypedVariantMap & kMap, const char * pszKey, const Localization::String & kString);
// XP2 declaration 0x2d4c740
void SetString(::Data::TypedVariantMap & kMap, ::Data::VariantKey eKey, const Localization::String & kString);

} // namespace GameCore::Reporting
