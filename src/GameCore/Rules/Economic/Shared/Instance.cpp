#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "GameCore/Definition/building.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/district.hpp"
#include "GameCore/Definition/unit.hpp"
#include "GameCore/Definitions/functions.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Rules::Economic::Shared {

unsigned int CostGroup(const Definition::IProperties& row) {
    const auto* group = row.FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    return group ? c6::initialization::MakeHash(group->AsString()) : 0;
}

// Linux XP2 RVA 0x26ad940
unsigned int Instance::GetUnitCostGroup(GameCore::UnitTypes eUnit) {
    return CostGroup(*Definitions::GetUnitDefinitions().At(static_cast<unsigned>(eUnit)));
}

// Linux XP2 RVA 0x26ad9e0
unsigned int Instance::GetBuildingCostGroup(GameCore::BuildingTypes eBuilding) {
    return CostGroup(*Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(eBuilding)));
}

// Linux XP2 RVA 0x26ada80
unsigned int Instance::GetDistrictCostGroup(GameCore::DistrictTypes eDistrict) {
    return CostGroup(*Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict)));
}

} // namespace GameCore::Rules::Economic::Shared
