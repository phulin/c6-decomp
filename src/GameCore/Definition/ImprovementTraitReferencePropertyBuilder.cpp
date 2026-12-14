#include "GameCore/Definition/ImprovementTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22977a0
const char* ImprovementTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Improvements as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22977b0
void ImprovementTraitReferencePropertyBuilder::AssignProperty(
    Improvement* row, const Trait* value) {
    row->SetTraitReference(value);
}

} // namespace GameCore::Definition
