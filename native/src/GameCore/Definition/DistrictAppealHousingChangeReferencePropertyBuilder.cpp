#include <utility>
#include "GameCore/Definition/DistrictAppealHousingChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228d8f0
const char * DistrictAppealHousingChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AppealHousingChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228d980
void DistrictAppealHousingChangeReferencePropertyBuilder::AssignProperty(District * district, AppealHousingChangeReferenceCollection && appealHousingChangeReference) {
    district->SetAppealHousingChangeReference(std::move(appealHousingChangeReference));
}

} // namespace GameCore::Definition
