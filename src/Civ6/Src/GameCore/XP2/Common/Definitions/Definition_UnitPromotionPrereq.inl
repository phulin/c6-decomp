#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
namespace GameCore::Definition {
inline const char * UnitPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotionPrereqs";
}
}
namespace GameCore::Definition {
inline const char * UnitPromotionPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqUnitPromotion, UnitPromotion FROM UnitPromotionPrereqs ORDER BY rowid";
}
}
