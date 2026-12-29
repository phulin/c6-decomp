#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/Data/TypedVariantVector.inl"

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
