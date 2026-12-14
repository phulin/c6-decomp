#include "GameCore/Definition/BuildingGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22850b0
const char* BuildingGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_GreatWorks as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2285140
void BuildingGreatWorkCollectionPropertyBuilder::AssignProperty(
    Building* row, Building_GreatWorkReferenceCollection&& value) {
    row->SetGreatWorkCollection(std::move(value));
}

} // namespace GameCore::Definition
