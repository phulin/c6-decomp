#include "GameCore/Definition/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2285430
const char* BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MutuallyExclusiveBuildings as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.Building "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22854c0
void BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(
    Building* row, MutuallyExclusiveBuildingReferenceCollection&& value) {
    row->SetMutuallyExclusiveBuildingReference(std::move(value));
}

} // namespace GameCore::Definition
