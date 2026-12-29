#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionSet.h"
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
