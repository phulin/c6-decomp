#include "GameCore/Definition/MomentMinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Moment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299d90
const char * MomentMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Moments as T2 on T2.MinimumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299da0
void MomentMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * row, const GameCore::Definition::Era * value) {
    row->SetMinimumGameEraReference(value);
}

} // namespace GameCore::Definition
