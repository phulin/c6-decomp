#include "GameCore/Definition/BuildingYieldDistrictCopyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2286d10
const char* BuildingYieldDistrictCopyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldDistrictCopies as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2286da0
void BuildingYieldDistrictCopyReferencePropertyBuilder::AssignProperty(
    Building* row, Building_YieldDistrictCopyReferenceCollection&& value) {
    row->SetYieldDistrictCopyReference(std::move(value));
}

} // namespace GameCore::Definition
