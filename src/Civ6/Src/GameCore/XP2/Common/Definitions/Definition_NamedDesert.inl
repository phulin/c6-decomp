#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
namespace GameCore::Definition {
inline const char * NamedDesertCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedDeserts";
}
}
namespace GameCore::Definition {
inline const char * NamedDesertCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedDesertType FROM NamedDeserts ORDER BY rowid";
}
}
