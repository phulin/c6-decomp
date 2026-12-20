#include "GameCore/Definition/Building_ResourceCostBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_ResourceCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287a50
const char * Building_ResourceCostBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_ResourceCosts as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287a90
void Building_ResourceCostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_ResourceCost * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

} // namespace GameCore::Definition
