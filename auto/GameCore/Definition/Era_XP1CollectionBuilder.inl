#pragma once
#include "GameCore/Definition/Era_XP1CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Era_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras_XP1";
}
}
namespace GameCore::Definition {
inline const char * Era_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraType, GameEraMaximumTurns, GameEraMinimumTurns, LiberatedEnvoys FROM Eras_XP1 ORDER"
           " BY rowid";
}
}
