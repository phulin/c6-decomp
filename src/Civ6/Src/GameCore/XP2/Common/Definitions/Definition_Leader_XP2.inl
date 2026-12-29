#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader_XP2.h"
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
