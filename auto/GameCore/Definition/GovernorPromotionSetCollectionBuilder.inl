#pragma once
#include "GameCore/Definition/GovernorPromotionSetCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GovernorPromotionSetCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionSets";
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotionSetCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotion, GovernorType FROM GovernorPromotionSets ORDER BY rowid";
}
}
