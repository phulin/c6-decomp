#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCulturalIdentity.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8d890
void PlayerCulturalIdentity::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8d830
void * PlayerCulturalIdentity::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IPlayerCulturalIdentity1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

PlayerCulturalIdentity::PlayerCulturalIdentity(const GameCore::Player::Instance & player) : m_uiRefCount(1), m_Player(player) {}

float PlayerCulturalIdentity::GetAverageIdentityPerTurn() const {
    FixedPointT<8u> total(0);
    int count = 0;
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        total += city.GetCulturalIdentity().CalculateIdentityPerTurn(player);
        ++count;
    }
    if (count == 0) return 0.0f;
    return (total / FixedPointT<8u>(count)).AsFloat();
}

int PlayerCulturalIdentity::GetMinIdentityPerTurn() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().CalculateIdentityPerTurn(player);
        value = value == FixedPointT<8u>(0) ? current : Platform::Min(value, current);
    }
    return value.AsInt();
}

int PlayerCulturalIdentity::GetMaxIdentityPerTurn() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().CalculateIdentityPerTurn(player);
        value = value == FixedPointT<8u>(0) ? current : Platform::Max(value, current);
    }
    return value.AsInt();
}

float PlayerCulturalIdentity::GetAverageLoyalty() const {
    FixedPointT<8u> total(0);
    int count = 0;
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        total += city.GetCulturalIdentity().GetLoyalty();
        ++count;
    }
    if (count == 0) return 0.0f;
    return (total / FixedPointT<8u>(count)).AsFloat();
}

int PlayerCulturalIdentity::GetMinLoyalty() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().GetLoyalty();
        value = value == FixedPointT<8u>(0) ? current : Platform::Min(value, current);
    }
    return value.AsInt();
}

int PlayerCulturalIdentity::GetMaxLoyalty() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().GetLoyalty();
        value = value == FixedPointT<8u>(0) ? current : Platform::Max(value, current);
    }
    return value.AsInt();
}

float PlayerCulturalIdentity::GetAverageLoyaltyPerTurn() const {
    FixedPointT<8u> total(0);
    int count = 0;
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        total += city.GetCulturalIdentity().CalculateLoyaltyPerTurn();
        ++count;
    }
    if (count == 0) return 0.0f;
    return (total / FixedPointT<8u>(count)).AsFloat();
}

int PlayerCulturalIdentity::GetMinLoyaltyPerTurn() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().CalculateLoyaltyPerTurn();
        value = value == FixedPointT<8u>(0) ? current : Platform::Min(value, current);
    }
    return value.AsInt();
}

int PlayerCulturalIdentity::GetMaxLoyaltyPerTurn() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().CalculateLoyaltyPerTurn();
        value = value == FixedPointT<8u>(0) ? current : Platform::Max(value, current);
    }
    return value.AsInt();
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
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

void PlayerCulturalIdentity::operator delete(void* p) { Context::Free(p); }

// Linux XP2 RVA 0x2c8d7f0
void* PlayerCulturalIdentity::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
