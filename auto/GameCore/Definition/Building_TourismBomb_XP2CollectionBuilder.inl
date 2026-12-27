#pragma once
#include "GameCore/Definition/Building_TourismBomb_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Building_TourismBomb_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_TourismBombs_XP2";
}
}
namespace GameCore::Definition {
inline const char * Building_TourismBomb_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, TourismBombValue FROM Building_TourismBombs_XP2 ORDER BY rowid";
}
}
