#pragma once
#include "GameCore/Definition/Government_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Government_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governments_XP2";
}
}
namespace GameCore::Definition {
inline const char * Government_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Favor, GovernmentType FROM Governments_XP2 ORDER BY rowid";
}
}
