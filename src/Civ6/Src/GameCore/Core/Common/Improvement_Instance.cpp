#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e750
GameCore::ImprovementTypes Instance::GetType() const { return m_pkOwner->GetImprovementType(); }

// Linux XP2 RVA 0x2a3e760
GameCore::PlayerTypes Instance::GetOwner() const { return m_pkOwner->GetImprovementOwner(); }

} // namespace GameCore::Map::Improvement

namespace GameCore::Map {

// Linux XP2 RVA 0x2a3e770
GameCore::Map::Improvement::IDType Improvement::Instance::GetID() const {
    return m_pkOwner->GetImprovementID();
}

} // namespace GameCore::Map

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e790
bool Instance::IsPillaged() const { return m_pkOwner->IsImprovementPillaged(); }

} // namespace GameCore::Map::Improvement

namespace GameCore::Map {

// Linux XP2 RVA 0x2a3e7a0
bool Improvement::Instance::HasDirection(GameCore::DirectionTypes eDirection) const {
    const auto* pkValue = GetProperties().FindVariant(0xf9fa9bc3u);
    if (pkValue) {
        return (static_cast<uint>(*pkValue) & (1u << static_cast<uint>(eDirection))) != 0;
    }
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
    if (eDirection == GameCore::DirectionTypes::NO_DIRECTION) {
        if (bExclusive) {
            EditProperties().RemoveVariant(0xf9fa9bc3u);
        }
    } else {
        if (bExclusive) {
            EditProperties().SetVariant(0xf9fa9bc3u, 1u << static_cast<uint>(eDirection));
        } else {
            EditProperties().SetVariant(0xf9fa9bc3u, GetDirections() | (1u << static_cast<uint>(eDirection)));
        }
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
