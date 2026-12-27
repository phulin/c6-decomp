#pragma once
#include "GameCore/Definition/Happiness_XP1CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Happiness_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Happinesses_XP1";
}
}
namespace GameCore::Definition {
inline const char * Happiness_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HappinessType, IdentityPerTurnChange FROM Happinesses_XP1 ORDER BY rowid";
}
}
