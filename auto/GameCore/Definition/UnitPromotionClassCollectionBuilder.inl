#pragma once
#include "GameCore/Definition/UnitPromotionClassCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * UnitPromotionClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotionClasses";
}
}
namespace GameCore::Definition {
inline const char * UnitPromotionClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, PromotionClassType FROM UnitPromotionClasses ORDER BY rowid";
}
}
