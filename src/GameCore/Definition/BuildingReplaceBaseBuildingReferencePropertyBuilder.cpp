#include "GameCore/Definition/BuildingReplaceBaseBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287500
const char * BuildingReplaceBaseBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingReplaces as T2 on T2.ReplacesBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287530
void BuildingReplaceBaseBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace * row, const GameCore::Definition::Building * value) {
    row->SetBaseBuildingReference(value);
}

} // namespace GameCore::Definition
