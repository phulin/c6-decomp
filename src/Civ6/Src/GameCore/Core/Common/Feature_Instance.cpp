#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x293b370
GameCore::FeatureTypes Feature::Instance::GetType() const {
    return m_pkOwner->GetFeatureType();
}

// Linux XP2 RVA 0x293b380
const GameCore::Map::FeatureLayout * Feature::Instance::GetLayout() const {
    return m_pkOwner->GetFeatureLayout();
}

// Linux XP2 RVA 0x293b390
GameCore::DirectionTypes Feature::Instance::GetDirection() const {
    const auto* value = GetProperties().FindVariant(0x4344acefu);
    if (value) return static_cast<GameCore::DirectionTypes>(static_cast<int>(*value));
    return GameCore::DirectionTypes::NO_DIRECTION;
}

// Linux XP2 RVA 0x293b3e0
void Feature::Instance::SetDirection(GameCore::DirectionTypes eDirection) {
    auto& properties = EditProperties();
    if (eDirection == GameCore::DirectionTypes::NO_DIRECTION) {
        properties.RemoveVariant(0x4344acefu);
    } else {
        properties.SetVariant(0x4344acefu, static_cast<int>(eDirection));
    }
}

// Linux XP2 RVA 0x293b3c0
const GameCore::Map::Feature::Instance::PropertyMap & Feature::Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(GameCore::Map::Properties::Feature);
}

// Linux XP2 RVA 0x293b420
GameCore::Map::Feature::Instance::PropertyMap & Feature::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(GameCore::Map::Properties::Feature);
}

} // namespace GameCore::Map
