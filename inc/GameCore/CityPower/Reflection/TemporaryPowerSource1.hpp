#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::CityPower::Reflection {

struct TemporaryPowerSource1 {
    GameCore::FixedPoint m_xAmount;
    GameCore::ResourceTypes m_eSource;
    GameCore::Player::CityID m_kFromCity;
};

} // namespace GameCore::CityPower::Reflection
