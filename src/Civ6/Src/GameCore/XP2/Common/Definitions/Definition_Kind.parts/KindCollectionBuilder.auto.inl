#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Kind.h"
namespace GameCore::Definition {
inline const char * KindCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Kinds";
}
}
namespace GameCore::Definition {
inline const char * KindCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Hash, Kind FROM Kinds ORDER BY rowid";
}
}
