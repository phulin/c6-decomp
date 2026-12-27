#pragma once
#include "GameCore/Definition/UnitPromotionCollectionBuilder.hpp"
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
