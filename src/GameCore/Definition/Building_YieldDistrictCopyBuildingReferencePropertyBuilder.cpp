#include "GameCore/Definition/Building_YieldDistrictCopyBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/building_yield_district_copy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287c80
const char* Building_YieldDistrictCopyBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_YieldDistrictCopies as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287cb0
void Building_YieldDistrictCopyBuildingReferencePropertyBuilder::AssignProperty(
    Building_YieldDistrictCopy* row, const Building* value) {
    row->SetBuildingReference(value);
}

} // namespace GameCore::Definition
