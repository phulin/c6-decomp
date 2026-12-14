#include "GameCore/Definition/UnitOperationTargetDistrictReferencePropertyBuilder.hpp"
#include "c6/unit_operations/unit_operations.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324eb0
const char* UnitOperationTargetDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join UnitOperations as T2 on T2.TargetDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324ec0
void UnitOperationTargetDistrictReferencePropertyBuilder::AssignProperty(
    UnitOperation* row, const District* value) {
    row->SetTargetDistrictReference(value);
}

} // namespace GameCore::Definition
