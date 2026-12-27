#pragma once
#include "GameCore/Definition/Governor_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Governor_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governors_XP2";
}
}
namespace GameCore::Definition {
inline const char * Governor_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AssignToMajor, GovernorType FROM Governors_XP2 ORDER BY rowid";
}
}
