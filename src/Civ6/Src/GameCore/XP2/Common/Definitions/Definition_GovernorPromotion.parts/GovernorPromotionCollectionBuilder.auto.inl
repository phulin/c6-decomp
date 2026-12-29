#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
namespace GameCore::Definition {
inline const char * GovernorPromotionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotions";
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BaseAbility, Column, Description, GovernorPromotionType, Level, Name FROM "
           "GovernorPromotions ORDER BY rowid";
}
}
