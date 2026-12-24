#include "GameCore/Definition/CommemorationTypeMaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Era.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228ba80
const char * CommemorationTypeMaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join CommemorationTypes as T2 on T2.MaximumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228ba90
void CommemorationTypeMaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType * row, const GameCore::Definition::Era * value) {
    row->SetMaximumGameEraReference(value);
}

} // namespace GameCore::Definition
