#include <utility>
#include "GameCore/Definition/DistrictGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228e720
const char * DistrictGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_GreatPersonPoints as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228e7b0
void DistrictGreatPersonPointsReferencePropertyBuilder::AssignProperty(District * district, District_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    district->SetGreatPersonPointsReference(std::move(greatPersonPointsReference));
}

} // namespace GameCore::Definition
