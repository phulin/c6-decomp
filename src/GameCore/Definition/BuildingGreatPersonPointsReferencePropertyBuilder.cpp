#include <utility>
#include "GameCore/Definition/BuildingGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284d30
const char * BuildingGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_GreatPersonPoints as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2284dc0
void BuildingGreatPersonPointsReferencePropertyBuilder::AssignProperty(Building * building, Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    building->SetGreatPersonPointsReference(std::move(greatPersonPointsReference));
}

} // namespace GameCore::Definition
