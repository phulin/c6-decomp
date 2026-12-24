#include "GameCore/Definition/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229ab50
const char * Policy_XP1MaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Policies_XP1 as T2 on T2.MaximumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229ab90
void Policy_XP1MaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy_XP1 * row, const GameCore::Definition::Era * value) {
    row->SetMaximumGameEraReference(value);
}

} // namespace GameCore::Definition
