#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
namespace GameCore::Definition {
inline const char * NamedRiverCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedRivers";
}
}
namespace GameCore::Definition {
inline const char * NamedRiverCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedRiverType FROM NamedRivers ORDER BY rowid";
}
}
