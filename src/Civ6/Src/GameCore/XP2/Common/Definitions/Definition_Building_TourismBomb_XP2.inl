#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.h"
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
