#include "GameCore/Definition/BuildingPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287470
const char * BuildingPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingPrereqs as T2 on T2.Building = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22874b0
void BuildingPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingPrereq * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

} // namespace GameCore::Definition
