#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::CityPower::Reflection {

struct GeneratedPowerSource1 {
    GameCore::FixedPoint m_xAmount;
    GameCore::ResourceTypes m_eSource;
    GameCore::FixedPoint m_xSourceConsumed;
    GameCore::Player::CityID m_kToCity;
    GameCore::PlotCoord m_kLocation;
};

} // namespace GameCore::CityPower::Reflection
