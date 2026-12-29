#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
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
