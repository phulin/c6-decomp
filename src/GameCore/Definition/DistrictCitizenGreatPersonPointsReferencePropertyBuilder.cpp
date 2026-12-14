#include "GameCore/Definition/DistrictCitizenGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228dca0
const char* DistrictCitizenGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_CitizenGreatPersonPoints as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228dd30
void DistrictCitizenGreatPersonPointsReferencePropertyBuilder::AssignProperty(
    District* row, District_CitizenGreatPersonPointReferenceCollection&& value) {
    row->SetCitizenGreatPersonPointsReference(std::move(value));
}

} // namespace GameCore::Definition
