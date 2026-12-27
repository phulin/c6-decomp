#pragma once
#include "GameCore/Definition/CivilizationLeaderCollectionBuilder.hpp"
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
