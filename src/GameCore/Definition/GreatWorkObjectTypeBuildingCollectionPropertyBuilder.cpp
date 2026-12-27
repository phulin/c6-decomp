#include <utility>
#include "GameCore/Definition/GreatWorkObjectTypeBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296880
const char * GreatWorkObjectTypeBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_GreatWorks as T2 on T2.BuildingType = T1.BuildingType "
           "inner join GreatWorkSlotTypes as T3 on T3.GreatWorkSlotType = T2.GreatWorkSlotType "
           "inner join GreatWork_ValidSubTypes as T4 on T4.GreatWorkSlotType = T3.GreatWorkSlotType "
           "inner join GreatWorkObjectTypes as T5 on T5.GreatWorkObjectType = T4.GreatWorkObjectType "
           "where T5.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22968b0
void GreatWorkObjectTypeBuildingCollectionPropertyBuilder::AssignProperty(GreatWorkObjectType * greatWorkObjectType, BuildingReferenceCollection && buildingCollection) {
    greatWorkObjectType->SetBuildingCollection(std::move(buildingCollection));
}

} // namespace GameCore::Definition
