#include "GameCore/Definition/Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325760
const char * Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2325780
void Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * row, const GameCore::Definition::Building * value) {
    row->SetPrereqBuildingReference(value);
}

} // namespace GameCore::Definition
