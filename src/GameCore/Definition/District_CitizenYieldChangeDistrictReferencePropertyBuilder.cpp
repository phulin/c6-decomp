#include "GameCore/Definition/District_CitizenYieldChangeDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district_citizen_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fb30
const char* District_CitizenYieldChangeDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join District_CitizenYieldChanges as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228fb60
void District_CitizenYieldChangeDistrictReferencePropertyBuilder::AssignProperty(
    District_CitizenYieldChange* row, const District* value) {
    row->SetDistrictReference(value);
}

} // namespace GameCore::Definition
