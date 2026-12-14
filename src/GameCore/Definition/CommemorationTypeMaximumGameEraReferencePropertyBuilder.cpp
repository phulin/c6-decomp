#include "GameCore/Definition/CommemorationTypeMaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/commemoration_type.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228ba80
const char* CommemorationTypeMaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join CommemorationTypes as T2 on T2.MaximumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228ba90
void CommemorationTypeMaximumGameEraReferencePropertyBuilder::AssignProperty(
    CommemorationType* row, const Era* value) {
    row->SetMaximumGameEraReference(value);
}

} // namespace GameCore::Definition
