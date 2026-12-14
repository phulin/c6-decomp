#include "GameCore/Definition/BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2283bf0
const char* BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribe_MapConditionSets as T1 "
           "inner join BarbarianTribe_MapConditions as T2 on T2.MapConditionSetType = T1.MapConditionSetType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2283c80
void BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::AssignProperty(
    BarbarianTribe_MapCondition* row, const BarbarianTribe_MapConditionSet* value) {
    row->SetMapConditionSetTypeReference(value);
}

} // namespace GameCore::Definition
