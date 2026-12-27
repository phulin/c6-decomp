#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Buildings; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Definition/BuildingReference.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

// XP2 declaration 0x2896bb0
GameCore::FixedPoint ApplyYieldModifiers(GameCore::FixedPoint xBuildingYield, GameCore::YieldTypes eYield, GameCore::BuildingTypes eBuildingType, const GameCore::City::Buildings & rCityBuildings);
// XP2 declaration 0x28969f0
GameCore::FixedPoint CalculateYieldFromBuildingType(const GameCore::Definition::BuildingReference & pkBuildingType, GameCore::YieldTypes eYield, bool bCityIsPowered, int iModifiedPowerYield);

} // namespace GameCore::City
