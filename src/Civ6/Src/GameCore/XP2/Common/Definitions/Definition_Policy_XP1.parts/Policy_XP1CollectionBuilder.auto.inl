#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
namespace GameCore::Definition {
inline const char * Policy_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policies_XP1";
}
}
namespace GameCore::Definition {
inline const char * Policy_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MaximumGameEra, MinimumGameEra, PolicyType, RequiresDarkAge, RequiresGoldenAge FROM "
           "Policies_XP1 ORDER BY rowid";
}
}
