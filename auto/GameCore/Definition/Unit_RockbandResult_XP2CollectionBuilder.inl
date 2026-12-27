#pragma once
#include "GameCore/Definition/Unit_RockbandResult_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Unit_RockbandResult_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Unit_RockbandResults_XP2";
}
}
namespace GameCore::Definition {
inline const char * Unit_RockbandResult_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AlbumSales, BaseProbability, Description, Dies, ExtraPromotion, GainsLevel, Name, "
           "PerformanceStars, ResultType, TourismBomb FROM Unit_RockbandResults_XP2 ORDER BY rowid";
}
}
