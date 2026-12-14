#include "GameCore/Definition/DistrictCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228e020
const char* DistrictCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_CitizenYieldChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228e0b0
void DistrictCitizenYieldChangesReferencePropertyBuilder::AssignProperty(
    District* row, District_CitizenYieldChangeReferenceCollection&& value) {
    row->SetCitizenYieldChangesReference(std::move(value));
}

} // namespace GameCore::Definition
