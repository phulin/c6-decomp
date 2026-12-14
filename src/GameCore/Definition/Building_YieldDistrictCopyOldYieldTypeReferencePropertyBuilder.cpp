#include "GameCore/Definition/Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/building_yield_district_copy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287d00
const char* Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_YieldDistrictCopies as T2 on T2.OldYieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287d10
void Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::AssignProperty(
    Building_YieldDistrictCopy* row, const Yield* value) {
    row->SetOldYieldTypeReference(value);
}

} // namespace GameCore::Definition
