#include <utility>
#include "GameCore/Definition/BuildingGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22850b0
const char * BuildingGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_GreatWorks as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2285140
void BuildingGreatWorkCollectionPropertyBuilder::AssignProperty(Building * building, Building_GreatWorkReferenceCollection && greatWorkCollection) {
    building->SetGreatWorkCollection(std::move(greatWorkCollection));
}

} // namespace GameCore::Definition
