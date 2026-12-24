#include "GameCore/Definition/BuildingConditionBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287410
const char * BuildingConditionBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingConditions as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287450
void BuildingConditionBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingCondition * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

} // namespace GameCore::Definition
