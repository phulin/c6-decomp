#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Rules::Economic::Shared {

class Instance {
public:
    // XP2 declaration 0x26ad940
    static unsigned int GetUnitCostGroup(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x26ad9e0
    static unsigned int GetBuildingCostGroup(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x26ada80
    static unsigned int GetDistrictCostGroup(GameCore::DistrictTypes eDistrict);
};

} // namespace xp2::GameCore::Rules::Economic::Shared
