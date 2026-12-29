#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Buildings; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

// XP2 declaration 0x2896bb0
GameCore::FixedPoint ApplyYieldModifiers(GameCore::FixedPoint xBuildingYield, GameCore::YieldTypes eYield, GameCore::BuildingTypes eBuildingType, const GameCore::City::Buildings & rCityBuildings);
// XP2 declaration 0x28969f0
GameCore::FixedPoint CalculateYieldFromBuildingType(const GameCore::Definition::BuildingReference & pkBuildingType, GameCore::YieldTypes eYield, bool bCityIsPowered, int iModifiedPowerYield);

} // namespace GameCore::City
