#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
namespace GameCore::Definition {
inline const char * NamedSeaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedSeas";
}
}
namespace GameCore::Definition {
inline const char * NamedSeaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedSeaType FROM NamedSeas ORDER BY rowid";
}
}
