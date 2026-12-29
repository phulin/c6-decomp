#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "auto/GameCore/Exports/MapImprovement.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/IMapImprovement1.hpp"
#include "GameCore/Map/Improvement/Instance.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Exports/MapImprovement.hpp"

namespace GameCore::Exports {

} // namespace GameCore::Exports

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
