#include "GameCore/Definition/District_CitizenGreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district_citizen_great_person_point.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fab0
const char* District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join District_CitizenGreatPersonPoints as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228fae0
void District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::AssignProperty(
    District_CitizenGreatPersonPoint* row, const District* value) {
    row->SetDistrictReference(value);
}

} // namespace GameCore::Definition
