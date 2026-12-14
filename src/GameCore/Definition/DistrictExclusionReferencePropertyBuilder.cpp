#include "GameCore/Definition/DistrictExclusionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228e3a0
const char* DistrictExclusionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ExcludedDistricts as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228e430
void DistrictExclusionReferencePropertyBuilder::AssignProperty(
    District* row, ExcludedDistrictReferenceCollection&& value) {
    row->SetExclusionReference(std::move(value));
}

} // namespace GameCore::Definition
