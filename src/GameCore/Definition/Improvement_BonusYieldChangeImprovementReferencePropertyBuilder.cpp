#include "GameCore/Definition/Improvement_BonusYieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement_bonus_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298a30
const char* Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_BonusYieldChanges as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298a60
void Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::AssignProperty(
    Improvement_BonusYieldChange* row, const Improvement* value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition
