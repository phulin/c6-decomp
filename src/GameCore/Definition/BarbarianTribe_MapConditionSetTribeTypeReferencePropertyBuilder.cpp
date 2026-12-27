#include "GameCore/Definition/BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2283cb0
const char * BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribes as T1 "
           "inner join BarbarianTribe_MapConditionSets as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2283ce0
void BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe_MapConditionSet * row, const GameCore::Definition::BarbarianTribe * value) {
    row->SetTribeTypeReference(value);
}

} // namespace GameCore::Definition
