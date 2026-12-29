#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"
namespace GameCore::Definition {
inline const char * Civic_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics_XP2";
}
}
namespace GameCore::Definition {
inline const char * Civic_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, HiddenUntilPrereqComplete, RandomPrereqs FROM Civics_XP2 ORDER BY rowid";
}
}
