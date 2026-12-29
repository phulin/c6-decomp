#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Type.h"
namespace GameCore::Definition {
inline const char * TypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Types";
}
}
namespace GameCore::Definition {
inline const char * TypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Hash, Kind, Type FROM Types ORDER BY rowid";
}
}
