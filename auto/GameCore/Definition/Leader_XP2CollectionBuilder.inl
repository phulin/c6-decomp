#pragma once
#include "GameCore/Definition/Leader_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Leader_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Leaders_XP2";
}
}
namespace GameCore::Definition {
inline const char * Leader_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, LeaderType, MinorCivBonusType, OceanStart FROM Leaders_XP2 ORDER BY rowid";
}
}
