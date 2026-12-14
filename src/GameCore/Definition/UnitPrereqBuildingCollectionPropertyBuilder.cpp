#include "GameCore/Definition/UnitPrereqBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324400
const char* UnitPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "inner join Units as T3 on T3.UnitType = T2.Unit "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2324410
void UnitPrereqBuildingCollectionPropertyBuilder::AssignProperty(
    Unit* row, BuildingReferenceCollection&& value) {
    row->SetPrereqBuildingCollection(std::move(value));
}

} // namespace GameCore::Definition
