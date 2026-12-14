#include "GameCore/Definition/CivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/ReferenceIndices.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2288410
const char* CivicEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Civics as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2288420
void CivicEraReferencePropertyBuilder::AssignProperty(
    Civic* row, const Era* value) {
    row->SetEraReference(GameCore::Definition::reference_index(value));
}

} // namespace GameCore::Definition
