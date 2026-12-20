#include "GameCore/Definition/MutuallyExclusiveBuildingBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299df0
const char * MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join MutuallyExclusiveBuildings as T2 on T2.Building = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299e20
void MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

} // namespace GameCore::Definition
