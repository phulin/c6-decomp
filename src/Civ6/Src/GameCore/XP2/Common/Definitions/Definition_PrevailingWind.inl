#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PrevailingWind.h"
namespace GameCore::Definition {
inline const char * PrevailingWindCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PrevailingWinds";
}
}
namespace GameCore::Definition {
inline const char * PrevailingWindCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DirectionType, MaximumLatitude, MinimumLatitude, Weight FROM PrevailingWinds ORDER BY "
           "rowid";
}
}
