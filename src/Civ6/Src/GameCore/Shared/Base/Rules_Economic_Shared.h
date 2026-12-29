#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Rules::Economic::Shared {

class Instance {
public:
    // XP2 declaration 0x26ad840
    GameCore::FixedPoint GetYieldOffsetFromFaith(GameCore::YieldTypes eYield, const GameCore::City::Instance & kCity);
    // XP2 declaration 0x26ad940
    static uint GetUnitCostGroup(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x26ad9e0
    static uint GetBuildingCostGroup(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x26ada80
    static uint GetDistrictCostGroup(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x26adb20
    static uint GetProjectCostGroup(GameCore::ProjectTypes eProject);
};

} // namespace GameCore::Rules::Economic::Shared
