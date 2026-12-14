#include "GameCore/Definition/StartEraEraReferencePropertyBuilder.hpp"
#include "c6/initialization/initialization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23210c0
const char* StartEraEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartEras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23210d0
void StartEraEraReferencePropertyBuilder::AssignProperty(
    StartEra* row, const Era* value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
