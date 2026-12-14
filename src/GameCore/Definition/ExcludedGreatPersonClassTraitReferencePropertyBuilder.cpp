#include "GameCore/Definition/ExcludedGreatPersonClassTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/excluded_great_person_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22928a0
const char* ExcludedGreatPersonClassTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedGreatPersonClasses as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22928e0
void ExcludedGreatPersonClassTraitReferencePropertyBuilder::AssignProperty(
    ExcludedGreatPersonClass* row, const Trait* value) {
    row->SetTraitReference(value);
}

} // namespace GameCore::Definition
