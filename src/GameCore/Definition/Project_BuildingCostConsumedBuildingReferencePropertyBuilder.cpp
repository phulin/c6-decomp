#include "GameCore/Definition/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b850
const char * Project_BuildingCostConsumedBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Project_BuildingCosts as T2 on T2.ConsumedBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b890
void Project_BuildingCostConsumedBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost * row, const GameCore::Definition::Building * value) {
    row->SetConsumedBuildingReference(value);
}

} // namespace GameCore::Definition
