#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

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

MapImprovement::MapImprovement(GameCore::Map::Improvement::Instance kImprovement) : m_kImprovement(kImprovement), m_uiRefCount(1) {}

static ::Data::TypedVariantVectorMap ms_kEmptyProperties;

// Linux XP2 RVA 0x2c8b740
const GameCore::Interfaces::IMapImprovement1::PropertyMap & MapImprovement::GetProperties() const {
    if (m_kImprovement.IsValid()) return m_kImprovement.GetProperties();
    return ms_kEmptyProperties;
}

GameCore::Player::ComponentID MapImprovement::GetID() const {
    if (m_kImprovement.IsValid()) return m_kImprovement.GetID();
    return GameCore::Player::ComponentID();
}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

void MapImprovement::operator delete(void* p) { Context::Free(p); }

MapImprovement::~MapImprovement() = default;

// Linux XP2 RVA 0x2c8b540
void* MapImprovement::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
