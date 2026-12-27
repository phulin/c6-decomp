#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ProjectTypes.hpp"

namespace GameCore::City {

struct RequiredPowerSource {
    GameCore::FixedPoint m_xAmount;
    GameCore::BuildingTypes m_eBuildingSource;
    GameCore::ProjectTypes m_eProjectSource;
    // XP2 declaration 0x28c0430
    RequiredPowerSource(GameCore::FixedPoint xAmount, GameCore::BuildingTypes eBuildingSource, GameCore::ProjectTypes eProjectSource);
    RequiredPowerSource(GameCore::FixedPoint, GameCore::BuildingTypes);
    RequiredPowerSource(GameCore::FixedPoint, GameCore::ProjectTypes);
    RequiredPowerSource(GameCore::FixedPoint);
    // XP2 declaration 0x28c15f0
    RequiredPowerSource();
    // XP2 declaration 0x28c0600
    AutoVariableString toString() const;
};

} // namespace GameCore::City
