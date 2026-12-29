#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.h"
namespace GameCore::Definition {
inline const char * SeasonCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Seasons";
}
}
namespace GameCore::Definition {
inline const char * SeasonCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, SeasonType FROM Seasons ORDER BY rowid";
}
}
