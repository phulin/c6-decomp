#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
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
