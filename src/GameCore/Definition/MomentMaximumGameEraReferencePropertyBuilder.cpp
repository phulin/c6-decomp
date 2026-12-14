#include "GameCore/Definition/MomentMaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/moment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299d60
const char* MomentMaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Moments as T2 on T2.MaximumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299d70
void MomentMaximumGameEraReferencePropertyBuilder::AssignProperty(
    Moment* row, const Era* value) {
    row->SetMaximumGameEraReference(value);
}

} // namespace GameCore::Definition
