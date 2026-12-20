#include "GameCore/Definition/CongressAiChangePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/PseudoYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228bb40
const char * CongressAiChangePseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join CongressAiChanges as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228bb50
void CongressAiChangePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}

} // namespace GameCore::Definition
