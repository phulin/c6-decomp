#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.h"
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
