#include "GameCore/Definition/Policy_XP1MinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229abb0
const char * Policy_XP1MinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Policies_XP1 as T2 on T2.MinimumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229abc0
void Policy_XP1MinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy_XP1 * row, const GameCore::Definition::Era * value) {
    row->SetMinimumGameEraReference(value);
}

} // namespace GameCore::Definition
