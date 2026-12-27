#pragma once
#include "GameCore/Definition/Civic_XP2CollectionBuilder.hpp"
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
