#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionPrereq.h"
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
