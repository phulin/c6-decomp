#include <utility>
#include "GameCore/Definition/DistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228eaa0
const char * DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MutuallyExclusiveDistricts as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.District "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228eb30
void DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(District * district, MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference) {
    district->SetMutuallyExclusiveDistrictReference(std::move(mutuallyExclusiveDistrictReference));
}

} // namespace GameCore::Definition
