#include "GameCore/Definition/BuildingDependentBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284a10
const char* BuildingDependentBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingPrereqs as T2 on T2.Building = T1.BuildingType "
           "inner join Buildings as T3 on T3.BuildingType = T2.PrereqBuilding "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2284a50
void BuildingDependentBuildingCollectionPropertyBuilder::AssignProperty(
    Building* row, BuildingReferenceCollection&& value) {
    row->SetDependentBuildingCollection(std::move(value));
}

} // namespace GameCore::Definition
