#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/Map/Plot/PackedBuildingType.hpp"
#include "GameCore/Map/Plot/PackedPlayerType.hpp"
#include "GameCore/Map/Plot/ValidDomainsType.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "int16.hpp"
#include "uint.hpp"
#include "uint32.hpp"

namespace GameCore::Map::Plot::Reflection {

struct CityAttributes1 {
    GameCore::Player::ComponentID::IDType m_idWorkingCity;
    GameCore::Player::ComponentID::IDType m_idOwningCity;
    GameCore::Player::ComponentID::IDType m_idDistrict;
    GameCore::Map::Plot::ValidDomainsType m_validDomains;
    uint32 m_uiPlotYieldEffect;
    GameCore::Map::Plot::PackedPlayerType m_ePlayer;
    GameCore::Map::Plot::PackedBuildingType m_eWonderType;
    // XP2 declaration 0x27f8c50
    bool IsValid() const;
    GameCore::PlayerTypes GetPlayer() const;
    GameCore::BuildingTypes GetWonderType() const;
    GameCore::Player::CityID GetWorkingCity() const;
    GameCore::Player::CityID GetOwningCity() const;
    GameCore::Player::DistrictID GetDistrict() const;
};

} // namespace GameCore::Map::Plot::Reflection
