#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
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
