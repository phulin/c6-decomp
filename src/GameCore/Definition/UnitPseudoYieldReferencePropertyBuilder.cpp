#include "GameCore/Definition/UnitPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23244f0
const char * UnitPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join Units as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324500
void UnitPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}

} // namespace GameCore::Definition
