#pragma once
#include "GameCore/Definition/GovernorPromotionModifierCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GovernorPromotionModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionModifiers";
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotionModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotionType, ModifierId FROM GovernorPromotionModifiers ORDER BY rowid";
}
}
