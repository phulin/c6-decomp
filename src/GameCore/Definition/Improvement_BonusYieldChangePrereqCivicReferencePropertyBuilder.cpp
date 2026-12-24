#include "GameCore/Definition/Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298a80
const char * Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_BonusYieldChanges as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298a90
void Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
