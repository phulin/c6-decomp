#include "GameCore/Definition/Improvement_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298fc0
const char * Improvement_YieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_YieldChanges as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298ff0
void Improvement_YieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_YieldChange * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition
