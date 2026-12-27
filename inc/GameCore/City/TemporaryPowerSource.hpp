#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::City {

struct TemporaryPowerSource {
    GameCore::FixedPoint m_xAmount;
    GameCore::ResourceTypes m_eSource;
    GameCore::Player::CityID m_kFromCity;
    // XP2 declaration 0x28c0200
    TemporaryPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::Player::CityID kFromCity);
    // XP2 declaration 0x28c10d0
    TemporaryPowerSource();
    // XP2 declaration 0x28c0570
    AutoVariableString toString() const;
};

} // namespace GameCore::City
