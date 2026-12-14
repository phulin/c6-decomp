#include "GameCore/Definition/Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/building_yield_district_copy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287cd0
const char* Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_YieldDistrictCopies as T2 on T2.NewYieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287ce0
void Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::AssignProperty(
    Building_YieldDistrictCopy* row, const Yield* value) {
    row->SetNewYieldTypeReference(value);
}

} // namespace GameCore::Definition
