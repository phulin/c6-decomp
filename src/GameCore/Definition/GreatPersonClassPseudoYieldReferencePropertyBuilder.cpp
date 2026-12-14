#include "GameCore/Definition/GreatPersonClassPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/great_person_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2295f00
const char* GreatPersonClassPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join GreatPersonClasses as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2295f10
void GreatPersonClassPseudoYieldReferencePropertyBuilder::AssignProperty(
    GreatPersonClass* row, const PseudoYield* value) {
    row->SetPseudoYieldReference(value);
}

} // namespace GameCore::Definition
