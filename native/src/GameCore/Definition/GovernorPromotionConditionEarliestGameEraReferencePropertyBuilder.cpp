#include "GameCore/Definition/GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22959f0
const char * GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join GovernorPromotionConditions as T2 on T2.EarliestGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2295a30
void GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionCondition * row, const GameCore::Definition::Era * value) {
    row->SetEarliestGameEraReference(value);
}

} // namespace GameCore::Definition
