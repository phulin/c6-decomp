#include "GameCore/Definition/DistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228eaa0
const char* DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MutuallyExclusiveDistricts as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.District "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228eb30
void DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(
    District* row, MutuallyExclusiveDistrictReferenceCollection&& value) {
    row->SetMutuallyExclusiveDistrictReference(std::move(value));
}

} // namespace GameCore::Definition
