#include "GameCore/Definition/BuildingStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2285f70
const char* BuildingStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBuildings as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.Building "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2286000
void BuildingStartingBuildingCollectionPropertyBuilder::AssignProperty(
    Building* row, StartingBuildingReferenceCollection&& value) {
    row->SetStartingBuildingCollection(std::move(value));
}

} // namespace GameCore::Definition
