#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.parts/GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
namespace GameCore::Definition {
inline const char * GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join GovernorPromotionConditions as T2 on T2.EarliestGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionCondition * row, const GameCore::Definition::Era * value) {
    row->SetEarliestGameEraReference(value);
}
}
