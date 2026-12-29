#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
namespace GameCore::Definition {
inline const char * GovernorPromotionConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionConditions";
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotionConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EarliestGameEra, GovernorPromotionType, HiddenWithoutPrereqs FROM "
           "GovernorPromotionConditions ORDER BY rowid";
}
}
