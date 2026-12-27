#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::City {

struct GeneratedPowerSource {
    GameCore::FixedPoint m_xAmount;
    GameCore::ResourceTypes m_eSource;
    GameCore::FixedPoint m_xSourceConsumed;
    GameCore::Player::CityID m_kToCity;
    GameCore::PlotCoord m_kLocation;
    // XP2 declaration 0x28c0480
    GeneratedPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed, GameCore::Player::CityID kToCity, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x28c1b20
    GeneratedPowerSource();
    // XP2 declaration 0x28c0660
    AutoVariableString toString() const;
};

} // namespace GameCore::City
