#include <utility>
#include "GameCore/Definition/BuildingUnitsPermittedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2286320
const char * BuildingUnitsPermittedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.Unit = T1.UnitType "
           "inner join Buildings as T3 on T3.BuildingType = T2.PrereqBuilding "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2286360
void BuildingUnitsPermittedCollectionPropertyBuilder::AssignProperty(Building * building, UnitReferenceCollection && unitsPermittedCollection) {
    building->SetUnitsPermittedCollection(std::move(unitsPermittedCollection));
}

} // namespace GameCore::Definition
