#pragma once
#include "GameCore/Definition/GovernorPromotionPrereqCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GovernorPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionPrereqs";
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotionPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotionType, PrereqGovernorPromotion FROM GovernorPromotionPrereqs ORDER BY "
           "rowid";
}
}
