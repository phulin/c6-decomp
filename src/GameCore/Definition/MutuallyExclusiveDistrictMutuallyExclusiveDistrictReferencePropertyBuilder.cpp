#include "GameCore/Definition/MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299ec0
const char * MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join MutuallyExclusiveDistricts as T2 on T2.MutuallyExclusiveDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299ed0
void MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * row, const GameCore::Definition::District * value) {
    row->SetMutuallyExclusiveDistrictReference(value);
}

} // namespace GameCore::Definition
