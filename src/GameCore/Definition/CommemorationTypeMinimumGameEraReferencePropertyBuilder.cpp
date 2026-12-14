#include "GameCore/Definition/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/commemoration_type.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228bab0
const char* CommemorationTypeMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join CommemorationTypes as T2 on T2.MinimumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228bac0
void CommemorationTypeMinimumGameEraReferencePropertyBuilder::AssignProperty(
    CommemorationType* row, const Era* value) {
    row->SetMinimumGameEraReference(value);
}

} // namespace GameCore::Definition
