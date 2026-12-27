#pragma once
#include "GameCore/Definition/GovernorPromotionConditionCollectionBuilder.hpp"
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
