#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ProjectTypes.hpp"

namespace GameCore::CityPower::Reflection {

struct RequiredPowerSource1 {
    GameCore::FixedPoint m_xAmount;
    GameCore::BuildingTypes m_eBuildingSource;
    GameCore::ProjectTypes m_eProjectSource;
};

} // namespace GameCore::CityPower::Reflection
