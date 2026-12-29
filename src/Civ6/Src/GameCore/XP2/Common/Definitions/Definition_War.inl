#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"
namespace GameCore::Definition {
inline const char * WarCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Wars";
}
}
namespace GameCore::Definition {
inline const char * WarCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Name, WarType FROM Wars ORDER BY rowid";
}
}
