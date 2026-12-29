#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLeader.h"
namespace GameCore::Definition {
inline const char * CivilizationLeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationLeaders";
}
}
namespace GameCore::Definition {
inline const char * CivilizationLeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CapitalName, CivilizationType, LeaderType FROM CivilizationLeaders ORDER BY rowid";
}
}
