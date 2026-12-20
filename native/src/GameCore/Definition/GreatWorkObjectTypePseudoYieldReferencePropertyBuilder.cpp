#include "GameCore/Definition/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/PseudoYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22968d0
const char * GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join GreatWorkObjectTypes as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22968e0
void GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWorkObjectType * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}

} // namespace GameCore::Definition
