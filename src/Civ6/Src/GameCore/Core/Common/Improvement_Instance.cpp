#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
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
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e750
GameCore::ImprovementTypes Instance::GetType() const { return m_pkOwner->GetImprovementType(); }

// Linux XP2 RVA 0x2a3e760
GameCore::PlayerTypes Instance::GetOwner() const { return m_pkOwner->GetImprovementOwner(); }

// Linux XP2 RVA 0x2a3e790
bool Instance::IsPillaged() const { return m_pkOwner->IsImprovementPillaged(); }

} // namespace GameCore::Map::Improvement

namespace GameCore::Map {

// Linux XP2 RVA 0x2a3e770
GameCore::Map::Improvement::IDType Improvement::Instance::GetID() const {
    return m_pkOwner->GetImprovementID();
}

// Linux XP2 RVA 0x2a3e7a0
bool Improvement::Instance::HasDirection(GameCore::DirectionTypes eDirection) const {
    const auto* value = GetProperties().FindVariant(0xf9fa9bc3u);
    if (value) return ((static_cast<uint>(*value) >> (static_cast<uint>(eDirection) & 31u)) & 1u) != 0;
    return false;
}

// Linux XP2 RVA 0x2a3e7f0
uint Improvement::Instance::GetDirections() const {
    const auto* value = GetProperties().FindVariant(0xf9fa9bc3u);
    if (value) return static_cast<uint>(*value);
    return 0;
}

// Linux XP2 RVA 0x2a3e820
void Improvement::Instance::SetDirection(GameCore::DirectionTypes eDirection, bool bExclusive) {
    if (eDirection != GameCore::DirectionTypes::NO_DIRECTION) {
        auto& properties = EditProperties();
        if (!bExclusive) {
            properties.SetVariant(0xf9fa9bc3u, GetDirections() | (1u << (static_cast<uint>(eDirection) & 31u)));
        } else {
            properties.SetVariant(0xf9fa9bc3u, 1u << (static_cast<uint>(eDirection) & 31u));
        }
    } else if (bExclusive) {
        EditProperties().RemoveVariant(0xf9fa9bc3u);
    }
}

// Linux XP2 RVA 0x2a3e7d0
const GameCore::Map::Improvement::Instance::PropertyMap & Improvement::Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(GameCore::Map::Properties::Improvement);
}

// Linux XP2 RVA 0x2a3e8c0
GameCore::Map::Improvement::Instance::PropertyMap & Improvement::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(GameCore::Map::Properties::Improvement);
}

} // namespace GameCore::Map

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e8e0
void Manager::Initialize() {
    GetPropertyValueManager()->RegisterKey("Improvement");
}

} // namespace GameCore::Map::Improvement

namespace GameCore::Map {

// Linux XP2 RVA 0x2a3e900
Data::TypedVariantManager * Improvement::Manager::GetPropertyValueManager() {
    return Map::GetInstance().GetPropertyValueManager();
}

} // namespace GameCore::Map
