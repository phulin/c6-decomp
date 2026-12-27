#pragma once
#include "GameCore/Definition/GovernorPromotionCollectionBuilder.hpp"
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
