#include "GameCore/Definition/Building_XP2BuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287b40
const char * Building_XP2BuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Buildings_XP2 as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287b80
void Building_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2 * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

} // namespace GameCore::Definition
