#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
namespace GameCore::Definition {
inline const char * UnitPromotionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotions";
}
}
namespace GameCore::Definition {
inline const char * UnitPromotionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Column, Description, Level, Name, PromotionClass, Specialization, UnitPromotionType "
           "FROM UnitPromotions ORDER BY rowid";
}
}
