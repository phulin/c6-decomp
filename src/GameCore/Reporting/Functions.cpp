#include "GameCore/Reporting/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVector.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Functions.cpp.h"

namespace GameCore::Reporting {

// Linux XP2 RVA 0x2d4c7f0
void AddString(Data::TypedVariantMap& map, Data::VariantKey key, const Localization::String& text) {
    auto* variant = map.FindVariant(key);
    if (!variant) {
        auto* strings = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Reporting_Strings.cpp",
            39, 1, 0) Data::TypedVariantVector;
        variant = map.SetVariant(key, strings);
    }
    Data::TypedVariantVector* strings = *variant;
    if (strings) {
        Localization::String copy(text);
        strings->AddVariant(copy.toUTF8());
    }
}

} // namespace GameCore::Reporting
