#include "GameCore/Definition/BuildingReplaceReplacementBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287550
const char * BuildingReplaceReplacementBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingReplaces as T2 on T2.CivUniqueBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287560
void BuildingReplaceReplacementBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace * row, const GameCore::Definition::Building * value) {
    row->SetReplacementBuildingReference(value);
}

} // namespace GameCore::Definition
