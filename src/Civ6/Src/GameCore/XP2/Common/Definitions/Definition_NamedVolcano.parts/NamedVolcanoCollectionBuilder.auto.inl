#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
namespace GameCore::Definition {
inline const char * NamedVolcanoCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedVolcanoes";
}
}
namespace GameCore::Definition {
inline const char * NamedVolcanoCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedVolcanoType FROM NamedVolcanoes ORDER BY rowid";
}
}
