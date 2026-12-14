#include "GameCore/Definition/StartingGovernmentEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/starting_government.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23212d0
const char* StartingGovernmentEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingGovernments as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23212e0
void StartingGovernmentEraReferencePropertyBuilder::AssignProperty(
    StartingGovernment* row, const Era* value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
