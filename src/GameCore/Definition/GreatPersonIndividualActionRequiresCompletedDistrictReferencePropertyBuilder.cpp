#include "GameCore/Definition/GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2295fb0
const char * GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresCompletedDistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2295fc0
void GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::District * value) {
    row->SetActionRequiresCompletedDistrictReference(value);
}

} // namespace GameCore::Definition
