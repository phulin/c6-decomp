#include "GameCore/Definition/UnitOperationPrereqCivicReferencePropertyBuilder.hpp"
#include "c6/unit_operations/unit_operations.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324e40
const char* UnitOperationPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join UnitOperations as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324e60
void UnitOperationPrereqCivicReferencePropertyBuilder::AssignProperty(
    UnitOperation* row, const Civic* value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
