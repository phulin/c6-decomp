#include <utility>
#include "GameCore/Definition/BuildingYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2286990
const char * BuildingYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldChanges as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2286a20
void BuildingYieldChangesPropertyBuilder::AssignProperty(Building * building, Building_YieldChangeReferenceCollection && yieldChanges) {
    building->SetYieldChanges(std::move(yieldChanges));
}

} // namespace GameCore::Definition
