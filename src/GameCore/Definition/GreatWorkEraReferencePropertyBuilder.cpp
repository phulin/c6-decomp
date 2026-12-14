#include "GameCore/Definition/GreatWorkEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/great_work.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296470
const char* GreatWorkEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join GreatWorks as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296480
void GreatWorkEraReferencePropertyBuilder::AssignProperty(
    GreatWork* row, const Era* value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
