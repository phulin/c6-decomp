#include <utility>
#include "GameCore/Definition/BuildingReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22858a0
const char * BuildingReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BuildingReplaces as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.ReplacesBuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2285930
void BuildingReplacedByCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReplaceReferenceCollection && replacedByCollection) {
    building->SetReplacedByCollection(std::move(replacedByCollection));
}

} // namespace GameCore::Definition
