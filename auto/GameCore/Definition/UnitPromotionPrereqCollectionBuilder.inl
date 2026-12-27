#pragma once
#include "GameCore/Definition/UnitPromotionPrereqCollectionBuilder.hpp"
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
