#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.parts/MapImprovement.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8b6e0
uint MapImprovement::GetDirections() const {
    if (m_kImprovement.IsValid()) return m_kImprovement.GetDirections();
    return 0;
}

// Linux XP2 RVA 0x2c8b630
GameCore::PlayerTypes MapImprovement::GetOwner() const {
    if (m_kImprovement.IsValid()) return m_kImprovement.GetOwner();
    return static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x2c8b600
GameCore::ImprovementTypes MapImprovement::GetType() const {
    if (m_kImprovement.IsValid()) return m_kImprovement.GetType();
    return static_cast<GameCore::ImprovementTypes>(-1);
}

// Linux XP2 RVA 0x2c8b6a0
bool MapImprovement::HasDirection(GameCore::DirectionTypes eDirection) const {
    if (m_kImprovement.IsValid()) return m_kImprovement.HasDirection(eDirection);
    return false;
}

// Linux XP2 RVA 0x2c8b710
bool MapImprovement::IsPillaged() const {
    if (m_kImprovement.IsValid()) return m_kImprovement.IsPillaged();
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8b5f0
void MapImprovement::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8b590
void * MapImprovement::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IMapImprovement1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8b7b0
unsigned int MapImprovement::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

MapImprovement::MapImprovement(GameCore::Map::Improvement::Instance kImprovement) : m_kImprovement(kImprovement), m_uiRefCount(1) {}

static ::Data::TypedVariantVectorMap ms_kEmptyProperties;

const GameCore::Interfaces::IMapImprovement1::PropertyMap & MapImprovement::GetProperties() const {
    if (m_kImprovement.IsValid()) return m_kImprovement.GetProperties();
    return ms_kEmptyProperties;
}

GameCore::Player::ComponentID MapImprovement::GetID() const {
    if (m_kImprovement.IsValid()) return m_kImprovement.GetID();
    return GameCore::Player::ComponentID();
}

} // namespace GameCore::Exports
