#pragma once

#include "xp2/types.hpp"

namespace GameCore::Rules::Economic::Shared {

[[nodiscard]] unsigned int CostGroup(const Definition::IProperties& row);

class Instance {
public:
    static unsigned int GetUnitCostGroup(GameCore::UnitTypes eUnit);
    static unsigned int GetBuildingCostGroup(GameCore::BuildingTypes eBuilding);
    static unsigned int GetDistrictCostGroup(GameCore::DistrictTypes eDistrict);
};

} // namespace GameCore::Rules::Economic::Shared
